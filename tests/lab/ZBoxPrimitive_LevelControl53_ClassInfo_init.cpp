// Differential test: ZBoxPrimitive_LevelControl53_ClassInfo_init (0x005009A0) against the original code. The only call (0x00447B50, __thiscall, RET 52 = 13 stack dwords, `this` = the static
// ClassInfo object 0x006AF7C8) is mocked: the mock logs `this` and all 13 arguments (including the 16-byte record the original builds on its stack and passes by value) and returns a full random 32-bit EAX, which must come back unchanged
// (the original is NOT void). ESI/EDI are saved and restored by the original (the lab does not compare callee-saved registers).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_LevelControl53_ClassInfo_init.cpp"

LAB_TEST(0x005009A0, 75, ZBoxPrimitive_LevelControl53_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x005009A0;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005009E3});                                                     // the `call 0x00447B50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AF7C8), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZBoxPrimitive_LevelControl53_ClassInfo_init(nullptr, nullptr); });
}
