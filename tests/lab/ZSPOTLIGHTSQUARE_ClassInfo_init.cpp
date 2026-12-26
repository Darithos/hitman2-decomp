// Differential test: ZSPOTLIGHTSQUARE_ClassInfo_init (0x00442620) against the original code. The only call, 0x0042CE60 (__thiscall, 7 stack dwords, RET 28), is mocked:
// the mock logs `this` (the static ClassInfo address 0x006AB198) and all 7 arguments and returns a full random 32-bit EAX, which must come back unchanged.
// ECX/EDX at entry are junk: both sides must ignore them.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSPOTLIGHTSQUARE_ClassInfo_init.cpp"

LAB_TEST(0x00442620, 37, ZSPOTLIGHTSQUARE_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00442620;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0044263F});                                                       // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AB198), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZSPOTLIGHTSQUARE_ClassInfo_init(junkEcx, junkEdx); });
    }
}
