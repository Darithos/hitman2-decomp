// Differential test: ZTrackLnkHM2If_addMethodDefinitions (0x00570480, __thiscall(a1), RET 4, entryEax) against the original code, entered through lab::EaxThunk with a random entry EAX K (also the `entryEax` of
// the reimplementation). a1+0xC is a flag byte: zero at the start in 1/6 of the cases, otherwise non-zero and cleared by the mock of 0x00570440 on a scripted call number 1..88 (or never), so every
// `test al,al ; je` exit and the fall-through after the 88th registration are driven.
// Direct callees (mocked, 88 sites 0x00570498 .. 0x00570C4D and 0x00570C59): 0x00570440 (__thiscall RET 4, one argument = the handler address; logs ECX and the argument, returns a scripted full EAX like
// the real one, whose both RET paths write all of EAX) and 0x00584DB0 (__thiscall RET 4, ECX = this, argument a1; NAKED pass-through that logs its entry EAX and sometimes returns it: the function's EAX).
// EAX compared in full. LIMIT: the real registration table [0x006B5968] / the real 0x00584DB0 are not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZTrackLnkHM2If_addMethodDefinitions.cpp"

namespace {
int gUtdA_Calls = 0, gUtdA_ClearAt = 0;
uint8_t* gUtdA_A1 = nullptr;
uint32_t __fastcall utdA_Reg(void* ecx, void* /*edx*/, uint32_t h) {
    lab::rec(0x00570440, ecx, h);
    if (++gUtdA_Calls == gUtdA_ClearAt) gUtdA_A1[0xC] = 0;
    return lab::ret32();
}
uint32_t utdA_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl utdA_FinC(uint32_t eaxIn, void* ecx, uint32_t a) { lab::rec(0x00584DB0, ecx, a, eaxIn); return utdA_pol(eaxIn); }
__declspec(naked) void utdA_Fin() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call utdA_FinC
                                            add  esp, 12
                                            ret  4 } }
}

LAB_TEST(0x00570480, 2019, ZTrackLnkHM2If_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00570480);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00570440, (void*)&utdA_Reg);
    cm.mock(0x00584DB0, (void*)&utdA_Fin);
    cm.sites({0x00570498, 0x005704AF, 0x005704C6, 0x005704DD, 0x005704F4, 0x0057050B, 0x00570522, 0x00570539, 0x00570550, 0x00570567, 0x0057057E, 0x00570595, 0x005705AC, 0x005705C3, 0x005705DA,
              0x005705F1, 0x00570608, 0x0057061F, 0x00570636, 0x0057064D, 0x00570664, 0x0057067B, 0x00570692, 0x005706A9, 0x005706C0, 0x005706D7, 0x005706EE, 0x00570705, 0x0057071C, 0x00570733,
              0x0057074A, 0x00570761, 0x00570778, 0x0057078F, 0x005707A6, 0x005707BD, 0x005707D4, 0x005707EB, 0x00570802, 0x00570819, 0x00570830, 0x00570847, 0x0057085E, 0x00570875, 0x0057088C,
              0x005708A3, 0x005708BA, 0x005708D1, 0x005708E8, 0x005708FF, 0x00570916, 0x0057092D, 0x00570944, 0x0057095B, 0x00570972, 0x00570989, 0x005709A0, 0x005709B7, 0x005709CE, 0x005709E5,
              0x005709FC, 0x00570A13, 0x00570A2A, 0x00570A41, 0x00570A58, 0x00570A6F, 0x00570A86, 0x00570A9D, 0x00570AB4, 0x00570ACB, 0x00570AE2, 0x00570AF9, 0x00570B10, 0x00570B27, 0x00570B3E,
              0x00570B55, 0x00570B6C, 0x00570B83, 0x00570B9A, 0x00570BB1, 0x00570BC8, 0x00570BDB, 0x00570BEE, 0x00570C01, 0x00570C14, 0x00570C27, 0x00570C3A, 0x00570C4D, 0x00570C59});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x20], A1[0x20];
    gUtdA_A1 = A1;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(A1, sizeof A1);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, A1, sizeof A1);
        A1[0xC] = c.rng.below(6) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
        const int clearAt = (int)c.rng.below(92);                                  // 0 / 89..91: never (all 88 registrations); 1..88: after that registration
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { gUtdA_Calls = 0; gUtdA_ClearAt = clearAt; return original(self, A1); },
                  [&] { gUtdA_Calls = 0; gUtdA_ClearAt = clearAt; return h2::impl::ZTrackLnkHM2If_addMethodDefinitions(self, k, A1); });
    }
}
