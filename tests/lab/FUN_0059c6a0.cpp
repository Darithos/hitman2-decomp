// Differential test: FUN_0059c6a0 (0x0059C6A0) against the original code. No calls. this, its owner T, a 16-node table (0x16-byte
// nodes, every index word < 16) and a 16-record second table (12-byte records) are random; kind (this+0x20) is 1 or 2 (any other kind
// makes the original read page 0); depth difference 0..40 (shift counts that wrap and that clear the coordinates); step vectors zero,
// small or random (mask zero, short climbs, long climbs). Full EAX and all blocks compared.
#include "lab.h"
#include "../../src/engine/FUN_0059c6a0.cpp"

LAB_TEST(0x0059C6A0, 418, FUN_0059c6a0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0059C6A0;
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t T[0x60];
    alignas(16) uint8_t table[16 * 0x16];
    alignas(16) uint8_t second[16 * 12];
    alignas(16) uint8_t step[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T, sizeof T);
    sc.add(table, sizeof table);
    sc.add(second, sizeof second);
    sc.add(step, sizeof step);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T, sizeof T);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, second, sizeof second);
        lab::fill(c.rng, step, sizeof step);
        for (int k = 0; k < 16; ++k) {
            for (int w = 0; w < 9; ++w) {           // parent (+4) and 8 children (+6..+0x14)
                const uint16_t v = static_cast<uint16_t>(c.rng.u32() & 15u);
                memcpy(table + k * 0x16 + 4 + 2 * w, &v, 2);
            }
            const uint16_t r = static_cast<uint16_t>(c.rng.u32() & 15u);
            memcpy(second + k * 12 + 4, &r, 2);
        }
        const uint32_t sel = c.rng.u32();
        lab::putp(self, 0, T);
        lab::putp(T, 0x53, table);
        lab::putp(T, 0x59, second);
        const uint16_t cell = static_cast<uint16_t>(sel & 15u);
        memcpy(self + 0x16, &cell, 2);
        self[0x20] = (sel & 0x10) ? 1 : 2;
        const uint32_t level = c.rng.u32();
        lab::put32(self, 0x12, level);
        lab::put32(T, 0x37, level + ((sel >> 8) % 41u));
        switch ((sel >> 16) & 3) {
        case 0: memset(step, 0, 6); break;
        case 1:
            for (int k = 0; k < 3; ++k) {
                const int16_t s = static_cast<int16_t>(static_cast<int32_t>(c.rng.u32() % 5u) - 2);
                memcpy(step + 2 * k, &s, 2);
            }
            break;
        default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, step); },
                  [&] { return h2::impl::FUN_0059c6a0(self, nullptr, step); });
    }
}
