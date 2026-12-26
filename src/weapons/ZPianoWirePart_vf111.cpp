// ZPianoWirePart vtable slot 111 -- 0x00505020 -- copy the byte at +0x18 and the dword at +0x19 from the source object `a`, then tail-jump to 0x0043C870 (ZGEOM_vf111) with ECX = this.
//
//   uint32_t __thiscall ZPianoWirePart_vf111(ZPianoWirePart* this, ZPianoWirePart* a);       // RET 4 (the jump target's); EAX = the callee's EAX
//
//   *(uint8_t*)(this+0x18)  = *(uint8_t*)(a+0x18);
//   *(uint32_t*)(this+0x19) = *(uint32_t*)(a+0x19);        // read AFTER the byte store (overlapping objects behave as in the original)
//   return 0x0043C870(this, a);                            // tail call
//
// EAX AT THE RET: 0x0043C870 is `mov eax,[ecx] ; jmp [eax+0x4c]` (vtable slot 19 = ZGEOM_vf019 0x0043BEA0, RET 4 for this class), so the EAX at the jump (= a) is overwritten by its very first
// instruction and the callee's result does not depend on the caller's EAX: a plain call is exact. Stack: one argument (a), popped by the callee.
// Verified in the function lab (tests/lab/ZPianoWirePart_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_vf111(void* self, void* /*edx*/, void* a) {
    wr<uint8_t>(self, 0x18, rd<uint8_t>(a, 0x18));
    wr<uint32_t>(self, 0x19, rd<uint32_t>(a, 0x19));
    return h2::callThis<uint32_t>(0x0043C870, self, a);
}

} // namespace h2::impl
