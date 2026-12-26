// CRigidBody_Enable -- 0x004E5B50 -- CRigidBody::Enable() (rigidbody.cpp): set the enabled flag and the default limits, then activate flag 0x10 with 0x0042C2B0.
//
//   uint32_t __thiscall CRigidBody_Enable(void* this);        // plain RET, no stack argument; EAX = the result of 0x0042C2B0 (all of EAX)
//
//   v = [this+0x16B];
//   [this+0x139] (byte) = 1;  [this+0x121] = 0x3E8;  [this+0x125] = 0x45480000 (3200.0f);  [this+0x129] = 0x43C80000 (400.0f);  [this+0x167] = v;
//   return 0x0042C2B0(this, 0x10);                     // __thiscall (Activate), one stack argument (RET 4), reads ECX; its result is left in EAX
//
// Callee-EAX: 0x0042C2B0 begins `mov eax,[esi+0x24] ; not eax ; and eax,0x58` before its first branch, so it overwrites EAX on every path: a plain call keeps the result.
// Verified in the function lab (tests/lab/CRigidBody_Enable.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CRigidBody_Enable(void* self, void* /*edx*/) {
    const uint32_t v = rd<uint32_t>(self, 0x16B);
    wr<uint8_t>(self, 0x139, 1u);
    wr<uint32_t>(self, 0x121, 0x3E8u);
    wr<uint32_t>(self, 0x125, 0x45480000u);
    wr<uint32_t>(self, 0x129, 0x43C80000u);
    wr<uint32_t>(self, 0x167, v);
    return h2::callThis<uint32_t>(0x0042C2B0, self, 0x10u);
}

} // namespace h2::impl
