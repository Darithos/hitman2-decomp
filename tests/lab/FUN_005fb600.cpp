// Differential test: FUN_005fb600 (0x005FB600) against the original code (__thiscall, one stack argument, RET 4): iterates the object at this+8 through its virtual slots 18 (begin, writes a
// 12-byte iterator into the caller's local) and 21 (next, returns an entry or 0) until the entry whose dword +4 equals the key is found.
//  * slot 18 mock: writes three scripted dwords into the iterator; logs only `this` (the iterator address is a stack address and differs between the runs);
//  * slot 21 mock: NAKED pass-through (callee-EAX rule): logs `this`, the entry EAX and the three iterator dwords; returns its entry EAX (= the vtable pointer) unchanged, 0, or an entry block;
//  * this+8 is re-read before every step: the slot 21 mock sometimes switches this+8 between two mock objects (logged by `this`).
#include "lab.h"
#include "../../src/engine/FUN_005fb600.cpp"

namespace {
alignas(16) uint8_t g_sb600_obj[2][0x40];
alignas(16) uint8_t g_sb600_node[4][0x10];
alignas(16) uint8_t g_sb600_self[0x40];

uint32_t __fastcall SB600_M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl SB600_H21(void* ecxv, uint32_t eaxIn, const uint32_t* it) {
    lab::rec(21, ecxv, eaxIn, it[0], it[1], it[2]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 3) lab::putp(g_sb600_self, 8, g_sb600_obj[(r >> 8) & 1]);      // the next step may use another object
    switch (r % 6) {
        case 0: return eaxIn;
        case 1: return 0;
        default: return (uint32_t)(uintptr_t)g_sb600_node[(r >> 4) & 3];
    }
}
__declspec(naked) void SB600_M21() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call SB600_H21
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FB600, 80, FUN_005fb600) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FB600;
    lab::MockVT vt;
    vt.set(18, (void*)&SB600_M18);
    vt.set(21, (void*)&SB600_M21);
    lab::Scene sc;
    sc.add(g_sb600_self, sizeof g_sb600_self);
    for (auto& o : g_sb600_obj) sc.add(o, sizeof o);
    for (auto& n : g_sb600_node) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_sb600_self, sizeof g_sb600_self);
        for (auto& o : g_sb600_obj) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        for (auto& n : g_sb600_node) lab::fill(c.rng, n, sizeof n);
        const uint32_t key = c.rng.u32();
        for (auto& n : g_sb600_node) if (c.rng.below(3) == 0) lab::put32(n, 4, key);
        lab::putp(g_sb600_self, 8, c.rng.below(8) == 0 ? nullptr : g_sb600_obj[c.rng.below(2)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_sb600_self, key); },
                  [&] { return h2::impl::FUN_005fb600(g_sb600_self, nullptr, key); });
    }
}
