// ZHM2MovementFall_TerminateControl -- 0x0052BC80 -- vtable method of ZHM2MovementFall: the movement may terminate when the byte at this+0x828 is zero.
//
//   uint32_t __thiscall ZHM2MovementFall_TerminateControl(void* this);   // plain RET, no stack argument; EAX = ([this+0x828] == 0), all of EAX (`xor eax,eax ; test dl,dl ; setz al`)
//
//   mov dl,[ecx+0x828] ; xor eax,eax ; test dl,dl ; setz al ; ret      (EDX's low byte is clobbered; EDX is not an output: a vtable method's caller does not read it)
//
// No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/ZHM2MovementFall_TerminateControl.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementFall_TerminateControl(void* self, void* /*edx*/) {
    return h2::rd<uint8_t>(self, 0x828) == 0u ? 1u : 0u;
}

} // namespace h2::impl
