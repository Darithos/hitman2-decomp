// Differential test: CHM2MapRasterScaler_ClassInfo_init (0x0053E940) against the original code. The only call (0x0042CE60, __thiscall, RET 28 = 7 stack dwords,
// `this` = the static ClassInfo object 0x006B01F4) is mocked: both sides log its `this` and all 7 arguments and get the same scripted EAX, which must come back
// unchanged (the original is NOT void).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2MapRasterScaler_ClassInfo_init.cpp"

LAB_TEST(0x0053E940, 37, CHM2MapRasterScaler_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0053E940;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0053E95F});                                                          // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006B01F4), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::CHM2MapRasterScaler_ClassInfo_init(nullptr, nullptr); });
    }
}
