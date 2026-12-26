// Differential test: ZBoxPrimitive_LevelControl32a_ClassInfo_init (0x004FC780) against the original code. The only call, 0x00447B50 (__thiscall, 13 stack dwords, RET 52), is mocked:
// the mock logs `this` (the static ClassInfo address) and all 13 arguments (including the 16-byte record the original builds on its stack and passes by value) and returns a
// full random 32-bit EAX, which must come back unchanged. (ESI/EDI are saved and restored by the original; the lab does not compare callee-saved registers.)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_LevelControl32a_ClassInfo_init.cpp"

LAB_TEST(0x004FC780, 75, ZBoxPrimitive_LevelControl32a_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004FC780;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004FC7C3});                                                       // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AF3B8), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZBoxPrimitive_LevelControl32a_ClassInfo_init(nullptr, nullptr); });
    }
}
