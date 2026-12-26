// Differential test: FUN_005b8c50 (0x005B8C50) against the original code. The allocator object (global 0x006A8C58, reached
// through the .rdata dword 0x006643CC) is a mock with slot 1 (alloc, RET 4: returns the test's table block) and slot 3 (free,
// RET 4: a naked EAX pass-through that logs ECX, its entry EAX and the pointer), or null in a third of the cases (then the
// CRT mocks: 0x005A0D12 free at 0x005B8CB9 / 0x005B8CD4 / 0x005B8D08 / 0x005B8DBF / 0x005B8DEC, 0x005A0D7B alloc at
// 0x005B8D37, both cdecl 1 arg; the free mock is also an EAX pass-through). 0x005B5E30 (payload in ECX, RET 0) is mocked at
// 0x005B8DA6. this->vf011 returns a count 0..8. A consistent list of 0..6 entries (owner = this) and a table of 8 slots.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b8c50.cpp"

namespace {
alignas(16) uint8_t Tz_alloc[0x20], Tz_tab[0x40], Tz_ent[6 * 0x20], Tz_stray[0x20];
uint32_t Tz_Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) { case 0: return eaxIn; case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); default: return lab::ret32(); }
}
uint32_t __cdecl Tz_H3(uint32_t eaxIn, void* ecxIn, uint32_t p) { lab::rec(3u, ecxIn, p); return Tz_Leak(eaxIn); }
__declspec(naked) void Tz_M3() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        call Tz_H3
                                        add  esp, 12
                                        ret  4 } }
uint32_t __fastcall Tz_M1(void* self, void*, uint32_t size) { lab::rec(1u, self, size); return (uint32_t)(uintptr_t)Tz_tab; }
uint32_t __cdecl Tz_HFree(uint32_t eaxIn, uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return Tz_Leak(eaxIn); }
__declspec(naked) void Tz_MFree() { __asm { push dword ptr [esp + 4]
                                           push eax
                                           call Tz_HFree
                                           add  esp, 8
                                           ret } }
uint32_t __cdecl Tz_MAlloc(uint32_t size) { lab::rec(0x005A0D7Bu, nullptr, size); return (uint32_t)(uintptr_t)Tz_tab; }
uint32_t __fastcall Tz_M5e30(void* self, void*) { lab::rec(0x005B5E30u, self); return lab::ret32(); }
uint32_t __fastcall Tz_Vf11(void* self, void*) { lab::rec(11u, self); return lab::ret32() % 9u; }
} // namespace

LAB_TEST(0x005B8C50, 432, FUN_005b8c50) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)(uintptr_t)0x005B8C50;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&Tz_MFree);
    cm.mock(0x005A0D7B, (void*)&Tz_MAlloc);
    cm.mock(0x005B5E30, (void*)&Tz_M5e30);
    cm.sites({0x005B8CB9, 0x005B8CD4, 0x005B8D08, 0x005B8D37, 0x005B8DA6, 0x005B8DBF, 0x005B8DEC});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT avt, svt;
    avt.set(1, (void*)&Tz_M1);
    avt.set(3, (void*)&Tz_M3);
    svt.set(11, (void*)&Tz_Vf11);
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Tz_alloc, sizeof Tz_alloc);
    sc.add(Tz_tab, sizeof Tz_tab);
    sc.add(Tz_ent, sizeof Tz_ent);
    sc.add(Tz_stray, sizeof Tz_stray);
    sc.globalPtr(0x006A8C58, Tz_alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Tz_alloc, sizeof Tz_alloc);
        lab::fill(c.rng, Tz_tab, sizeof Tz_tab);
        lab::fill(c.rng, Tz_ent, sizeof Tz_ent);
        lab::putp(Tz_alloc, 0, avt.slot);
        lab::putp(self, 0, svt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)Tz_alloc, 0);
        const uint32_t k = c.rng.below(7);                     // list length
        for (uint32_t j = 0; j < k; ++j) {
            uint8_t* e = Tz_ent + 0x20 * j;
            lab::putp(e, 0x00, self);
            lab::putp(e, 0x04, j ? (void*)(Tz_ent + 0x20 * (j - 1)) : nullptr);
            lab::putp(e, 0x08, j + 1 < k ? (void*)(Tz_ent + 0x20 * (j + 1)) : nullptr);
        }
        lab::putp(self, 0x18, k ? (void*)Tz_ent : nullptr);
        lab::putp(self, 0x1C, k ? (void*)(Tz_ent + 0x20 * (k - 1)) : nullptr);
        lab::fill(c.rng, Tz_stray, sizeof Tz_stray);
        if (k && c.rng.below(4) == 0) lab::putp(Tz_ent, 0x04, Tz_stray);   // head with a stray prev: drives +0x25 (the stray's next is rewritten)
        const bool noTab = c.rng.below(5) == 0;
        const uint32_t cnt = noTab ? 0u : c.rng.below(9);       // a null table with n < count is the original's own page-0 read
        lab::put32(self, 0x10, cnt);
        lab::putp(self, 0x14, noTab ? nullptr : (void*)Tz_tab);
        for (uint32_t j = 0; j < 8; ++j)                        // table slots: an entry of the list or null
            lab::putp(Tz_tab, 4 * j, (k && c.rng.below(4)) ? (void*)(Tz_ent + 0x20 * c.rng.below(k)) : nullptr);
        int32_t n;
        switch (c.rng.below(4)) {
            case 0: n = -1 - (int32_t)c.rng.below(3); break;
            case 1: n = (int32_t)c.rng.below(9); break;
            default: n = cnt ? (int32_t)c.rng.below(cnt) : 0; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005b8c50(self, nullptr, n); });
    }
}
