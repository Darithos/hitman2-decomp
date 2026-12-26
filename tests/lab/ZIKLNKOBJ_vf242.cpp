// Differential test: ZIKLNKOBJ_vf242 (0x004708A0) against the original code. The original is called through lab::EaxThunk (random K) and K is passed as `entryEax`: the no-list path returns it.
//   Some list mock methods (begin/next, a1 slot 1) swap this+0x1F1 to a second list object (same vtable) so every re-read of the field is observable.
//   Link list = mock object at this+0x1F1 (unaligned): slot 18 begin(it) (writes the whole 12-byte iterator buffer), slot 21 next(it) (logs the 12 bytes, rewrites them, returns 0 or a pointer to a
//   holder block whose dword is the entry object pointer: equal to a1 about half of the time), slot 17 erase(it) (logs the buffer, scripted full EAX). a1 is a mock object with slot 1 (no args,
//   scripted EAX that is complemented and ANDed into this+0x105 AFTER the call) and slot 0 = the deleting destructor: a NAKED pass-through (RET 4, 1 stack arg) that half of the time returns its ENTRY
//   EAX unchanged like the bare `ret` stub 0x00403FE0; the original enters it with EAX = the erase call's result, so the reimplementation only matches if it preloads EAX the same way.
//   The full EAX is compared (entryEax / 0 / holder pointer / vf0 result / erase result).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZIKLNKOBJ_vf242.cpp"

namespace {
void* g_self = nullptr;
uint8_t* g_lists[2] = {nullptr, nullptr};
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a stale pointer in the reimplementation logs another `this`.
void maybeSwap() {
    if ((lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur == (uint32_t)(uintptr_t)g_lists[0]) lab::putp(g_self, 0x1F1, g_lists[1]);
    else if (cur == (uint32_t)(uintptr_t)g_lists[1]) lab::putp(g_self, 0x1F1, g_lists[0]);
}
uint32_t __fastcall S18(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    maybeSwap();
    return lab::ret32();
}
uint32_t __fastcall E1(void* self, void*) {
    lab::rec(1u, self);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return r;
}
alignas(16) uint8_t g_hold[2][16];
uint32_t __fastcall S21(void* self, void*, void* it) {
    lab::rec(21u, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    maybeSwap();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_hold[(r >> 2) & 1];
}
uint32_t __fastcall S17(void* self, void*, void* it) {
    lab::rec(17u, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    return lab::ret32();
}
uint32_t __cdecl H0(void* self, uint32_t eaxIn, uint32_t flag) {
    lab::rec(0u, self, flag);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004708A0, 110, ZIKLNKOBJ_vf242) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004708A0);
    const Fn original = th.as<Fn>();
    lab::MockVT lvt, evt;
    lvt.set(17, (void*)&S17);
    lvt.set(18, (void*)&S18);
    lvt.set(21, (void*)&S21);
    evt.set(0, (void*)&M0);
    evt.set(1, (void*)&E1);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t list2[0x40];
    alignas(16) uint8_t el[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(list2, sizeof list2);
    sc.add(el[0], 0x40);
    sc.add(el[1], 0x40);
    sc.add(g_hold[0], 16);
    sc.add(g_hold[1], 16);
    g_self = self;
    g_lists[0] = list;
    g_lists[1] = list2;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, list2, sizeof list2);
        lab::fill(c.rng, el[0], 0x40);
        lab::fill(c.rng, el[1], 0x40);
        lab::fill(c.rng, g_hold[0], 16);
        lab::fill(c.rng, g_hold[1], 16);
        lab::putp(list, 0, lvt.slot);
        lab::putp(list2, 0, lvt.slot);
        lab::putp(el[0], 0, evt.slot);
        lab::putp(el[1], 0, evt.slot);
        lab::putp(self, 0x1F1, (c.rng.below(6) == 0) ? nullptr : (void*)list);
        uint8_t* a1 = el[c.rng.below(2)];
        for (int h = 0; h < 2; ++h) {
            const uint32_t m = c.rng.below(4);
            if (m != 0) lab::putp(g_hold[h], 0, m == 1 ? (void*)a1 : (void*)el[c.rng.below(2)]);   // equal to a1 (m == 1), either element, or garbage (m == 0)
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZIKLNKOBJ_vf242(self, k, a1); });
    }
}
