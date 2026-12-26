// Differential test: ZCoverBlock_vf129 (0x0050F650) against the original code. EAX is compared in FULL (32 bits) on all three paths:
//   obj == null, this->0x20 != 0 : (caller's EAX & 0xFFFFFF00)   -- the original is called through lab::EaxThunk with a random K per case, ours gets K as `entryEax`
//   obj == null, this->0x20 == 0 : (EAX of 0x0050FB00 & 0xFFFFFF00) | 1
//   obj != null                  : the result of virtual slot 128 of this
// Lab v2 mocks: direct call 0x0050FB00 (__thiscall, 1 stack arg = this+0x31, RET 4) -> full random EAX; virtual slot 34 of `obj` (fills the 12-byte local v, after logging the zeroes it
// was handed; it writes all three dwords) and virtual slot 128 of this (logs v BY VALUE, a2 and a3, returns a full random EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZCoverBlock_vf129.cpp"

namespace {
void __fastcall CB129_Slot34(void* self, void*, uint32_t* v) {
    lab::rec(34, self, v[0], v[1], v[2]);
    for (int k = 0; k < 3; ++k) v[k] = lab::ret32();
}
uint32_t __fastcall CB129_Slot128(void* self, void*, const uint32_t* v, uint32_t a2, uint32_t a3) {
    lab::rec(128, self, v[0], v[1], v[2], a2, a3);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050F650, 119, ZCoverBlock_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);   // RET 12
    lab::EaxThunk th(0x0050F650);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0050FB00, (void*)&lab::MockU32<0x0050FB00, uint32_t>::fn);
    cm.sites({0x0050F66B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtThis, vtObj;
    vtThis.set(128, (void*)&CB129_Slot128);
    vtObj.set(34, (void*)&CB129_Slot34);
    alignas(16) uint8_t self[0x48], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        if (c.rng.below(2) == 0) self[0x20] = 0;                     // the "not locked" byte (random bytes are zero only 1/256 of the time)
        void* const o = (c.rng.below(5) < 2) ? nullptr : static_cast<void*>(obj);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t k = c.rng.u32();                              // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, a2, a3); }, [&] { return h2::impl::ZCoverBlock_vf129(self, k, o, a2, a3); });
    }
}
