// ZMovementBase_OverrideFrameTime -- 0x0060ECD0 -- ZMovementBase::OverrideFrameTime(TIMETYPE t, float f): `if (&this->m_time != &t) this->m_time = t; this->m_f = f;`  (self-assignment guard on the
// ADDRESS of the by-value argument). Called by MovementControl 0x0045E11B / 0x0045E283 (`mov ecx,ebp ; call` after pushing a TIMETYPE temp and the float).
//
//   uint32_t __thiscall ZMovementBase_OverrideFrameTime(void* this, uint32_t t, uint32_t f);   // RET 8; EAX = f on the normal path, this+0x54 on the aliased path (see below)
//
//   p = this + 0x54                                      // lea eax,[ecx+0x54]
//   if (p != &t)    { edx = t; *(uint32_t*)p = edx; eax = f /* re-read AFTER the store: p may be the address of the f slot */; *(uint32_t*)(this+0x58) = eax; return f }   // EAX = f
//   else            { edx = f; *(uint32_t*)(this+0x58) = edx; return p }                                                                                              // EAX = this+0x54
//
// EAX therefore is NOT always the second argument: on the aliased path nothing overwrites `lea eax,[ecx+0x54]`. Both arguments are accessed through volatile references to their stack slots in the
// original's order (t is read before the store, f after it), so an alias of this+0x54 with either slot behaves as in the original. In the game `this` is a heap object, never the stack slot.
// Verified in the function lab (tests/lab/ZMovementBase_OverrideFrameTime.cpp): ordinary cases plus a trampoline that places this+0x54 on &t / &f. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBase_OverrideFrameTime(void* self, void* /*edx*/, uint32_t t, uint32_t f) {
    volatile uint32_t* const pt = &t;
    volatile uint32_t* const pf = &f;
    uint8_t* const p = static_cast<uint8_t*>(self) + 0x54;
    if (reinterpret_cast<uintptr_t>(p) != reinterpret_cast<uintptr_t>(pt)) {
        const uint32_t v = *pt;
        h2::wr<uint32_t>(p, 0, v);
        const uint32_t w = *pf;
        h2::wr<uint32_t>(self, 0x58, w);
        return w;
    }
    const uint32_t w = *pf;
    h2::wr<uint32_t>(self, 0x58, w);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
