// Differential test: ZCAMERA_HM2LookAroundCamera_ClassInfo_init (0x004ED5C0) against the original code. The only call (0x00447B50, __thiscall, RET 52 = 13 stack dwords, `this` = the static
// ClassInfo object 0x006AEE78) is mocked: the mock logs `this` and all 13 arguments (including the 16-byte record the original builds on its stack and passes by value) and returns a full random 32-bit EAX, which must come back unchanged
// (the original is NOT void). ESI/EDI are saved and restored by the original (the lab does not compare callee-saved registers).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCAMERA_HM2LookAroundCamera_ClassInfo_init.cpp"

LAB_TEST(0x004ED5C0, 76, ZCAMERA_HM2LookAroundCamera_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004ED5C0;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004ED604});                                                     // the `call 0x00447B50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AEE78), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZCAMERA_HM2LookAroundCamera_ClassInfo_init(nullptr, nullptr); });
}
