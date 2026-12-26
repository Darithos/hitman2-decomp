// FUN_005b7660 -- 0x005B7660 -- (iozip.cpp) a static initializer: stores the .rdata address 0x0065F510 (by its range probably a vtable) into the global dword
// 0x006B6BB0 (probably an inlined constructor of a global object that only sets its vptr). Its own address sits in the CRT's __xc initializer table (dword 0x00680600);
// _initterm calls it with no argument and ignores EAX.
//
//   void __cdecl FUN_005b7660(void);              // plain RET, no stack argument, ECX / EDX never read
//
//   mov dword ptr [0x006B6BB0], 0x0065F510 ; ret
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005b7660.cpp), full EAX and the global compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7660(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B6BB0, 0x0065F510u);
    return entryEax;
}

} // namespace h2::impl
