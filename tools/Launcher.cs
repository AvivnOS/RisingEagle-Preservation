using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using System.Windows.Forms;

static class Program
{
    [STAThread]
    static void Main()
    {
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        Application.Run(new LauncherForm());
    }
}

sealed class LauncherForm : Form
{
    private readonly TextBox _nickBox;
    private readonly TextBox _ipBox;
    private readonly ComboBox _myIps;
    private readonly Label _status;
    private readonly string _gameDir;
    private readonly string _settingsFile;

    public LauncherForm()
    {
        _gameDir = AppDomain.CurrentDomain.BaseDirectory;
        _settingsFile = Path.Combine(_gameDir, "launcher_settings.txt");

        Text = "Rising Eagle — Offline & Friends Launcher";
        ClientSize = new Size(490, 360);
        FormBorderStyle = FormBorderStyle.FixedSingle;
        MaximizeBox = false;
        StartPosition = FormStartPosition.CenterScreen;
        BackColor = Color.FromArgb(20, 22, 27);
        ForeColor = Color.FromArgb(230, 234, 240);
        Font = new Font("Segoe UI", 9.5f);

        var title = new Label
        {
            Text = "RISING EAGLE — DIRECT PLAY (NO GAMESPY)",
            Location = new Point(20, 16),
            AutoSize = true,
            Font = new Font("Segoe UI", 12f, FontStyle.Bold),
            ForeColor = Color.FromArgb(240, 195, 90)
        };

        var nickLbl = new Label { Text = "Player Nickname:", Location = new Point(22, 56), AutoSize = true };
        _nickBox = new TextBox
        {
            Location = new Point(150, 53),
            Width = 310,
            BackColor = Color.FromArgb(32, 36, 44),
            ForeColor = Color.White,
            BorderStyle = BorderStyle.FixedSingle,
            Text = SanitizeNick(Environment.UserName)
        };

        var hostGroup = new GroupBox
        {
            Text = " 1. Play / Host Match (Opens Main Menu -> Options -> Host Game) ",
            Location = new Point(20, 92),
            Size = new Size(446, 122),
            ForeColor = Color.FromArgb(180, 195, 215)
        };

        var hostBtn = new Button
        {
            Text = "Launch Game (Main Menu)",
            Location = new Point(16, 26),
            Size = new Size(414, 38),
            FlatStyle = FlatStyle.Flat,
            BackColor = Color.FromArgb(42, 115, 75),
            ForeColor = Color.White,
            Font = new Font("Segoe UI", 10f, FontStyle.Bold),
            Cursor = Cursors.Hand
        };
        hostBtn.FlatAppearance.BorderSize = 0;
        hostBtn.Click += (s, e) => StartGame("");

        var shareLbl = new Label { Text = "Share IP (UDP 29023):", Location = new Point(16, 79), AutoSize = true };
        _myIps = new ComboBox
        {
            Location = new Point(160, 76),
            Width = 190,
            DropDownStyle = ComboBoxStyle.DropDownList,
            BackColor = Color.FromArgb(32, 36, 44),
            ForeColor = Color.White
        };
        PopulateLocalIps();

        var copyBtn = new Button
        {
            Text = "Copy IP",
            Location = new Point(358, 75),
            Size = new Size(72, 26),
            FlatStyle = FlatStyle.Flat,
            BackColor = Color.FromArgb(55, 62, 74),
            ForeColor = Color.White,
            Cursor = Cursors.Hand
        };
        copyBtn.FlatAppearance.BorderSize = 0;
        copyBtn.Click += (s, e) =>
        {
            if (_myIps.SelectedItem != null)
            {
                Clipboard.SetText(_myIps.SelectedItem.ToString());
                _status.Text = "Copied " + _myIps.SelectedItem + " to clipboard.";
            }
        };

        hostGroup.Controls.AddRange(new Control[] { hostBtn, shareLbl, _myIps, copyBtn });

        var joinGroup = new GroupBox
        {
            Text = " 2. Join Friend's Server (LAN / Radmin VPN / ZeroTier / Port 29023) ",
            Location = new Point(20, 224),
            Size = new Size(446, 94),
            ForeColor = Color.FromArgb(180, 195, 215)
        };

        var ipLbl = new Label { Text = "Friend's IP:Port:", Location = new Point(16, 36), AutoSize = true };
        _ipBox = new TextBox
        {
            Location = new Point(130, 33),
            Width = 185,
            BackColor = Color.FromArgb(32, 36, 44),
            ForeColor = Color.White,
            BorderStyle = BorderStyle.FixedSingle,
            Text = "127.0.0.1:29023"
        };

        var joinBtn = new Button
        {
            Text = "Connect Now",
            Location = new Point(324, 29),
            Size = new Size(106, 32),
            FlatStyle = FlatStyle.Flat,
            BackColor = Color.FromArgb(50, 95, 165),
            ForeColor = Color.White,
            Font = new Font("Segoe UI", 9.5f, FontStyle.Bold),
            Cursor = Cursors.Hand
        };
        joinBtn.FlatAppearance.BorderSize = 0;
        joinBtn.Click += (s, e) =>
        {
            string target = (_ipBox.Text ?? "").Trim();
            if (string.IsNullOrEmpty(target))
            {
                _status.Text = "Enter a host IP:Port first.";
                return;
            }
            if (!target.Contains(":")) target += ":29023";
            StartGame(target);
        };

        var hintLbl = new Label
        {
            Text = "Tip: Change resolution & controls inside Main Menu -> Options before hosting.",
            Location = new Point(16, 67),
            AutoSize = true,
            ForeColor = Color.FromArgb(145, 152, 166),
            Font = new Font("Segoe UI", 8.2f)
        };

        joinGroup.Controls.AddRange(new Control[] { ipLbl, _ipBox, joinBtn, hintLbl });

        _status = new Label
        {
            Text = "Ready. No GameSpy account required.",
            Location = new Point(22, 328),
            AutoSize = true,
            ForeColor = Color.FromArgb(135, 205, 155)
        };

        Controls.AddRange(new Control[] { title, nickLbl, _nickBox, hostGroup, joinGroup, _status });
        LoadSettings();
    }

    private void PopulateLocalIps()
    {
        try
        {
            var addrs = NetworkInterface.GetAllNetworkInterfaces()
                .Where(n => n.OperationalStatus == OperationalStatus.Up && n.NetworkInterfaceType != NetworkInterfaceType.Loopback)
                .SelectMany(n => n.GetIPProperties().UnicastAddresses)
                .Where(u => u.Address.AddressFamily == AddressFamily.InterNetwork && !IPAddress.IsLoopback(u.Address))
                .Select(u => u.Address + ":29023")
                .Distinct()
                .ToList();
            foreach (var a in addrs) _myIps.Items.Add(a);
        }
        catch { }
        if (_myIps.Items.Count == 0) _myIps.Items.Add("127.0.0.1:29023");
        _myIps.SelectedIndex = 0;
    }

    private static string SanitizeNick(string raw)
    {
        if (string.IsNullOrWhiteSpace(raw)) return "RisingEagle";
        var chars = raw.Trim().Where(c => char.IsLetterOrDigit(c) || c == '_' || c == '-').Take(20).ToArray();
        return chars.Length > 0 ? new string(chars) : "RisingEagle";
    }

    private void LoadSettings()
    {
        try
        {
            if (!File.Exists(_settingsFile)) return;
            var lines = File.ReadAllLines(_settingsFile);
            if (lines.Length >= 1 && !string.IsNullOrWhiteSpace(lines[0])) _nickBox.Text = SanitizeNick(lines[0]);
            if (lines.Length >= 2 && !string.IsNullOrWhiteSpace(lines[1])) _ipBox.Text = lines[1].Trim();
        }
        catch { }
    }

    private void SaveSettings(string nick, string lastIp)
    {
        try
        {
            File.WriteAllLines(_settingsFile, new[] { nick, lastIp });
        }
        catch { }
    }

    private void StartGame(string connectTarget)
    {
        string binDir = Path.Combine(_gameDir, "bin", "win32");
        string exePath = Path.Combine(binDir, "RisingEagle.exe");
        if (!File.Exists(exePath))
        {
            MessageBox.Show("RisingEagle.exe not found at:\n" + exePath, "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            return;
        }

        string nick = SanitizeNick(_nickBox.Text);
        _nickBox.Text = nick;
        SaveSettings(nick, (_ipBox.Text ?? "").Trim());

        string args = "-noautoupdate -nick " + nick;
        if (!string.IsNullOrEmpty(connectTarget))
            args += " -connect " + connectTarget;

        try
        {
            var psi = new ProcessStartInfo
            {
                FileName = exePath,
                Arguments = args,
                WorkingDirectory = binDir,
                UseShellExecute = false
            };
            psi.EnvironmentVariables["__COMPAT_LAYER"] = "RunAsInvoker";
            Process.Start(psi);
            _status.Text = string.IsNullOrEmpty(connectTarget)
                ? "Launched Main Menu as " + nick + "."
                : "Connecting to " + connectTarget + " as " + nick + "...";
        }
        catch (Exception ex)
        {
            _status.Text = "Launch failed: " + ex.Message;
        }
    }
}
