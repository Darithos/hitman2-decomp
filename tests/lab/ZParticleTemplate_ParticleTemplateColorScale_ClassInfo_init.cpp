// Differential test: ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init (0x004475F0) against the original code. The ClassInfo constructor 0x00447B50 is mocked
// (__thiscall, 13 stack args = RET 0x34, ECX = the static ClassInfo object 0x006AB288, returns a full EAX): the call log shows ECX and all 13 dwords the original pushes
// (including the 16-byte by-value struct), so a wrong constant, a wrong order or a wrong count is caught.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init.cpp"

LAB_TEST(0x004475F0, 69, ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x004475F0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, U, U, U, U, U, U, U, U, U, U, U, U, U>::fn);      // __thiscall, 13 stack args (RET 0x34), result in EAX
    cm.sites({0x0044762D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AB288), 0x50);        // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init(junkEcx, junkEdx); });
    }
}
