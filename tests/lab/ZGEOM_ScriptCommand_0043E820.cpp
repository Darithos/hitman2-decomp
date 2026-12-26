// Differential test: ZGEOM_ScriptCommand_0043E820 (0x0043E820) against the original code. Global fixture: g_pScriptDll (0x006A8C7C, a POINTER global, declared) points at a mock block whose vtable slot 23 (+0x5C) is a
// NAKED mock (three stack arguments, RET 12) that logs ECX, its entry EAX and the three arguments and then, like a real callee may, returns its entry EAX unchanged / with only AL replaced / a
// random value (so a missing EAX preload in the reimplementation shows up in the call log and in the compared full EAX). The pointer chain this+0x10 -> +0x1C -> +4 -> +4 is driven through every
// null exit (EAX = 0, no call) and the full path.
#include "lab.h"
#include "../../src/game/ZGEOM_ScriptCommand_0043E820.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);           // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H3(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(slot, self, a, b, c, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M23() {               // __thiscall slot, three stack arguments, RET 12: H3(slot, eax, ecx, a, b, c)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        push 23
        call H3
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x0043E820, 47, ZGEOM_ScriptCommand_0043E820) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E820;
    lab::MockVT vt;
    vt.set(23, (void*)&M23);
    alignas(16) uint8_t self[0x40], a[0x40], b[0x40], cc[0x40], script[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    sc.add(cc, sizeof cc);
    sc.globalPtr(0x006A8C7C, script, sizeof script);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, cc, sizeof cc);
        lab::fill(c.rng, script, sizeof script);
        lab::putp(script, 0, vt.slot);
        const uint32_t pick = c.rng.below(8);
        lab::putp(self, 0x10, pick == 0 ? nullptr : a);
        lab::putp(a, 0x1C, pick == 1 ? nullptr : b);
        lab::putp(b, 0x4, cc);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGEOM_ScriptCommand_0043E820(self, nullptr, a1, a2); });
    }
}
