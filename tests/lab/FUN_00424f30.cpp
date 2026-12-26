// Differential test: FUN_00424f30 (0x00424F30) against the original code. __thiscall, three stack arguments (key pointer, value, grow byte), RET 0xC; EAX full
// (AL = 1 / 0 over the bit mask / the capacity). The map gets a MockVT for slots 4 (RET 0xC: writes scripted k / st through its two pointer arguments, logs the key
// pointer) and 5 (RET 8: logs the slot address and the key pointer, returns AL = 0 mostly so the probe walk runs). Direct callees: 0x005C17E0 (RET), 0x005C17F0
// (RET 4: returns a hash below the capacity), 0x005C1820 (RET 4: returns a scripted step), the recursive 0x00424F30 (RET 0xC, logs its arguments).
// Capacity 4 / 8 / 16 / 32 / 64, the used-bit array random or all ones (so the walk overflows: probes > n with grow 0 and 1), count >= capacity or not.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00424f30.cpp"

namespace {
alignas(16) uint8_t g4f30_m[0x40];
alignas(16) uint8_t g4f30_bits[0x10];
alignas(16) uint8_t g4f30_tab[64 * 8];
alignas(16) uint8_t g4f30_key[8];
uint32_t __fastcall u4f30_V4(void* self, void*, uint32_t key, uint32_t pk, uint32_t pst) {
    lab::rec(0x00425090, self, key);
    *reinterpret_cast<uint32_t*>((uintptr_t)pk) = lab::ret32();
    *reinterpret_cast<uint32_t*>((uintptr_t)pst) = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall u4f30_V5(void* self, void*, uint32_t slot, uint32_t key) {
    lab::rec(0x00424BE0, self, slot, key);
    const uint32_t r = lab::ret32();
    return (r % 8u == 0) ? (r | 1u) : (r & 0xFFFFFF00u);
}
uint32_t __fastcall u4f30_M17E0(void* self, void*) { lab::rec(0x005C17E0, self); return lab::ret32(); }
uint32_t __fastcall u4f30_M17F0(void* self, void*, uint32_t k) {
    lab::rec(0x005C17F0, self, k);
    return lab::ret32() % lab::get32(self, 8);
}
uint32_t __fastcall u4f30_M1820(void* self, void*, uint32_t st) { lab::rec(0x005C1820, self, st); return lab::ret32(); }
uint32_t __fastcall u4f30_MSelf(void* self, void*, uint32_t key, uint32_t v, uint32_t g) { lab::rec(0x00424F30, self, key, v, g); return lab::ret32(); }
} // namespace

LAB_TEST(0x00424F30, 345, FUN_00424f30) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint32_t*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00424F30;
    lab::CallMocks cm;
    cm.mock(0x005C17E0, (void*)&u4f30_M17E0);
    cm.mock(0x005C17F0, (void*)&u4f30_M17F0);
    cm.mock(0x005C1820, (void*)&u4f30_M1820);
    cm.mock(0x00424F30, (void*)&u4f30_MSelf);
    cm.sites({0x00424F4B, 0x00424F6D, 0x00424F7B, 0x00424FD9, 0x00424FEC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&u4f30_V4);
    vt.set(5, (void*)&u4f30_V5);
    lab::Scene sc;
    sc.add(g4f30_m, sizeof g4f30_m);
    sc.add(g4f30_bits, sizeof g4f30_bits);
    sc.add(g4f30_tab, sizeof g4f30_tab);
    sc.add(g4f30_key, sizeof g4f30_key);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g4f30_m, sizeof g4f30_m);
        lab::fill(c.rng, g4f30_bits, sizeof g4f30_bits);
        lab::fill(c.rng, g4f30_tab, sizeof g4f30_tab);
        lab::fill(c.rng, g4f30_key, sizeof g4f30_key);
        const uint32_t cap = 4u << (c.rng.u32() % 5u);
        if (c.rng.u32() % 3u == 0) std::memset(g4f30_bits, 0xFF, sizeof g4f30_bits);
        lab::putp(g4f30_m, 0, vt.slot);
        lab::putp(g4f30_m, 4, g4f30_bits);
        lab::put32(g4f30_m, 8, cap);
        lab::put32(g4f30_m, 0x10, (c.rng.u32() & 1) ? cap + (c.rng.u32() & 3u) : c.rng.u32() % cap);
        lab::put32(g4f30_m, 0x14, c.rng.u32() % 8u);
        lab::putp(g4f30_m, 0x18, g4f30_tab);
        const float avg = (float)(c.rng.u32() % 1000u) / 37.0f;
        std::memcpy(g4f30_m + 0x1C, &avg, 4);
        const uint32_t v = c.rng.u32();
        const uint32_t g = (c.rng.u32() & 1) ? (c.rng.u32() & 0xFFFFFF00u) : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(g4f30_m, (const uint32_t*)g4f30_key, v, g); },
                  [&] { return h2::impl::FUN_00424f30(g4f30_m, nullptr, (const uint32_t*)g4f30_key, v, g); });
    }
}
