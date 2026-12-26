// Differential test: ZLIST_SoundVolumeList_ClassInfo_init (0x004AADF0) against the original code. The ClassInfo constructor 0x00447B50 is mocked
// (tests/lab/callmock.h): the mock logs ECX (the ClassInfo object) and all 13 stack dwords (including the 16-byte block the original builds on its stack
// and passes by value), and returns a scripted value that must come out in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_SoundVolumeList_ClassInfo_init.cpp"

LAB_TEST(0x004AADF0, 72, ZLIST_SoundVolumeList_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                                    // no this, no arguments; EAX = the constructor's result
    const Fn original = (Fn)0x004AADF0;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                             uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 13 stack dwords (RET 52)
    cm.sites({0x004AAE30});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16] = {};                                  // nothing to compare in memory: the call log carries all the information
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZLIST_SoundVolumeList_ClassInfo_init(nullptr, nullptr); });
}
