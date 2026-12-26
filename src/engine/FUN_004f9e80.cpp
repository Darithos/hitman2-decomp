// FUN_004f9e80 -- 0x004F9E80 -- a vtable method (data ref 0x00655214, a CLevelControl01 slot) that returns the ADDRESS of a global: `mov eax,0x0068C95C ; ret`.
//
//   void* __thiscall FUN_004f9e80(void* this);       // plain RET, no stack argument, ECX/EDX not read; EAX = 0x0068C95C (all of EAX, the address of a .data object; nothing is read)
//
// 0x0068C95C is passed on as an address only (no access), so there is no global to declare in the lab.
// Convention: no input is used, no stack argument is popped; the only caller is a vtable slot, so it is written as a plain __thiscall getter.
// Verified in the function lab (tests/lab/FUN_004f9e80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_004f9e80(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x0068C95C);
}

} // namespace h2::impl
