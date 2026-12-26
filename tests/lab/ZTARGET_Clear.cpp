// Differential test: ZTARGET_Clear (0x0046F9B0, __thiscall, no stack argument, plain RET) against the original. The call 0x005C2BE0 (this+1, plain RET) is mocked (site 0x0046F9B9);
// the object is random, the post-state compare shows the cleared fields and the -1 at +0x49. EAX = 0 compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTARGET_Clear.cpp"

LAB_TEST(0x0046F9B0, 72, ZTARGET_Clear) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x0046F9B0;
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&lab::MockU32<0x005C2BE0>::fn);
    cm.sites({0x0046F9B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTARGET_Clear(self, nullptr); });
    }
}
