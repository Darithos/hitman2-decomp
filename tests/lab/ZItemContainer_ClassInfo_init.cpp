// Differential test: ZItemContainer_ClassInfo_init (0x004727F0) against the original code. The ClassInfo constructor 0x0042CE60 is mocked (tests/lab/callmock.h):
// the mock logs ECX (the ClassInfo object) and all 7 stack arguments, and returns a scripted value that must come out in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_ClassInfo_init.cpp"

LAB_TEST(0x004727F0, 40, ZItemContainer_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                                    // no this, no arguments; EAX = the constructor's result
    const Fn original = (Fn)0x004727F0;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 7 stack args (RET 28)
    cm.sites({0x00472812});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16] = {};                                  // nothing to compare in memory: the call log carries all the information
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZItemContainer_ClassInfo_init(nullptr, nullptr); });
}
