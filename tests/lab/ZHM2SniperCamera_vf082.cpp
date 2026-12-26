// Differential test: ZHM2SniperCamera_vf082 (0x004F3C20) against the original code: `push 1; call 0x004F3420; ret`. The callee (__thiscall, 1 stack arg, RET 4) is mocked
// (tests/lab/callmock.h): the log shows ECX (= this) and the argument 1, and the callee's scripted full EAX must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2SniperCamera_vf082.cpp"

LAB_TEST(0x004F3C20, 8, ZHM2SniperCamera_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F3C20;
    lab::CallMocks cm;
    cm.mock(0x004F3420, (void*)&lab::MockU32<0x004F3420, uint32_t>::fn);
    cm.sites({0x004F3C22});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        void* thisv = (i & 1) ? (void*)self : (void*)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisv); }, [&] { return h2::impl::ZHM2SniperCamera_vf082(thisv, nullptr); });
    }
}
