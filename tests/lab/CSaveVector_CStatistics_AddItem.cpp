// Differential test: CSaveVector_CStatistics_AddItem (0x00555CB0, __thiscall, one stack argument (the item), RET 4) against the original code.
// The vector { cap, count, data } points at an old array block of 16 elements (0xBC bytes each); cap 0..6 and count max(-1, cap-2)..cap+1 drive both the in-place path (n < cap) and the
// growth path (with 0 / 1 / several elements). 0x004DFA10 (__cdecl operator new, `add esp,4` in the caller) is mocked: logs the size, returns a new 16-element block (random bytes,
// so the vtable stores and the copies are compared). 0x004029D0 (__cdecl operator delete) is a NAKED mock: logs the pointer and EAX - &data[count] (0 when EAX is preloaded like
// the original) and returns that difference / AL replaced / random. The item is a random 0xBC-byte block.
// Not driven: a null allocation (+0xA1 `xor eax,eax`): the original then stores through page 0 (cov_waiver).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CSaveVector_CStatistics_AddItem.cpp"

namespace {
uint8_t* g_new_555cb0 = nullptr;
uint32_t g_eaxf_555cb0 = 0;
uint32_t __cdecl Malloc_555cb0(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); return (uint32_t)(uintptr_t)g_new_555cb0; }
void __cdecl Hfree_555cb0(uint32_t eaxIn, uint32_t p) {
    const uint32_t base = (uint32_t)(uintptr_t)g_new_555cb0;
    lab::rec(0x004029D0u, nullptr, p, eaxIn - base);
    switch (lab::ret32() % 3) {
        case 0: g_eaxf_555cb0 = eaxIn - base; break;
        case 1: g_eaxf_555cb0 = ((eaxIn - base) & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_eaxf_555cb0 = lab::ret32(); break;
    }
}
__declspec(naked) void Mfree_555cb0() {   // __cdecl, one argument (the caller pops it)
    __asm {
        push dword ptr [esp + 4]
        push eax
        call Hfree_555cb0
        add  esp, 8
        mov  eax, dword ptr [g_eaxf_555cb0]
        ret
    }
}
} // namespace

LAB_TEST(0x00555CB0, 375, CSaveVector_CStatistics_AddItem) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00555CB0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&Malloc_555cb0);
    cm.mock(0x004029D0, (void*)&Mfree_555cb0);
    cm.sites({0x00555D27, 0x00555E15});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t item[0xC0];
    static uint8_t oldA[16 * 0xBC + 4];
    static uint8_t newA[16 * 0xBC + 4];
    g_new_555cb0 = newA;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(item, sizeof item);
    sc.add(oldA, sizeof oldA);
    sc.add(newA, sizeof newA);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, item, sizeof item);
        lab::fill(c.rng, oldA, sizeof oldA);
        lab::fill(c.rng, newA, sizeof newA);
        const int32_t cap = (int32_t)c.rng.below(7);
        int32_t cnt = cap - 2 + (int32_t)c.rng.below(4);
        if (cnt < -1) cnt = -1;                                      // n = count + 1 >= 0: a negative n would index before the array (not a real state)
        lab::put32(self, 0, (uint32_t)cap);
        lab::put32(self, 4, (uint32_t)cnt);
        lab::putp(self, 8, oldA);
        const uint32_t r = c.rng.u32();
        lab::Both(c, sc, r,
                  [&] { return original(self, item); },
                  [&] { return h2::impl::CSaveVector_CStatistics_AddItem(self, nullptr, item); });
    }
}
