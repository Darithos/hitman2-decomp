// FUN_00531250 -- 0x00531250 -- (inline:sysmemnew.h) the body of a static initializer: stores the .rdata address 0x00659D08 (by its range probably a vtable) into
// the global dword 0x006AFEB8 (probably an inlined constructor of a global object that only sets its vptr). Reached only by the tail jump `jmp 0x00531250` of the 5-byte
// stub at 0x00531240, whose address sits in the CRT's __xc initializer table (dword 0x006804F0); _initterm calls it with no argument and ignores EAX.
//
//   void __cdecl FUN_00531250(void);              // plain RET, no stack argument, ECX / EDX never read
//
//   mov dword ptr [0x006AFEB8], 0x00659D08 ; ret
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_00531250.cpp), full EAX and the global compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00531250(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AFEB8, 0x00659D08u);
    return entryEax;
}

} // namespace h2::impl
