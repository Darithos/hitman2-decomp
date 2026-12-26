// Differential test: ZWINGROUP_ClassInfo_init (0x004B8F60) against the original code. The only call (0x0042CE60, __thiscall, RET 28 = 7 stack dwords, `this` = the static ClassInfo
// object 0x006ADC04) is mocked: both sides log its `this` and all 7 arguments and get the same scripted EAX, which must come back unchanged (the original is NOT void).
// The original ignores ECX/EDX at entry: they are random here and passed identically to both sides.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINGROUP_ClassInfo_init.cpp"

LAB_TEST(0x004B8F60, 37, ZWINGROUP_ClassInfo_init) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);                           // plain RET, no stack args: a __fastcall pointer only loads ECX/EDX
    const Fn original = (Fn)0x004B8F60;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004B8F7F});                                                          // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006ADC04), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        const uint32_t ecx = c.rng.u32(), edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, edx); },
                  [&] { return h2::impl::ZWINGROUP_ClassInfo_init(reinterpret_cast<void*>(ecx), reinterpret_cast<void*>(edx)); });
    }
}
