// Differential test: ZActionArbiter_vf129 (0x004633F0) against the original code. Lab v2: the direct call 0x00445240 (thiscall, RET 4) is a call mock (site 0x004633F9); the virtual call goes
// through the vtable stored at this+0x40 (slot 1, RET 4, returns an entry block: two entry blocks alternate, so a wrong receiver / argument / pointer shows). The entry blocks are part
// of the Scene: the two -1 stores must land in the right block. EAX (the entry pointer, in full) and the call log (order, this, argument of both calls) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf129.cpp"

LAB_TEST(0x004633F0, 42, ZActionArbiter_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004633F0;
    lab::MockVT vt;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t entA[0x20];
    alignas(16) uint8_t entB[0x20];
    lab::g_retPtrs = {entA, entB};
    vt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00445240, (void*)&lab::MockU32<0x00445240, uint32_t>::fn);
    cm.sites({0x004633F9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(entA, sizeof entA);
    sc.add(entB, sizeof entB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, entA, sizeof entA);
        lab::fill(c.rng, entB, sizeof entB);
        lab::putp(self, 0x40, vt.slot);                              // the sub-object's vtable pointer
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZActionArbiter_vf129(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
