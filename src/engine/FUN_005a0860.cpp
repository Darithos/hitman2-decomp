// FUN_005a0860 -- 0x005A0860 -- (timeslicing.h by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0059AF4A of the verified thunk ZPathfinder3_vf129) build a
// temporary query object on the frame from `this`, lift the position argument by a .rdata constant on Y and run the query on it: AL = whether it found something.
//
//   uint32_t __thiscall FUN_005a0860(void* this, const float* pos);     // RET 4
//
//   char F[0x44];                                       // the original's `sub esp,0x44` frame (R2): out = F+0 (8 bytes), v = F+8 (3 floats), q = F+0x14 (0x30 bytes)
//   0x0059C1F0(q, this);                                // __thiscall RET 4 (the constructor of q: it pops the `push ecx` of `this` as its argument)
//   v = { pos[0], (float)(pos[1] + [0x0063B874]), pos[2] };   // x / z copied as dwords, y through `fld ; fadd dword ptr [0x63B874] ; fstp` (kept as x87 instructions)
//   r = 0x0059C850(q, &out, &v, &pos);                  // __thiscall RET 0xC: the third argument is the address of this function's OWN argument slot (the callee stores a flag byte 1
//                                                       //   there: writes own arg slot, callee-pop convention, so the caller never sees it)
//   AL = (r != 0);                                      // `test eax,eax ; setne al`: bits 8..31 are r's
//
// EAX (R1): (r & 0xFFFFFF00) | (r != 0), i.e. 0 when r == 0. 0x0059C850 writes EAX on every path (`lea eax,[esp+0x10]` before its last call), so no preload is needed.
// Only the Y add is x87 (one fld / fadd / fstp in an __asm block: the live precision control and NaN handling stay the original's); the rest is plain C++.
// Verified in the function lab (tests/lab/FUN_005a0860.cpp) at FNLAB_PC 24 / 53 / 64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

// __declspec(safebuffers) (r1225 repair, audit 2): without it /GS gives the address-taken parameter pos a local shadow copy and `&pos` is that local, not the
// caller's argument slot as in the original (checked in the compiled object: the LEA now addresses the slot). The original has no cookie either.
__declspec(safebuffers)
uint32_t __fastcall FUN_005a0860(void* self, void* /*edx*/, const void* pos) {
    alignas(4) uint8_t F[0x44];
    h2::callThis<uint32_t>(0x0059C1F0, F + 0x14, self);
    const uint32_t x = h2::rd<uint32_t>(pos, 0);
    __asm {
        mov  eax, pos
        fld  dword ptr [eax + 4]
        fadd dword ptr ds:[63B874h]
        fstp dword ptr [F + 0Ch]
    }
    const uint32_t z = h2::rd<uint32_t>(pos, 8);
    h2::wr<uint32_t>(F, 8, x);
    h2::wr<uint32_t>(F, 0x10, z);
    const uint32_t r = h2::callThis<uint32_t>(0x0059C850, F + 0x14, static_cast<void*>(F), static_cast<void*>(F + 8), static_cast<void*>(&pos));
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
