// Differential test: ZTRACKLNKHM2_vf401 (0x0050BCF0) against the original code (3 stack args: result object a1, hit record a2, a3; RET 0xC).
//   this's mock vtable (all methods have the real targets' RET n):
//     slot 217 (RET 12: out = a stack buffer, hit+8, hit+0x14): logs the two record pointers, FILLS THE WHOLE 14-byte region the original gives it (frame+2 .. frame+0xF) with scripted bytes and
//        returns a pointer to a 16-byte block whose first word is random;
//     slot 272 (RET 12: the ADDRESS of a stack slot, a byte, a3): logs the byte and a3 and the 4 bytes currently in that slot (so the replaced low word and the preserved high word are compared),
//        then OVERWRITES the slot (a chosen low byte: 1, 2, 5, 6, 8, 9, 0x11, 0x15, random... or leaves it) and returns a random EAX (stored in res->0x20);
//     slot 36 and slot 165 (RET 4, the address of the 12-byte vector copy): log the 12 bytes behind the pointer; slot 165 returns the zone id (0x11, 0x15, the range edges 0x1B/0x1C/0x2A/0x2B/0x39/0x3A, other
//        values and negative ones: the compares are signed).
//   The hit record's three vector dwords are re-read after the slot-272 call (the mock changes one of them half of the time). Compared: full EAX (= cl - 1), the call log, all blocks.
#include "lab.h"
#include "../../src/engine/ZTRACKLNKHM2_vf401.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_res[0x40];
alignas(16) uint8_t g_hit[0x40];
alignas(16) uint8_t g_wblk[0x10];
lab::MockVT g_vt;

uint32_t __fastcall S217(void* self, void*, uint32_t out, uint32_t p2, uint32_t p3) {
    lab::rec(217u, self, p2, p3);
    uint8_t* o = (uint8_t*)(uintptr_t)out;
    for (int i = 0; i < 14; ++i) o[i] = (uint8_t)lab::ret32();                     // the whole region frame+2 .. frame+0xF
    lab::rec(0x217u, nullptr, (uint32_t)o[0], (uint32_t)o[13]);
    return (uint32_t)(uintptr_t)g_wblk;
}
uint32_t __fastcall S272(void* self, void*, uint32_t slotA, uint32_t b, uint32_t a3) {
    lab::rec(272u, self, b, a3);
    uint32_t* slot = (uint32_t*)(uintptr_t)slotA;
    lab::g_env.log.push_back(*slot);
    const uint32_t r = lab::ret32();
    if (r & 1) {
        static const uint8_t k[] = {1, 2, 5, 6, 8, 9, 0x11, 0x15, 0, 3, 4, 7, 0x16, 0xFF};
        const uint32_t lo = (r & 2) ? k[(r >> 8) % sizeof k] : (uint8_t)(r >> 16);
        *slot = (*slot & 0xFFFFFF00u) | lo;
    }
    if (r & 4) g_hit[0x0C] ^= (uint8_t)(r >> 24);
    return lab::ret32();
}
uint32_t __fastcall S36(void* self, void*, uint32_t vecA) {
    lab::rec(36u, self);
    const uint32_t* v = (const uint32_t*)(uintptr_t)vecA;
    lab::g_env.log.push_back(v[0]); lab::g_env.log.push_back(v[1]); lab::g_env.log.push_back(v[2]);
    return lab::ret32();
}
uint32_t __fastcall S165(void* self, void*, uint32_t vecA) {
    lab::rec(165u, self);
    const uint32_t* v = (const uint32_t*)(uintptr_t)vecA;
    lab::g_env.log.push_back(v[0]); lab::g_env.log.push_back(v[1]); lab::g_env.log.push_back(v[2]);
    static const uint32_t k[] = {0x11, 0x15, 0x1B, 0x1C, 0x2A, 0x2B, 0x39, 0x3A, 0x10, 0x12, 0x14, 0x16, 0, 1, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFE5u, 0x100000011u & 0xFFFFFFFFu};
    const uint32_t r = lab::ret32();
    return (r & 1) ? k[(r >> 8) % (sizeof k / sizeof k[0])] : lab::ret32();
}
} // namespace

LAB_TEST(0x0050BCF0, 338, ZTRACKLNKHM2_vf401) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050BCF0;
    g_vt.set(217, (void*)&S217);
    g_vt.set(272, (void*)&S272);
    g_vt.set(36, (void*)&S36);
    g_vt.set(165, (void*)&S165);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_res, sizeof g_res);
    sc.add(g_hit, sizeof g_hit);
    sc.add(g_wblk, sizeof g_wblk);
    for (int i = 0; i < 20000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_res, sizeof g_res);
        lab::fill(c.rng, g_hit, sizeof g_hit);
        lab::fill(c.rng, g_wblk, sizeof g_wblk);
        lab::putp(g_self, 0, g_vt.slot);
        const uint32_t a1 = (uint32_t)(uintptr_t)g_res, a2 = (uint32_t)(uintptr_t)g_hit, a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3); }, [&] { return h2::impl::ZTRACKLNKHM2_vf401(g_self, nullptr, a1, a2, a3); });
    }
}
