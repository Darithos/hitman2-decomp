// Differential test: ZScriptDll_PlotScripts (0x005D5450). __thiscall, one stack argument (key), RET 4, EAX = the number of failed checks. The script table [[this+0xC]+4] is enumerated by
// 0x005DC5C0 (thiscall, 2 stack arguments: index and &out, RET 8; mocked at 0x005D5469 and 0x005D54AC: returns non-zero for index < N (N = 0..4) and writes the scripted entry into *out,
// null about one time in three); per entry 0x005B3060 (thiscall on key, mocked at 0x005D547F), 0x005E79C0 (thiscall on the entry, 0x005D548A) and 0x005B2020 (thiscall with EDX as a
// register input, 0x005D5493: a NAKED pass-through mock that returns its entry EAX / AL-patched / random and zero about one time in three). The mock logs ECX and EDX at each call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScriptDll_PlotScripts.cpp"

namespace {
alignas(16) uint8_t kp450_self[0x20], kp450_mid[0x20], kp450_table[0x20];
uint32_t kp450_N = 0;
uint32_t kp450_entries[8];
uint32_t kp450_res(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __fastcall kp450_Enum(void* self, void*, uint32_t idx, uint32_t* out) {
    lab::rec(0x005DC5C0, self, idx);
    if (idx >= kp450_N) return 0u;
    *out = kp450_entries[idx];
    return 1u;
}
uint32_t __cdecl kp450_H(uint32_t eaxIn, void* ecxIn, uint32_t edxIn) { lab::rec(0x005B2020, ecxIn, eaxIn, edxIn); return kp450_res(eaxIn); }
__declspec(naked) void kp450_Check() { __asm { push edx
                                              push ecx
                                              push eax
                                              call kp450_H
                                              add  esp, 12
                                              ret } }
} // namespace

LAB_TEST(0x005D5450, 111, ZScriptDll_PlotScripts) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005D5450;
    lab::CallMocks cm;
    cm.mock(0x005DC5C0, (void*)&kp450_Enum);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005E79C0, (void*)&lab::MockU32<0x005E79C0>::fn);
    cm.mock(0x005B2020, (void*)&kp450_Check);
    cm.sites({0x005D5469, 0x005D547F, 0x005D548A, 0x005D5493, 0x005D54AC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(kp450_self, sizeof kp450_self);
    sc.add(kp450_mid, sizeof kp450_mid);
    sc.add(kp450_table, sizeof kp450_table);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, kp450_self, sizeof kp450_self);
        lab::fill(c.rng, kp450_mid, sizeof kp450_mid);
        lab::fill(c.rng, kp450_table, sizeof kp450_table);
        lab::putp(kp450_self, 0xC, kp450_mid);
        lab::putp(kp450_mid, 4, kp450_table);
        kp450_N = c.rng.u32() % 6;
        for (auto& e : kp450_entries) e = (c.rng.u32() % 3 == 0) ? 0u : (c.rng.u32() | 1u);
        void* const key = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(kp450_self, nullptr, key); },
                  [&] { return h2::impl::ZScriptDll_PlotScripts(kp450_self, nullptr, key); });
    }
}
