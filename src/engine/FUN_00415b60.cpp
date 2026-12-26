// FUN_00415b60 -- 0x00415B60 -- CRT static initializer: construct the global object at 0x006A60F4 over the 0x2000-byte global buffer at 0x006A6108.
//
//   uint32_t __cdecl FUN_00415b60(void);   // no arguments, plain RET; EAX = the result of 0x005B1AA0
//
//   0x005B1AA0(this = &g_006A60F4, buffer = 0x006A6108, size = 0x2000)     __thiscall, RET 8 (pushes: size first, then the buffer); it returns `this` in EAX (mov eax,ecx), every path writes EAX
//
// Convention: no ECX read before it is written (`mov ecx,0x6A60F4`), no stack arguments: the only caller is 0x00415B50 (`call 0x415B60; jmp 0x415B80`, an `_$E` static-init stub), so
// __cdecl with no parameters. The two addresses are the ADDRESSES of globals (not accesses): h2::gaddr.
// EAX AT THE RET: the result of the 0x005B1AA0 call (full EAX, nothing written afterwards).
// Verified in the function lab (tests/lab/FUN_00415b60.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00415b60() {
    return h2::callThis<uint32_t>(0x005B1AA0, h2::gaddr(0x006A60F4), reinterpret_cast<uint32_t>(h2::gaddr(0x006A6108)), 0x2000u);
}

} // namespace h2::impl
