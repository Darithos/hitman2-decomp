// Differential test: ZCAMERA_ClassInfo_init (0x0042FD00) against the original code. The only call (0x0042CE60, __thiscall, RET 28 = 7 stack dwords, `this` = the static
// ClassInfo object 0x006A8DAC) is mocked: the mock logs `this` and all 7 arguments and returns a full random 32-bit EAX, which must come back unchanged
// (the original is NOT void). ESI/EDI are saved and restored by the original (the lab does not compare callee-saved registers).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCAMERA_ClassInfo_init.cpp"

LAB_TEST(0x0042FD00, 40, ZCAMERA_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0042FD00;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0042FD22});                                                     // the `call 0x0042CE60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006A8DAC), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZCAMERA_ClassInfo_init(nullptr, nullptr); });
}
