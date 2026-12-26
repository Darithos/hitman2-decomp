// Differential test: ZScrollbar_ClassInfo_init (0x004BFCE0) against the original code. The only call (0x0042CE60, __thiscall, RET 28 = 7 stack dwords,
// `this` = the static ClassInfo object 0x006ADD78) is mocked: both sides log its `this` and all 7 arguments and get the same scripted EAX, which must come back
// unchanged (the original is NOT void: the full 32 bits are compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_ClassInfo_init.cpp"

LAB_TEST(0x004BFCE0, 40, ZScrollbar_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004BFCE0;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004BFD02});                                                          // the `call 0x0042ce60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006ADD78), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZScrollbar_ClassInfo_init(nullptr, nullptr); });
    }
}
