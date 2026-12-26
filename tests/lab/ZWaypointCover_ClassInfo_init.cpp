// Differential test: ZWaypointCover_ClassInfo_init (0x0050E680) against the original code. The ClassInfo constructor 0x0042CE60 (__thiscall, 7 stack args, RET 28, `this` = the static
// ClassInfo object 0x006AFD04) is mocked (tests/lab/callmock.h): the mock logs ECX and all 7 stack arguments, and returns a scripted value that must come out in EAX unchanged
// (the original is NOT void: it leaves the callee's EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointCover_ClassInfo_init.cpp"

LAB_TEST(0x0050E680, 37, ZWaypointCover_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                                    // no this, no arguments; EAX = the constructor's result
    const Fn original = (Fn)0x0050E680;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 7 stack args (RET 28)
    cm.sites({0x0050E69F});                                              // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AFD04), 0x20);                   // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZWaypointCover_ClassInfo_init(nullptr, nullptr); });
    }
}
