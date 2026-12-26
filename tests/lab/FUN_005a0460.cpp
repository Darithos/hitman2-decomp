// Differential test: FUN_005a0460 (0x005A0460, __thiscall(src, alloc), RET 8) against the original code.
// Blocks (random before every run, compared afterwards): `this` (0x90 bytes; byte +4 zero or not; when alloc != 1 the eleven array pointer fields point
// into the destination arena), the stream (0x600 bytes, built in the stream's own format with every count 0..8 and the width +0x29 0..8, so the arrays
// fit their 0x100-byte arena slots; the bytes between the counts random), and the destination arena (12 slots of 0x100 bytes).
// alloc is driven 1 (every array allocated), 0, 2 and random. The allocator 0x004DFA10 (__cdecl(size), plain RET, reads no ECX) is a __cdecl mock that
// logs the size and returns one of the 12 arena slots (scripted, so two arrays may share a slot: both sides alike).
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005a0460.cpp"

namespace {
uint8_t* uqa0_arena = nullptr;

uint32_t __cdecl uqa0_Alloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    return (uint32_t)(uintptr_t)(uqa0_arena + 0x100 * (lab::ret32() % 12));
}

struct uqa0_S {
    uint8_t* b; uint32_t o;
    void u16(uint16_t v) { std::memcpy(b + o, &v, 2); o += 2; }
    void skip(uint32_t n) { o += n; }
};
} // namespace

LAB_TEST(0x005A0460, 1023, FUN_005a0460) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x005A0460;
    alignas(16) static uint8_t self[0x90], st[0x600], arena[12 * 0x100];
    uqa0_arena = arena;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&uqa0_Alloc);
    cm.sites({0x005A0499, 0x005A04E6, 0x005A053C, 0x005A0594, 0x005A05DF, 0x005A0633, 0x005A0688, 0x005A06DC, 0x005A0727, 0x005A0734, 0x005A0798});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(st, sizeof st);
    sc.add(arena, sizeof arena);
    static const uint32_t kPtr[11] = {0x53, 0x59, 0x71, 0x5F, 0x65, 0x87, 0x8B, 0x6B, 0x77, 0x7B, 0x81};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, st, sizeof st);
        lab::fill(c.rng, arena, sizeof arena);
        if (c.rng.coin()) self[4] = 0;
        for (int k = 0; k < 11; ++k) lab::putp(self, kPtr[k], arena + 0x100 * c.rng.below(12));
        // the stream
        uqa0_S s{st, 0};
        auto cnt = [&]() -> uint16_t { return (uint16_t)(c.rng.below(5) == 0 ? 0 : c.rng.below(9)); };
        s.skip(4);
        const uint16_t w = cnt();
        s.u16(w);
        uint16_t n = cnt(); s.u16(n); s.skip(n * 0x16u);
        n = cnt(); s.u16(n); s.skip(n * 12u);
        n = cnt(); s.u16(n); s.skip(n * (uint32_t)w * 4u);
        n = cnt(); s.u16(n); s.skip(n * 4u);
        n = cnt(); s.u16(n); s.skip(n * 10u);
        n = cnt(); s.u16(n); s.skip(n * 12u);
        if (self[4] != 0) s.skip(n * 4u);
        n = cnt(); s.u16(n); s.skip(n * 4u);
        n = cnt(); s.u16(n); s.skip(n * 10u + n);
        n = cnt(); s.u16(n); s.skip(n);
        // five vectors and two dwords follow (random)
        const uint32_t k = c.rng.below(5);
        const uint32_t alloc = k < 2 ? 1u : k == 2 ? 0u : k == 3 ? 2u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, st, alloc); },
                  [&] { return h2::impl::FUN_005a0460(self, nullptr, st, alloc); });
    }
}
