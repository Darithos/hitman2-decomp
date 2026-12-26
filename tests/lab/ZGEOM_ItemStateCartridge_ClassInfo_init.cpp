// Differential test: ZGEOM_ItemStateCartridge_ClassInfo_init (0x00472950) against the original code. The ClassInfo constructor 0x00447B50 (__thiscall, 13 stack dwords, RET 52) is mocked
// (tests/lab/callmock.h): the mock logs ECX (the static ClassInfo object) and all 13 stack dwords (including the 16-byte record the original builds on its
// stack and passes by value), and returns a full random 32-bit EAX, which must come back unchanged (the original is NOT void).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_ItemStateCartridge_ClassInfo_init.cpp"

LAB_TEST(0x00472950, 75, ZGEOM_ItemStateCartridge_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                                    // no this, no arguments; EAX = the constructor's result
    const Fn original = (Fn)0x00472950;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 13 stack dwords (RET 52)
    cm.sites({0x00472993});                                              // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16] = {};
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.add(reinterpret_cast<void*>(0x006AB9C0), 0x50);                      // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZGEOM_ItemStateCartridge_ClassInfo_init(nullptr, nullptr); });
}
