// Differential test: ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init (0x00495DA0) against the original code. The ClassInfo constructor 0x00447B50 is mocked (13 stack args, ECX = static ClassInfo).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init.cpp"

LAB_TEST(0x00495DA0, 73, ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x00495DA0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, U, U, U, U, U, U, U, U, U, U, U, U, U>::fn);   // __thiscall, 13 stack args (RET 52), result in EAX
    cm.sites({0x00495DE1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AC398), 0x40);      // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init(junkEcx, junkEdx); });
    }
}
