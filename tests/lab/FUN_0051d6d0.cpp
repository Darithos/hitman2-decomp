// Differential test: FUN_0051d6d0 (0x0051D6D0, __thiscall, 1 stack argument = item, RET 4) against the original code. this (ZHITMAN2-like mock) has a
// MockVT with slots 239 (1 arg), 303 (1 arg), 304 (1 arg), 309 / 310 / 311 (0 args); the two items have slots 115 (1 arg), 204 (0 args), 206 (0 args).
// Every slot whose result can reach EAX (115, 204, 239, 304) is a naked pass-through mock: it logs, and returns either its ENTRY EAX with a scripted AL
// (0 or not) or a random EAX, so a missing / wrong EAX preload shows up. 309 returns item B; 310 / 311 return item A, item B or junk so mode 0 / 1 / 2
// all happen; 206 and 0x0051DB40 (thiscall, RET 4, mocked at 0x0051D74B) return 0 or not; 0x0051DCC0 (thiscall, RET 4, mocked at 0x0051D809).
// g_pSysInterface (0x006A8C64) -> a block whose +0x98 points at an engine block with the byte +0xB98 driven 0 / not 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0051d6d0.cpp"

namespace {
alignas(16) uint8_t Tu6_this[0x1200], Tu6_a[0x40], Tu6_b[0x40], Tu6_sys[0x100], Tu6_edb[0xC00];
uint32_t Tu6_P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t __cdecl Tu6_PassC(uint32_t slot, void* self, uint32_t arg, uint32_t inEax) {
    lab::rec(slot, self, arg);
    const uint32_t al = (lab::ret32() % 3u) ? 0u : ((lab::ret32() | 1u) & 0xFFu);
    const uint32_t base = (lab::ret32() & 1) ? inEax : lab::ret32();
    return (base & 0xFFFFFF00u) | al;
}
__declspec(naked) void Tu6_V115() { __asm { push eax
    push dword ptr [esp + 8]
    push ecx
    push 115
    call Tu6_PassC
    add esp, 16
    ret 4 } }
__declspec(naked) void Tu6_V239() { __asm { push eax
    push dword ptr [esp + 8]
    push ecx
    push 239
    call Tu6_PassC
    add esp, 16
    ret 4 } }
__declspec(naked) void Tu6_V304() { __asm { push eax
    push dword ptr [esp + 8]
    push ecx
    push 304
    call Tu6_PassC
    add esp, 16
    ret 4 } }
__declspec(naked) void Tu6_V204() { __asm { push eax
    push 0
    push ecx
    push 204
    call Tu6_PassC
    add esp, 16
    ret } }
uint32_t __fastcall Tu6_V206(void* self, void*) { lab::rec(206u, self); return (lab::ret32() & 1) ? 0u : lab::ret32(); }
uint32_t __fastcall Tu6_V309(void* self, void*) { lab::rec(309u, self); return Tu6_P(Tu6_b); }
uint32_t __fastcall Tu6_Pick(void* self, uint32_t slot) {
    lab::rec(slot, self);
    switch (lab::ret32() % 3u) { case 0: return Tu6_P(Tu6_a); case 1: return Tu6_P(Tu6_b); default: return lab::ret32(); }
}
uint32_t __fastcall Tu6_V310(void* self, void*) { return Tu6_Pick(self, 310u); }
uint32_t __fastcall Tu6_V311(void* self, void*) { return Tu6_Pick(self, 311u); }
uint32_t __fastcall Tu6_Clips(void* self, void*, uint32_t it) { lab::rec(0x0051DB40u, self, it); return (lab::ret32() & 1) ? 0u : lab::ret32(); }
}

LAB_TEST(0x0051D6D0, 340, FUN_0051d6d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0051D6D0;
    lab::CallMocks cm;
    cm.mock(0x0051DB40, (void*)&Tu6_Clips);
    cm.mock(0x0051DCC0, (void*)&lab::MockU32<0x0051DCC0, uint32_t>::fn);
    cm.sites({0x0051D74B, 0x0051D809});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT tvt, ivt;
    tvt.set(239, (void*)&Tu6_V239);
    tvt.set(303, (void*)&lab::MockU32<303, uint32_t>::fn);
    tvt.set(304, (void*)&Tu6_V304);
    tvt.set(309, (void*)&Tu6_V309);
    tvt.set(310, (void*)&Tu6_V310);
    tvt.set(311, (void*)&Tu6_V311);
    ivt.set(115, (void*)&Tu6_V115);
    ivt.set(204, (void*)&Tu6_V204);
    ivt.set(206, (void*)&Tu6_V206);
    lab::Scene sc;
    sc.add(Tu6_this, sizeof Tu6_this);
    sc.add(Tu6_a, sizeof Tu6_a);
    sc.add(Tu6_b, sizeof Tu6_b);
    sc.add(Tu6_sys, sizeof Tu6_sys);
    sc.add(Tu6_edb, sizeof Tu6_edb);
    sc.globalPtr(0x006A8C64, Tu6_sys, 0);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, Tu6_this, sizeof Tu6_this);
        lab::fill(c.rng, Tu6_a, sizeof Tu6_a);
        lab::fill(c.rng, Tu6_b, sizeof Tu6_b);
        lab::fill(c.rng, Tu6_sys, sizeof Tu6_sys);
        lab::fill(c.rng, Tu6_edb, sizeof Tu6_edb);
        sc.globalPtr(0x006A8C64, Tu6_sys, 0);
        lab::putp(Tu6_sys, 0x98, Tu6_edb);
        lab::putp(Tu6_this, 0, tvt.slot);
        lab::putp(Tu6_a, 0, ivt.slot);
        lab::putp(Tu6_b, 0, ivt.slot);
        if (c.rng.below(3) == 0) lab::put32(Tu6_this, 0x1178, 0);
        if (c.rng.below(4) == 0) lab::put32(Tu6_this, 0x1186, 0);
        if (c.rng.below(2)) Tu6_edb[0xB98] = 0;
        void* item = c.rng.below(3) == 0 ? nullptr : static_cast<void*>(Tu6_a);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tu6_this, item); }, [&] { return h2::impl::FUN_0051d6d0(Tu6_this, nullptr, item); });
    }
}
