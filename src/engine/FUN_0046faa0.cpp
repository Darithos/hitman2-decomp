// FUN_0046faa0 -- 0x0046FAA0 -- ziklnkobj.cpp: Load(stream, owner) of an IK-link record (RET 8: the first stack argument is the ZLoadGame stream, the second an owner object with a virtual conversion):
// read a byte (this+0), a 16-byte value (this+1, operator>> variant 0x0042BEE0), a 12-byte vector (this+0x25, 0x0042BEA0), three dwords (this+0x31 / 0x35 / 0x39) and one more dword into a local,
// then convert that dword through the owner's slot 234 (it returns a pointer to a 16-byte result that is copied to this+0x3D).
//
//   uint32_t __thiscall FUN_0046faa0(void* this, void* stream, void* owner);      // RET 8; EAX = (the slot-234 result & 0xFFFFFF00) | 0   (`xor al,al` after the copy)
//
//   0x0042BE20(stream, this);  0x0042BEE0(stream, this+1);  0x0042BEA0(stream, this+0x25);  0x0042BDE0(stream, this+0x31 / 0x35 / 0x39);        // operator>> variants, RET 4, `mov eax,esi`
//   v = 0;  0x0042BDE0(stream, &v);          // the original reuses its own stack-argument slot (the one that held `stream`) as `v`: a local here, nobody reads the slot afterwards
//   p = owner->vf234(out, v);                // call [eax+0x3A8]: two stack args, `out` = the 0x10-byte local of `sub esp,0x10` (hidden struct-return buffer), p = the result pointer
//   dwords [this+0x3D .. +0x49] = dwords p[0 .. 3];          // loaded in the order p[0], p[1], p[2], p[3]; copied before p is used for EAX
//   return p & 0xFFFFFF00;
//
// Callees (RET n read from their asm): 0x0042BE20 / 0x0042BEE0 / 0x0042BEA0 / 0x0042BDE0 RET 4 each. The slot-234 receiver is the loaded owner object (`receiver unknown slot 234`, 2 stack args as
// pushed); its result is dereferenced, so it writes all of EAX. The 16-byte local is sized from the original's `sub esp,0x10` (R2).
// Verified in the function lab (tests/lab/FUN_0046faa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046faa0(void* self, void* /*edx*/, void* stream, void* owner) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BE20, stream, base);
    h2::callThis<uint32_t>(0x0042BEE0, stream, base + 0x01);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x25);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x31);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x35);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x39);
    uint32_t v;
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t>(&v));
    uint32_t out[4];
    const uint32_t p = h2::vcall<uint32_t>(owner, 234, reinterpret_cast<uint32_t>(out), v);
    const void* const q = reinterpret_cast<const void*>(static_cast<uintptr_t>(p));
    const uint32_t d0 = h2::rd<uint32_t>(q, 0);
    h2::wr<uint32_t>(self, 0x3D, d0);
    const uint32_t d1 = h2::rd<uint32_t>(q, 4);
    h2::wr<uint32_t>(self, 0x41, d1);
    const uint32_t d2 = h2::rd<uint32_t>(q, 8);
    h2::wr<uint32_t>(self, 0x45, d2);
    const uint32_t d3 = h2::rd<uint32_t>(q, 12);
    h2::wr<uint32_t>(self, 0x49, d3);
    return p & 0xFFFFFF00u;
}

} // namespace h2::impl
