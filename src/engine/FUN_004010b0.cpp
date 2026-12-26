// FUN_004010b0 -- 0x004010B0 -- enginedatabase.cpp (module guess from the tracked row before it, 0x00401040; account r1225c): CD check
// helper: is "<root>streams.wav" on the drive whose root path is at ECX? Copies the root string into a 0x240-byte stack buffer, appends
// the 12 bytes at 0x00680640 ("streams.wav" + NUL), calls FindFirstFileA(path, &findData) (findData at buffer+0x100; the handle is NOT
// closed) and returns AL = (handle != INVALID_HANDLE_VALUE).
//
//   uint32_t __fastcall FUN_004010b0(const char* root /*ecx_in*/);   // TRUE REGISTER INPUT: ECX = the root string (read at 0x004010BD
//                                                                     // before any write); EDX written (0x004010B0) before any read; no
//                                                                     // stack argument; plain RET
// The only reference is `mov ecx,edi ; call 0x004010B0 ; test al,al` at 0x00401071..0x00401078 in the original body of 0x00401040 (a loop
// over GetLogicalDriveStringsA's roots that are DRIVE_CDROM), which in this release starts with `xor eax,eax ; inc eax ;
// ret`: nothing reaches this function at run time. The caller passes nothing on the stack and adds nothing to ESP after the call.
//
// EAX AT THE RET: `cmp eax,-1 ; setne al` -> bits 8..31 = the handle's bits 8..31, AL = 0 / 1 (all of EAX defined: returned in full, R1).
// Globals: 0x00680640..0x0068064B (.data, read: 0x00680648 first, then 0x00680640, 0x00680644, as the original). IAT slot 0x0063B1AC
// (KERNEL32!FindFirstFileA, __stdcall, 2 arguments) read once at the call.
// Stack: the original's frame is one 0x240-byte block: path at +0x000, WIN32_FIND_DATAA (0x140) at +0x100; a root longer than 0xF3
// characters runs into findData, longer than 0x233 out of the frame (as in the original: the same single buffer here).
// Verified in the function lab (tests/lab/FUN_004010b0.cpp). Not hooked into the game (it can never be called in this exe).
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004010b0(const char* root /*ecx_in*/, void* /*edx*/) {
    using FindFirstFileAFn = uint32_t(__stdcall*)(const char* path, void* findData);
    char buf[0x240];                               // the original's `sub esp,0x240`
    char* d = buf;
    char ch;
    do {
        ch = *root++;
        *d++ = ch;
    } while (ch != '\0');
    const uint32_t tail = h2::g<uint32_t>(0x00680648);
    char* end = buf;
    while (*end != '\0') ++end;                    // `repne scasb` from the buffer start
    const uint32_t head = h2::g<uint32_t>(0x00680640);
    const uint32_t mid = h2::g<uint32_t>(0x00680644);
    reinterpret_cast<uint32_t*>(end)[0] = head;
    reinterpret_cast<uint32_t*>(end)[1] = mid;
    reinterpret_cast<uint32_t*>(end)[2] = tail;
    const FindFirstFileAFn findFirst = reinterpret_cast<FindFirstFileAFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1AC)));
    const uint32_t h = findFirst(buf, buf + 0x100);
    return (h & 0xFFFFFF00u) | (h != 0xFFFFFFFFu ? 1u : 0u);
}

} // namespace h2::impl
