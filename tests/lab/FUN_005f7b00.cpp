// Differential test: FUN_005f7b00 (0x005F7B00) against the original code (__thiscall, one stack argument, RET 4): finds the entry whose dword +4 equals the key in the embedded list object
// O = this+0x1212 through its slots 18 (begin, fills a 12-byte iterator) and 20 (step: returns an entry, it[0] != 0 continues).
//  * slot 18 mock: writes three scripted dwords into the iterator, logs only O (the iterator address is a stack address);
//  * slot 20 mock: logs O, whether the entry EAX equals the iterator pointer argument (the original's `lea eax,[esp+8]`) and the iterator dwords; rewrites it[0] (zero about a third of the time ends
//    the iteration), returns one of four entry blocks (whose dword +4 is the key about a third of the time); never the entry EAX (a stack address).
// The unreachable O == 0 path (this == 0xFFFFEDEE) is not driven (cov_waiver in the source header).
#include "lab.h"
#include "../../src/engine/FUN_005f7b00.cpp"

namespace {
alignas(16) uint8_t g_s7b00_node[4][0x10];

uint32_t __fastcall S7B00_M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl S7B00_H20(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    lab::rec(20, ecxv, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)it), it[0], it[1], it[2]);
    const uint32_t r = lab::ret32();
    it[0] = (r % 3 == 0) ? 0u : (lab::ret32() | 1u);
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return (uint32_t)(uintptr_t)g_s7b00_node[(r >> 8) & 3];
}
__declspec(naked) void S7B00_M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call S7B00_H20
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F7B00, 86, FUN_005f7b00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F7B00;
    lab::MockVT vt;
    vt.set(18, (void*)&S7B00_M18);
    vt.set(20, (void*)&S7B00_M20);
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : g_s7b00_node) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : g_s7b00_node) lab::fill(c.rng, n, sizeof n);
        const uint32_t key = c.rng.u32();
        for (auto& n : g_s7b00_node) if (c.rng.below(3) == 0) lab::put32(n, 4, key);
        lab::putp(self, 0x1212, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005f7b00(self, nullptr, key); });
    }
}
