// Differential test: FUN_00429560 (0x00429560) against the original code (__thiscall, no stack argument, plain RET).
// One arena holds the object (at +0xC00) and the 32-byte records (from +0); the word table is a separate block. The counter +0x59 is driven at
// 0, small, 0x1FD (last free), 0x1FE / 0x1FF / 0xFFFFFFFF (full, unsigned) and random; record indices stay < 0x60 so the record is inside the arena,
// and in a quarter of the cases the record base is chosen so that the record's +0x18 / +0x1C stores overlap the counter +0x59 or the base +0x51
// (the store order is visible). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00429560.cpp"

LAB_TEST(0x00429560, 44, FUN_00429560) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00429560;
    alignas(16) static uint8_t arena[0x1000];
    alignas(16) static uint8_t table[0x400];
    uint8_t* self = arena + 0xC00;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(table, sizeof table);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, table, sizeof table);
        uint32_t n;
        switch (c.rng.below(8)) {
            case 0: n = 0; break;
            case 1: n = 0x1FD; break;
            case 2: n = 0x1FE; break;
            case 3: n = 0x1FF; break;
            case 4: n = 0xFFFFFFFFu; break;
            default: n = c.rng.below(0x1FE); break;
        }
        lab::put32(self, 0x59, n);
        lab::putp(self, 0x55, table);
        uint16_t idx = (uint16_t)c.rng.below(0x60);
        if (n < 0x1FE) memcpy(table + n * 2, &idx, 2);
        uintptr_t base = (uintptr_t)arena;
        switch (c.rng.below(4)) {
            case 0: base = (uintptr_t)self + 0x41 - ((uintptr_t)idx << 5); break;            // rec+0x18 = this+0x59 (the counter)
            case 1: base = (uintptr_t)self + 0x59 - 0x1C - ((uintptr_t)idx << 5); break;     // rec+0x1C = this+0x59
            default: break;
        }
        lab::put32(self, 0x51, (uint32_t)base);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00429560(self, nullptr); });
    }
}
