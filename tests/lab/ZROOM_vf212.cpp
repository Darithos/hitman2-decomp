// Differential test: ZROOM_vf212 (0x0044E890) against the original code. Lab v2: the only call (0x005BF250, __thiscall, no args, RET plain; takes an item, returns an item pointer that the
// original dereferences at +0x3C) is mocked: it logs its `this` and returns a pointer into test memory (one of the target blocks or the item itself). The test builds
//   room->0xAF  -> a chain of segment nodes (byte count at +8; the next-node link at +0xC for odd counts; (first, last) pairs of item pointers, low 3 bits junk),
//   one array of 0x70-byte items (flag dword at +0x3C steers both tests), target blocks for the mock, and an output array with a randomly chosen start / end (end below start too).
// The node chain is acyclic by construction (links only to later nodes), the pairs always lie inside the item array (a pair with first > last is skipped by the original).
// EAX (the advanced output pointer) is compared as an offset into the output array, the output array and all test blocks are compared after the run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf212.cpp"

namespace {
constexpr int kItems = 24, kNodes = 6, kTargets = 6, kOut = 64;
uint8_t* g_targets[kTargets];

void* __fastcall Mock5BF250(void* self, void*) {
    lab::rec(0x005BF250, self);
    const uint32_t r = lab::ret32();
    if ((r & 7u) == 0) return self;
    return g_targets[(r >> 3) % kTargets];
}
uint32_t flagValue(lab::Rng& r) {
    static const uint32_t k[] = {0, 0x40000000u, 0x10000000u, 0x00004000u, 0x40004000u, 0x50004000u, 0x00400000u, 0x40000000u | 0x00400000u, 0x0FFFBFFFu};
    return (r.below(5) == 0) ? r.u32() : k[r.below(sizeof k / sizeof k[0])];
}
} // namespace

LAB_TEST(0x0044E890, 256, ZROOM_vf212) {
    typedef uint32_t*(__thiscall * Fn)(void*, uint32_t*, uint32_t*);
    const Fn original = (Fn)0x0044E890;
    lab::CallMocks cm;
    cm.mock(0x005BF250, (void*)&Mock5BF250);
    cm.sites({0x0044E927});                                                           // the `call 0x005bf250` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t room[0xC0];
    alignas(16) uint8_t node[kNodes][0x40];
    alignas(16) uint8_t items[kItems][0x70];
    alignas(16) uint8_t target[kTargets][0x70];
    alignas(16) uint32_t out[kOut];
    for (int k = 0; k < kTargets; ++k) g_targets[k] = target[k];
    lab::Scene sc;
    sc.add(room, sizeof room);
    for (auto& b : node) sc.add(b, sizeof b);
    sc.add(items, sizeof items);
    sc.add(target, sizeof target);
    sc.add(out, sizeof out);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, room, sizeof room);
        for (auto& b : node) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, items, sizeof items);
        lab::fill(c.rng, target, sizeof target);
        lab::fill(c.rng, out, sizeof out);
        for (int k = 0; k < kItems; ++k) lab::put32(items[k], 0x3C, flagValue(c.rng));
        for (int k = 0; k < kTargets; ++k) lab::put32(target[k], 0x3C, flagValue(c.rng));
        for (int k = 0; k < kNodes; ++k) {
            const uint32_t n = c.rng.below(10) < 2 ? c.rng.below(2) : c.rng.below(10);             // 0..9 dwords after the header; many small counts
            node[k][8] = (uint8_t)n;
            const bool odd = (n & 1) != 0;
            if (odd) {                                                                           // link to a LATER node (or none)
                const bool link = (k + 1 < kNodes) && c.rng.below(4) != 0;
                lab::put32(node[k], 0xC, link ? (uint32_t)(uintptr_t)node[k + 1 + c.rng.below(kNodes - 1 - k)] : 0u);
            }
            for (uint32_t d = odd ? 0x10 : 0xC; d + 8 <= 0xC + n * 4; d += 8) {                   // pairs of (first, last)
                const uint32_t a = c.rng.below(kItems);
                uint32_t b;
                if (c.rng.below(5) == 0) b = c.rng.below(kItems);                                // may be < a: the original skips such a run
                else { b = a + c.rng.below(5); if (b >= kItems) b = kItems - 1; }
                lab::put32(node[k], d, (uint32_t)(uintptr_t)items[a] | c.rng.below(8));
                lab::put32(node[k], d + 4, (uint32_t)(uintptr_t)items[b] | c.rng.below(8));
            }
        }
        lab::put32(room, 0xAF, c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(kNodes)]);
        const int off = 4 + (int)c.rng.below(9);
        const int len = c.rng.below(8) == 0 ? -(int)c.rng.below(4) : (int)c.rng.below(31);
        uint32_t* const a1 = out + off;
        uint32_t* const a2 = out + off + len;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(room, a1, a2); }, [&] { return h2::impl::ZROOM_vf212(room, nullptr, a1, a2); });
    }
}
