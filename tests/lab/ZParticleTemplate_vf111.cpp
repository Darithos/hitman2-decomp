// Differential test: ZParticleTemplate_vf111 (0x00446200) against the original code. Lab v2: the base hook 0x0043C870 (__thiscall, 1 stack arg) is mocked, the allocator 0x004DFA10 (__cdecl,
// two call sites) returns pointers into one destination block at random offsets (the copy loop then writes there; the post-state compares it), and the source's virtual slot 115 (argument
// 0x2000E5) returns a scripted EAX: AL = 0 about a third of the time (with random bits 8..31: the function must return the whole value) else a random non-zero AL.
// Source strings (the dwords at src+0x48 and src+0x50) are null a quarter of the time each, else point into a string pool with NULs every <= 0x30 bytes (strlen 0, 1, many).
// Three layouts: (a) src and this in separate random blocks, (b) src == this (the string copy then copies onto itself: [src+0x50] is RE-READ after the store of the new pointer),
// (c) src overlapping this at aligned distances in both directions (all dwords of that arena are valid string pointers so any smeared field is still a readable string): the 0x80-byte
// `rep movsd` tail and the field copies overlap in the same order as the original. The returned EAX is the dword src+0x4C as read before the tail copy.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_vf111.cpp"

namespace {
alignas(16) uint8_t g_dst[0x400];
alignas(16) uint8_t g_strs[0x400];
int g_nalloc = 0;                                                                      // allocations of this run: each gets its OWN part of the destination block
uint32_t __fastcall MBase(void* self, void*, void* a) {                                // 0x0043C870: the first call of every run: resets the allocation counter
    lab::rec(0x0043C870u, self, a);
    g_nalloc = 0;
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t off = (uint32_t)(g_nalloc++ & 1) * 0x180u + (lab::ret32() & 0x7Fu);   // (disjoint: a forward copy into an overlapping source would smear forever)
    return (uint32_t)(uintptr_t)(g_dst + off);
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115u, self, a);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    return (k % 3 == 0) ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1u + (r % 255u)));
}
uint32_t randPtr(lab::Rng& rng, bool nullOk) {
    if (nullOk && rng.below(4) == 0) return 0u;
    return (uint32_t)(uintptr_t)(g_strs + rng.below(0x3C0));
}
} // namespace

LAB_TEST(0x00446200, 248, ZParticleTemplate_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                   // RET 4
    const Fn original = (Fn)0x00446200;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&MBase);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.sites({0x00446209, 0x0044626D, 0x004462AA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    alignas(16) static uint8_t arena[0x400];
    alignas(16) static uint8_t other[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(other, sizeof other);
    sc.add(g_dst, sizeof g_dst);
    sc.add(g_strs, sizeof g_strs);
    static const int deltas[] = {4, 8, 12, 0x10, 0x28, 0x2C, 0x30, 0x48, 0x50, 0x54, 0x58, 0x5C, 0x78, 0x7C, 0x80, 0x84, 0xD8, 0xDC};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        lab::fill(c.rng, g_strs, sizeof g_strs);
        for (uint32_t k = 0x2F; k < sizeof g_strs; k += 0x30) g_strs[k] = 0;            // a terminator in every 0x30 bytes
        for (int k = 0; k < 24; ++k) g_strs[c.rng.below(sizeof g_strs)] = 0;           // plus random short strings
        for (uint32_t k = 0x2F; k < sizeof g_dst; k += 0x30) g_dst[k] = 0;              // the destination block is as NUL-rich (copied-onto-itself / smeared pointers stay readable)
        const uint32_t mode = c.rng.below(4);
        uint8_t* self = arena + 0x100 + 4 * c.rng.below(4);
        uint8_t* src;
        if (mode == 0) {                                                                // separate blocks (the unaligned variant too)
            self = arena + 0x100 + c.rng.below(5);
            src = other + c.rng.below(5);
            lab::putp(src, 0x50, (void*)(uintptr_t)randPtr(c.rng, true));
            lab::putp(src, 0x48, (void*)(uintptr_t)randPtr(c.rng, true));
            lab::putp(src, 0, vt.slot);
        } else {
            for (uint32_t k = 0; k + 4 <= sizeof arena; k += 4) lab::put32(arena, k, randPtr(c.rng, false));
            if (mode == 1) src = self;
            else {
                int d = deltas[c.rng.below(sizeof deltas / sizeof deltas[0])];
                if (c.rng.coin()) d = -d;
                src = self + d;
            }
            // keep the two string fields readable pointers or null in any layout
            lab::putp(src, 0x50, (void*)(uintptr_t)randPtr(c.rng, true));
            lab::putp(src, 0x48, (void*)(uintptr_t)randPtr(c.rng, true));
            lab::putp(src, 0, vt.slot);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZParticleTemplate_vf111(self, nullptr, src); });
    }
}
