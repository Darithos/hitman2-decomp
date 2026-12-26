// Differential test: ZParticleTemplate_ClassInfo_init (0x00445B40) against the original code. The ClassInfo constructor 0x0042CE60 is mocked (__thiscall, 7 stack args, RET 28, ECX = static ClassInfo);
// the mock logs `this` and all seven arguments and returns a random full 32-bit EAX, which must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_ClassInfo_init.cpp"

LAB_TEST(0x00445B40, 40, ZParticleTemplate_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x00445B40;
    typedef uint32_t U;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, U, U, U, U, U, U, U>::fn);      // __thiscall, 7 stack args (RET 28), result in EAX
    cm.sites({0x00445B62});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AB304), 0x30);      // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZParticleTemplate_ClassInfo_init(junkEcx, junkEdx); });
    }
}
