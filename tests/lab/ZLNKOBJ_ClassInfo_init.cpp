// Differential test: ZLNKOBJ_ClassInfo_init (0x0047B5A0) against the original code. The only call (0x0042CE60, __thiscall, RET 28 = 7 stack dwords, `this` = the static ClassInfo object
// 0x006ABC8C) is mocked: both sides log its `this` and all 7 arguments and get the same scripted EAX, which must come back unchanged (the original is NOT void).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_ClassInfo_init.cpp"

LAB_TEST(0x0047B5A0, 40, ZLNKOBJ_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0047B5A0;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0047B5C2});                                                          // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006ABC8C), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets junk. The mock EAX differs per case, so the full 32-bit result is compared.
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZLNKOBJ_ClassInfo_init(junkEcx, junkEdx); });
    }
}
