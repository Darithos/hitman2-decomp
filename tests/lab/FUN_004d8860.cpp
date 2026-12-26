// Differential test: FUN_004d8860 (0x004D8860, sniper.cpp): __thiscall, one stack argument (the chain owner `a`), RET 4. EAX is the CALLER's EAX when [a+8] == 0 (entryEax: the original is called
// through lab::EaxThunk, the same K is passed as `entryEax`), else the result of the last slot-21 call. Mocks: 0x005BDB40 at 0x004D8878 (thiscall RET 4, only AL is tested: MockBool), 0x00424300 at
// 0x004D8892 (thiscall RET 4 on E = [[g_pSysInterface]+0x98], sysif fixture), 0x004D85E0 at 0x004D889A (thiscall RET 4); a's slot 21 (+0x54, one stack argument = &cur) is a NAKED EAX pass-through that
// is entered with EAX = &cur (the original's `lea eax,[esp+0xC]`), logs the cursor it finds, ADVANCES the cursor (writes a new scripted value: zero ends the loop) and returns EAX unchanged / AL replaced
// / a full random value. The &cur stack address differs between the two runs, so a returned EAX equal to it is replaced by a tag before the comparison (as ZBoxPrimitive_vf055 does).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004d8860.cpp"

namespace {
uint32_t g_sre4d8860seen = 0;     // &cur of the current run (a stack address)
int g_sre4d8860kind = -1;         // what the last slot-21 call did: 0 = returned its entry EAX, 1 = AL replaced, 2 = full random
int g_sre4d8860calls = 0;
uint32_t sre4d8860_tag(uint32_t r) {
    if (g_sre4d8860seen == 0) return r;
    if (g_sre4d8860kind == 0 && r == g_sre4d8860seen) return 0xB0F0B0F0u;
    if (g_sre4d8860kind == 1 && (r & 0xFFFFFF00u) == (g_sre4d8860seen & 0xFFFFFF00u)) return 0xB0F0B000u | (r & 0xFFu);
    return r;
}
uint32_t __cdecl sre4d8860_H21(uint32_t eaxIn, void* ecxIn, uint32_t* pcur) {
    g_sre4d8860seen = eaxIn;
    lab::rec(21, ecxIn, *pcur, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)pcur));
    const uint32_t r = lab::ret32();
    *pcur = (++g_sre4d8860calls > 6 || (r & 3) == 0) ? 0u : (lab::ret32() | 1u);       // the cursor moves on; 0 ends the loop (forced after 6 rounds)
    g_sre4d8860kind = static_cast<int>((r >> 2) % 3);
    switch (g_sre4d8860kind) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sre4d8860_M21() { __asm { push dword ptr [esp + 4]
                                                 push ecx
                                                 push eax
                                                 call sre4d8860_H21
                                                 add  esp, 12
                                                 ret  4 } }
} // namespace

LAB_TEST(0x004D8860, 88, FUN_004d8860) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004D8860);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x004D85E0, (void*)&lab::MockU32<0x004D85E0, uint32_t>::fn);
    cm.sites({0x004D8878, 0x004D8892, 0x004D889A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t A[0x40];
    lab::MockVT avt;
    avt.set(21, (void*)&sre4d8860_M21);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A);
        sys.fill(c.rng);
        lab::putp(A, 0, avt.slot);
        if ((c.rng.u32() & 7) == 0) lab::put32(A, 8, 0);                      // empty chain: the entryEax path
        else lab::put32(A, 8, c.rng.u32() | 1u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_sre4d8860seen = 0; g_sre4d8860calls = 0; g_sre4d8860kind = -1; const uint32_t r = original(self, A); return sre4d8860_tag(r); },
                  [&] { g_sre4d8860seen = 0; g_sre4d8860calls = 0; g_sre4d8860kind = -1; const uint32_t r = h2::impl::FUN_004d8860(self, k, A); return sre4d8860_tag(r); });
    }
}
