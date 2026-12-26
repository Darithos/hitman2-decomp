// Differential test: CGfxHandlerHitman2_ClassInfo_init (0x005339D0) against the original code. The ClassInfo constructor 0x0042CE60 is mocked (7 stack args, ECX = static ClassInfo).
// The mock logs ECX and all seven arguments and returns a scripted full 32-bit EAX (the real callee returns ECX): the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGfxHandlerHitman2_ClassInfo_init.cpp"

LAB_TEST(0x005339D0, 40, CGfxHandlerHitman2_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x005339D0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, U, U, U, U, U, U, U>::fn);      // __thiscall, 7 stack args (RET 28), result in EAX
    cm.sites({0x005339F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AFF9C), 0x30);      // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::CGfxHandlerHitman2_ClassInfo_init(junkEcx, junkEdx); });
    }
}
