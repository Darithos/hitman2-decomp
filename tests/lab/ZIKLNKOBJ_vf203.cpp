// Differential test: ZIKLNKOBJ_vf203 (0x00470740) against the original code. Lab v2: the direct callee 0x00613740 is mocked (tests/lab/callmock.h) and vtable slot 131 gets a mock.
//   0x00613740  __thiscall (ECX = this->0x6C), 4 stack args (this, a1, a2, a3), RET 0x10. Result: 0 half of the time, otherwise 1 / a non-zero value with AL == 0 (the original does a FULL
//               `test eax,eax`) / a random non-zero EAX.
//   slot 131    __thiscall (this), RET: random full EAX; its upper 24 bits are what the original returns when the callee reported success (only AL is set to 1).
// The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf203.cpp"

namespace {
uint32_t __fastcall M613740(void* ecxv, void*, void* thisv, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00613740, ecxv, thisv, a1, a2, a3);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: case 2: return 0;
        case 3: return 1;
        case 4: return (r & 0xFFFFFF00u) | 0x100u;           // non-zero, AL == 0
        case 5: return r | 1u;
        default: return r | 0x80000000u;                     // non-zero whatever AL is
    }
}
} // namespace

LAB_TEST(0x00470740, 54, ZIKLNKOBJ_vf203) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00470740;
    lab::MockVT vt;
    vt.set(131, (void*)&lab::MockU32<131>::fn);
    lab::CallMocks cm;
    cm.mock(0x00613740, (void*)&M613740);
    cm.sites({0x00470757});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_vf203(self, nullptr, a1, a2, a3); });
    }
}
