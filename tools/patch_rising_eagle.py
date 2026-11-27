import argparse
import os
import shutil
import struct
import sys
import pefile

parser = argparse.ArgumentParser(description="Patch RisingEagle.exe (2008) for offline, Menu-First, and Direct-IP UDP 29023 play.")
parser.add_argument("--game-dir", default=".", help="Path to Rising Eagle game root (containing bin/win32/RisingEagle.exe) or bin/win32 directly.")
args = parser.parse_args()

base_dir = os.path.abspath(args.game_dir)
cand_bin = os.path.join(base_dir, "bin", "win32")
bin_dir = cand_bin if os.path.isdir(cand_bin) else base_dir
out_path = os.path.join(bin_dir, "RisingEagle.exe")
orig_path = os.path.join(bin_dir, "RisingEagle.exe.original")

if not os.path.exists(orig_path):
    if os.path.exists(out_path):
        shutil.copy2(out_path, orig_path)
        print(f"[BACKUP ] Created {orig_path}")
    else:
        print(f"ERROR: Could not find RisingEagle.exe in {bin_dir}", file=sys.stderr)
        sys.exit(1)

with open(orig_path, "rb") as f:
    data = bytearray(f.read())

pe = pefile.PE(orig_path)
IMAGE_BASE = pe.OPTIONAL_HEADER.ImageBase


def va_to_offset(va: int) -> int:
    return pe.get_offset_from_rva(va - IMAGE_BASE)


def patch_va(va: int, expected_hex: str, replacement_hex: str, desc: str) -> None:
    off = va_to_offset(va)
    exp = bytes.fromhex(expected_hex)
    rep = bytes.fromhex(replacement_hex)
    assert len(exp) == len(rep), f"Length mismatch for {desc}: {len(exp)} vs {len(rep)}"
    actual = bytes(data[off : off + len(exp)])
    assert actual == exp, f"Mismatch at 0x{va:08X} ({desc}): expected {exp.hex(' ')}, got {actual.hex(' ')}"
    data[off : off + len(rep)] = rep
    print(f"[PATCHED] 0x{va:08X} (offset 0x{off:06X}): {desc}")


def write_cave(va: int, payload: bytes, desc: str) -> None:
    off = va_to_offset(va)
    existing = bytes(data[off : off + len(payload)])
    assert all(b in (0x00, 0xCC) for b in existing), f"Cave 0x{va:08X} not empty ({desc})"
    data[off : off + len(payload)] = payload
    print(f"[CAVE   ] 0x{va:08X} (offset 0x{off:06X}, {len(payload)} bytes): {desc}")


class MiniAsm:
    """Minimal relocatable x86 assembler for .text code-cave stubs."""

    def __init__(self, base_va: int) -> None:
        self.base_va = base_va
        self.buf = bytearray()
        self.labels: dict[str, int] = {}
        self.fixups: list[tuple[int, str, int]] = []

    def cur_va(self) -> int:
        return self.base_va + len(self.buf)

    def label(self, name: str) -> None:
        self.labels[name] = len(self.buf)

    def emit(self, raw: bytes) -> None:
        self.buf.extend(raw)

    def jmp_rel32(self, target: str | int) -> None:
        self.buf.append(0xE9)
        if isinstance(target, int):
            rel = target - (self.cur_va() + 4)
            self.buf.extend(struct.pack("<i", rel))
        else:
            self.fixups.append((len(self.buf), target, 4))
            self.buf.extend(b"\x00\x00\x00\x00")

    def call_rel32(self, target_va: int) -> None:
        self.buf.append(0xE8)
        rel = target_va - (self.cur_va() + 4)
        self.buf.extend(struct.pack("<i", rel))

    def jcc_rel32(self, op2: int, label_name: str) -> None:
        self.buf.extend(bytes([0x0F, op2]))
        self.fixups.append((len(self.buf), label_name, 4))
        self.buf.extend(b"\x00\x00\x00\x00")

    def link(self) -> bytes:
        for pos, name, width in self.fixups:
            assert width == 4
            target_pos = self.labels[name]
            rel = target_pos - (pos + 4)
            self.buf[pos : pos + 4] = struct.pack("<i", rel)
        return bytes(self.buf)


# --- Static data buffers inside unreferenced .data page-alignment tail (0x00A9CF78..0x00A9CFFF) ---
BUF_TRIED = 0x00A9CF78   # 1 byte: one-shot flag for -connect in OnFrame
BUF_NICK = 0x00A9CF80    # 32 bytes: dynamic player nickname buffer
BUF_HOST = 0x00A9CFA0    # 64 bytes: target host IP/hostname for -connect
BUF_PORT = 0x00A9CFE0    # 4 bytes: target server port for -connect

# 0. nFile::Open (0x0040B2E2): enable FILE_SHARE_READ | FILE_SHARE_WRITE (3) on logs
patch_va(
    0x0040B2E2,
    "eb 0a b9 03 00 00 00 bf 01 00 00 00",
    "eb 05 b9 03 00 00 00 bf 03 00 00 00",
    "nFile::Open enable FILE_SHARE_READ|FILE_SHARE_WRITE on log files",
)

# 1. nGameSpyServer::Open (0x00429BC6): skip GameSpy availability check
patch_va(0x00429BC6, "e8 35 f8 ff ff", "90 90 90 90 90", "nGameSpyServer::Open skip availability check")

# 2. nAdServer::Trigger (0x0042B5D0) & nAdServer::Open (0x0042B6E0): disable Massive Inc. AdClient SDK
patch_va(0x0042B5D0, "55", "c3", "nAdServer::Trigger ret")
patch_va(0x0042B6E0, "83", "c3", "nAdServer::Open ret")

# 3. SAKE check (0x0042F9C0): ret immediately
patch_va(0x0042F9C0, "8d", "c3", "SAKE check ret")

# 4. qr2_init_socketA (0x004357C3): take is_public==0 branch to skip *.master.reagspy.com DNS
patch_va(0x004357C3, "0f 84 9c 00 00 00", "e9 9d 00 00 00 90", "qr2_init_socketA skip master server DNS lookup")

# 5. nGameSpyServer::GetPublicIP (0x004380E0): jump directly to GetLocalIP (0x00438260)
patch_va(0x004380E0, "55 8b ec 83 e4", "e9 7b 01 00 00", "nGameSpyServer::GetPublicIP -> jmp GetLocalIP")

# 6. nGameSpyServer::GetLocalIP (0x00438286): offline-safe 127.0.0.1 fallback without WS2_32!gethostbyname
patch_va(
    0x00438286,
    "68 00 01 00 00 8d 44 24 0c 50 e8 49 95 47 00 8d 4c 24 08 51 e8 39 95 47 00 8b 50 0c 8b 0a 8b 11 89 97 28 61 00 00 8b 40 0c 8b 08 8b 11",
    "ba 7f 00 00 01 89 97 28 61 00 00 " + " ".join(["90"] * 34),
    "nGameSpyServer::GetLocalIP return 127.0.0.1 offline-safe",
)

# 7. AuthService check (0x00441C6A): bypass
patch_va(0x00441C6A, "74 05 1b c0 83 d8 ff", "33 c0 90 90 90 90 90", "AuthService check bypass")

# 8. nNetNode::OnReceived Packet 0x22 (0x005A870B): authorize LAN/VPN/local peers without GameSpy CD-Key check
patch_va(
    0x005A870B,
    "83 f8 01 0f 86 c5 00 00 00",
    "33 c0 e9 93 00 00 00 90 90",
    "nNetNode::OnReceived Packet 0x22 unconditional peer authorization",
)

# 9. nGuiMainMenuScreen::OnShow (0x005FA937): set ONLY m_bIsLoggedIn (this+0x71d) = 1; stay on Main Menu!
patch_va(
    0x005FA937,
    "8a 86 1d 07 00 00 33 db 3a c3 0f 84 80 0c 00 00",
    "c6 86 1d 07 00 00 01 33 db 90 90 90 90 90 90 90",
    "nGuiMainMenuScreen::OnShow force m_bIsLoggedIn=1 (stay on Main Menu)",
)

# 10. nGuiMainMenuScreen tab login checks:
patch_va(0x006005DF, "75", "eb", "nGuiMainMenuScreen Join a Game login bypass")
patch_va(0x00600676, "0f 85 f0 00 00 00", "e9 f1 00 00 00 90", "nGuiMainMenuScreen Tab 2 login bypass")
patch_va(0x006008DE, "75", "eb", "nGuiMainMenuScreen Host a Game login bypass")

# 12. Fast-fail GameSpy DNS & Massive AdClient sockets:
patch_va(0x008B17D8, "ff 25 10 d4 96 00", "33 c0 c2 04 00 90", "WS2_32!gethostbyname thunk fast-fail for GameSpy")
patch_va(0x008B84EB, "ff 15 10 d4 96 00", "5a 33 c0 90 90 90", "Massive AdClient gethostbyname fast-fail")
patch_va(0x008B8530, "ff 15 f8 d3 96 00", "83 c4 0c 83 c8 ff", "Massive AdClient connect fast-fail")

# 13. nGameSpyServer::InitQR2 (0x00954290): always fire OnQR2InitResult(1, '') immediately
patch_va(0x00954290, "76 0e", "90 90", "nGameSpyServer::InitQR2 always fire OnQR2InitResult(1, '')")

# 14. nGuiMainMenuScreen::OnFrame intro splash skip & conditional -connect cave jump:
patch_va(0x005FFD03, "0f 85 16 01 00 00", "90 90 90 90 90 90", "nGuiMainMenuScreen::OnFrame skip intro splash timer 1")
patch_va(0x005FFE6F, "0f 85 39 15 00 00", "90 90 90 90 90 90", "nGuiMainMenuScreen::OnFrame skip intro splash timer 2")

# --- Code Cave Stub A (0x0096C5C1): Dynamic -nick <Name> reader (fallback: "RisingEagle" at 0x0096D67C) ---
STUB_A_VA = 0x0096C5C1
a = MiniAsm(STUB_A_VA)
a.emit(b"\x80\x3d" + struct.pack("<I", BUF_NICK) + b"\x00")  # cmp byte ptr [BUF_NICK], 0
a.jcc_rel32(0x85, "return_buf")                              # jne return_buf
a.emit(b"\x56\x57")                                          # push esi; push edi
a.emit(b"\xff\x15" + struct.pack("<I", 0x0096D148))          # call dword ptr [GetCommandLineA]
a.emit(b"\x89\xc6")                                          # mov esi, eax
a.label("find_nick")
a.emit(b"\x8a\x06\x84\xc0")                                  # mov al, [esi]; test al, al
a.jcc_rel32(0x84, "fallback")                                # jz fallback
a.emit(b"\x81\x3e\x2d\x6e\x69\x63")                          # cmp dword ptr [esi], "-nic"
a.jcc_rel32(0x85, "next_char")
a.emit(b"\x66\x81\x7e\x04\x6b\x20")                          # cmp word ptr [esi+4], "k "
a.jcc_rel32(0x84, "found_nick")
a.label("next_char")
a.emit(b"\x46")                                              # inc esi
a.jmp_rel32("find_nick")
a.label("found_nick")
a.emit(b"\x83\xc6\x06")                                      # add esi, 6
a.label("skip_ws")
a.emit(b"\x8a\x06\x3c\x20")                                  # mov al, [esi]; cmp al, ' '
a.jcc_rel32(0x84, "skip_inc")
a.emit(b"\x3c\x22")                                          # cmp al, '"'
a.jcc_rel32(0x85, "copy_init")
a.label("skip_inc")
a.emit(b"\x46")                                              # inc esi
a.jmp_rel32("skip_ws")
a.label("copy_init")
a.emit(b"\xbf" + struct.pack("<I", BUF_NICK))                # mov edi, BUF_NICK
a.emit(b"\xb9\x14\x00\x00\x00")                              # mov ecx, 20
a.label("copy_loop")
a.emit(b"\x8a\x06\x84\xc0")                                  # mov al, [esi]; test al, al
a.jcc_rel32(0x84, "copy_done")
a.emit(b"\x3c\x20")                                          # cmp al, ' '
a.jcc_rel32(0x84, "copy_done")
a.emit(b"\x3c\x22")                                          # cmp al, '"'
a.jcc_rel32(0x84, "copy_done")
a.emit(b"\x3c\x2c")                                          # cmp al, ','
a.jcc_rel32(0x84, "copy_done")
a.emit(b"\x88\x07\x46\x47\x49")                              # mov [edi], al; inc esi; inc edi; dec ecx
a.jcc_rel32(0x85, "copy_loop")
a.label("copy_done")
a.emit(b"\xc6\x07\x00")                                      # mov byte ptr [edi], 0
a.emit(b"\x80\x3d" + struct.pack("<I", BUF_NICK) + b"\x00")  # cmp byte ptr [BUF_NICK], 0
a.jcc_rel32(0x85, "pop_ret")
a.label("fallback")
a.emit(b"\x5f\x5e")                                          # pop edi; pop esi
a.emit(b"\xb8" + struct.pack("<I", 0x0096D67C) + b"\xc3")    # mov eax, "RisingEagle"; ret
a.label("pop_ret")
a.emit(b"\x5f\x5e")                                          # pop edi; pop esi
a.label("return_buf")
a.emit(b"\xb8" + struct.pack("<I", BUF_NICK) + b"\xc3")      # mov eax, BUF_NICK; ret
write_cave(STUB_A_VA, a.link(), "Dynamic -nick GetNickname reader")

# --- Code Cave Stub B (0x0096C680): Menu-first state + Direct -connect <ip:port> auto-join ---
STUB_B_VA = 0x0096C680
b = MiniAsm(STUB_B_VA)
b.emit(b"\xc6\x85\x1d\x07\x00\x00\x01")                      # mov byte ptr [ebp + 0x71d], 1 (m_bIsLoggedIn=1)
b.emit(b"\x80\x3d" + struct.pack("<I", BUF_TRIED) + b"\x00") # cmp byte ptr [BUF_TRIED], 0
b.jcc_rel32(0x85, "done_exit")
b.emit(b"\xc6\x05" + struct.pack("<I", BUF_TRIED) + b"\x01") # mov byte ptr [BUF_TRIED], 1
b.emit(b"\x53\x56\x57")                                      # push ebx; push esi; push edi
b.emit(b"\xff\x15" + struct.pack("<I", 0x0096D148))          # call dword ptr [GetCommandLineA]
b.emit(b"\x89\xc6")                                          # mov esi, eax
b.label("find_conn")
b.emit(b"\x8a\x06\x84\xc0")                                  # mov al, [esi]; test al, al
b.jcc_rel32(0x84, "done_pop")
b.emit(b"\x81\x3e\x2d\x63\x6f\x6e")                          # cmp dword ptr [esi], "-con"
b.jcc_rel32(0x85, "next_conn")
b.emit(b"\x81\x7e\x04\x6e\x65\x63\x74")                      # cmp dword ptr [esi+4], "nect"
b.jcc_rel32(0x85, "next_conn")
b.emit(b"\x80\x7e\x08\x20")                                  # cmp byte ptr [esi+8], ' '
b.jcc_rel32(0x84, "found_conn")
a_dummy = 0
b.label("next_conn")
b.emit(b"\x46")                                              # inc esi
b.jmp_rel32("find_conn")
b.label("found_conn")
b.emit(b"\x83\xc6\x09")                                      # add esi, 9
b.label("c_skip_ws")
b.emit(b"\x8a\x06\x3c\x20")                                  # cmp al, ' '
b.jcc_rel32(0x84, "c_skip_inc")
b.emit(b"\x3c\x22")                                          # cmp al, '"'
b.jcc_rel32(0x85, "c_copy_init")
b.label("c_skip_inc")
b.emit(b"\x46")
b.jmp_rel32("c_skip_ws")
b.label("c_copy_init")
b.emit(b"\xbf" + struct.pack("<I", BUF_HOST))                # mov edi, BUF_HOST
b.emit(b"\xb9\x3e\x00\x00\x00")                              # mov ecx, 62
b.label("c_copy_host")
b.emit(b"\x8a\x06\x84\xc0")                                  # mov al, [esi]; test al, al
b.jcc_rel32(0x84, "c_host_end")
b.emit(b"\x3c\x3a")                                          # cmp al, ':'
b.jcc_rel32(0x84, "c_host_end")
b.emit(b"\x3c\x2c")                                          # cmp al, ','
b.jcc_rel32(0x84, "c_host_end")
b.emit(b"\x3c\x20")                                          # cmp al, ' '
b.jcc_rel32(0x84, "c_host_end")
b.emit(b"\x3c\x22")                                          # cmp al, '"'
b.jcc_rel32(0x84, "c_host_end")
b.emit(b"\x88\x07\x46\x47\x49")                              # mov [edi], al; inc esi; inc edi; dec ecx
b.jcc_rel32(0x85, "c_copy_host")
b.label("c_host_end")
b.emit(b"\xc6\x07\x00")                                      # mov byte ptr [edi], 0
b.emit(b"\xbb\x5f\x71\x00\x00")                              # mov ebx, 29023 (default port)
b.emit(b"\x80\x3e\x3a")                                      # cmp byte ptr [esi], ':'
b.jcc_rel32(0x85, "do_connect")
b.emit(b"\x46\x31\xc0\x31\xc9")                              # inc esi; xor eax, eax; xor ecx, ecx
b.label("port_loop")
b.emit(b"\x8a\x0e\x80\xe9\x30")                              # mov cl, [esi]; sub cl, '0'
b.jcc_rel32(0x82, "port_done")                               # jb port_done
b.emit(b"\x80\xf9\x09")                                      # cmp cl, 9
b.jcc_rel32(0x87, "port_done")                               # ja port_done
b.emit(b"\x6b\xc0\x0a\x01\xc8\x46")                          # imul eax, eax, 10; add eax, ecx; inc esi
b.jmp_rel32("port_loop")
b.label("port_done")
b.emit(b"\x85\xc0")                                          # test eax, eax
b.jcc_rel32(0x84, "do_connect")
b.emit(b"\x89\xc3")                                          # mov ebx, eax
b.label("do_connect")
b.emit(b"\x80\x3d" + struct.pack("<I", BUF_HOST) + b"\x00")  # cmp byte ptr [BUF_HOST], 0
b.jcc_rel32(0x84, "done_pop")
b.emit(b"\x89\x1d" + struct.pack("<I", BUF_PORT))          # mov [BUF_PORT], ebx (save server port)
b.emit(b"\x6a\xff")                                          # push -1 (port 28023 required by server handshake)
b.emit(b"\x8b\x0d" + struct.pack("<I", 0x00A6D368))          # mov ecx, [nNetServer::Instance]
b.call_rel32(0x005A5000)                                     # OpenUdpClient(-1)
b.emit(b"\x68" + struct.pack("<I", BUF_HOST))                # push BUF_HOST (arg2: const char* host)
b.emit(b"\x53")                                              # push ebx (arg1: int port)
b.emit(b"\x8b\x0d" + struct.pack("<I", 0x00A6D368))          # mov ecx, [nNetServer::Instance]
b.call_rel32(0x005A4180)                                     # Connect(port, host)
b.label("done_pop")
b.emit(b"\x5f\x5e\x5b")                                      # pop edi; pop esi; pop ebx
b.label("done_exit")
b.jmp_rel32(0x006013AE)                                      # return to OnFrame epilogue
write_cave(STUB_B_VA, b.link(), "Menu-first + Direct-IP -connect cave")

# Hook 0x005FFEDF -> jmp STUB_B_VA (5 bytes) + 14 NOPs
rel_b = STUB_B_VA - (0x005FFEDF + 5)
patch_va(
    0x005FFEDF,
    "a1 a0 24 a2 00 80 b8 3d 6e 00 00 01 75 08 8b 80 b0 62 00",
    "e9 " + struct.pack("<i", rel_b).hex(" ") + " " + " ".join(["90"] * 14),
    "nGuiMainMenuScreen::OnFrame -> menu-first / -connect cave",
)

# 15. nGuiServer::GetNickname (0x007C4920 -> Stub A) & nGuiComboBox::GetSelectedText NULL-guards
rel_a = STUB_A_VA - (0x007C4920 + 5)
patch_va(
    0x007C4920,
    "8b 89 60 10 00 00",
    "e9 " + struct.pack("<i", rel_a).hex(" ") + " 90",
    "nGuiServer::GetNickname -> dynamic -nick cave",
)
patch_va(0x0079CE3B, "7c 2f", "7c 28", "nGuiComboBox::GetSelectedText negative index -> empty string")
patch_va(0x0079CE43, "7d 27", "7d 20", "nGuiComboBox::GetSelectedText out-of-range index -> empty string")

# --- Code Cave Stub C (0x0096C7B0): Direct-IP Phase-2 Port-Broker Completion (usvr == 0) ---
STUB_C_VA = 0x0096C7B0
c = MiniAsm(STUB_C_VA)
c.emit(b"\x80\x3d" + struct.pack("<I", BUF_HOST) + b"\x00")  # cmp byte ptr [BUF_HOST], 0
c.jcc_rel32(0x84, "fallback_gs")                               # je fallback_gs
c.emit(b"\x50")                                               # push eax (assignedPort from 0x0B packet)
c.emit(b"\x89\xf1")                                          # mov ecx, esi (nNetServer::Instance)
c.call_rel32(0x005A5000)                                       # OpenUdpClient(assignedPort)
c.emit(b"\x68" + struct.pack("<I", BUF_HOST))                 # push BUF_HOST
c.emit(b"\xff\x35" + struct.pack("<I", BUF_PORT))            # push dword ptr [BUF_PORT]
c.emit(b"\x89\xf1")                                          # mov ecx, esi (nNetServer::Instance)
c.call_rel32(0x005A4180)                                       # nNetServer::Connect(serverPort, BUF_HOST)
c.emit(b"\x5e\xc2\x10\x00")                                # pop esi; ret 0x10
c.label("fallback_gs")
c.emit(b"\x8b\x35\xa0\x24\xa2\x00")                      # mov esi, dword ptr [0x00A224A0]
c.jmp_rel32(0x005A52C1)                                        # resume GameSpy join path
write_cave(STUB_C_VA, c.link(), "Direct-IP Phase-2 Connect(assignedPort -> serverPort)")

rel_c = STUB_C_VA - (0x005A52BB + 5)
patch_va(
    0x005A52BB,
    "8b 35 a0 24 a2 00",
    "e9 " + struct.pack("<i", rel_c).hex(" ") + " 90",
    "nNetServer::OnMsg 0x0B remote client -> Direct-IP Phase-2 cave",
)

with open(out_path, "wb") as f:
    f.write(data)

print(f"Successfully wrote patched binary to: {out_path}")
