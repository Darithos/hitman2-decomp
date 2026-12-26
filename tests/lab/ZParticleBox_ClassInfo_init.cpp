// Differential test: ZParticleBox_ClassInfo_init (0x00447D20) against the original code. The ClassInfo constructor 0x0042CE60 is mocked (7 stack args, ECX = static ClassInfo 0x006AB394).
// The mock logs `this` (= the static ClassInfo address) and all 7 arguments and returns a random full EAX, which must come back unchanged (the original returns the callee's EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleBox_ClassInfo_init.cpp"

LAB_TEST(0x00447D20, 37, ZParticleBox_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x00447D20;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0042CE60, (void*)&lab::MockU32<0x0042CE60, U, U, U, U, U, U, U>::fn);      // __thiscall, 7 stack args (RET 28), result in EAX
    cm.sites({0x00447D3F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AB394), 0x30);      // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZParticleBox_ClassInfo_init(junkEcx, junkEdx); });
    }
}
