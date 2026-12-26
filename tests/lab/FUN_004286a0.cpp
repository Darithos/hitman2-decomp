// Differential test: FUN_004286a0 (0x004286A0) against the original code.
// A chain of up to three pair blocks (0x60 bytes each; n odd = link to the next block, capacity n + 0..3), an object arena `objs`
// (a2 = objs+0x100, a3 = objs+0x200, keys at +0x50 of the pair targets set to the search key half of the time), pairs that miss on the
// type, miss on the key, match the c == Q+0x70 test or the s == P-0x70 test; head null or not. The direct callee 0x005B07F0
// (__thiscall, RET 8, reads ECX) is mocked: it logs (ecx, size, 1) and returns an offset 0..0x30 (step 0x10) into the pool at this+4.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004286a0.cpp"

namespace {
uint32_t __fastcall FUN_004286a0_M5B07F0(void* self, void*, uint32_t size, uint32_t flag) {
    lab::rec(0x005B07F0, self, size, flag);
    return (lab::ret32() & 3u) * 0x10u;
}
} // namespace

LAB_TEST(0x004286A0, 429, FUN_004286a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint8_t*, uint8_t*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004286A0;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&FUN_004286a0_M5B07F0);
    cm.sites({0x004287E8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t alloc[0x10];
    alignas(16) uint8_t pool[0x100];
    alignas(16) uint8_t blocks[3][0x60];
    alignas(16) uint8_t objs[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.add(pool, sizeof pool);
    for (int b = 0; b < 3; ++b) sc.add(blocks[b], sizeof blocks[b]);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, pool, sizeof pool);
        for (int b = 0; b < 3; ++b) lab::fill(c.rng, blocks[b], sizeof blocks[b]);
        lab::fill(c.rng, objs, sizeof objs);
        lab::putp(self, 0, alloc);
        lab::putp(self, 4, pool);
        uint8_t* a2 = objs + 0x100;
        const uint32_t a3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(objs + 0x200));
        const uint32_t a4 = c.rng.u32() & 7u;
        const uint32_t a5 = c.rng.u32() & 0x3Fu;
        const uint32_t key = lab::get32(a2, 0x50);
        const uint32_t P = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)) | a4;
        const uint32_t Q = a3 | a4;
        const uint32_t nb = 1 + c.rng.u32() % 3u;
        for (uint32_t b = 0; b < nb; ++b) {
            uint8_t* blk = blocks[b];
            const bool link = b + 1 < nb || (c.rng.u32() & 3u) == 0;
            const uint32_t pairs = c.rng.u32() % 6u;
            const uint32_t n = pairs * 2u + (link ? 1u : 0u);
            blk[8] = static_cast<uint8_t>(n);
            blk[9] = static_cast<uint8_t>(n + c.rng.u32() % 4u);
            uint32_t off = 0xC;
            if (link) {
                lab::putp(blk, off, (b + 1 < nb) ? (void*)blocks[b + 1] : nullptr);
                off += 4;
            }
            for (uint32_t k = 0; k < pairs; ++k, off += 8) {
                const uint32_t kind = c.rng.u32() % 5u;
                uint8_t* tgt = objs + 8u * (c.rng.u32() % 64u);
                uint32_t cv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tgt)) | ((kind == 0) ? ((a4 + 1u) & 7u) : a4);
                uint32_t sv = c.rng.u32();
                if (kind == 2) cv = Q + 0x70u;                 // ret path 1 candidate
                if (kind == 3) sv = P - 0x70u;                 // ret path 2 candidate
                if (kind != 0 && (c.rng.u32() & 1u)) {
                    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(cv & 0xFFFFFFF8u)), 0x50, key);
                }
                lab::put32(blk, off, cv);
                lab::put32(blk, off + 4, sv);
            }
        }
        uint8_t* head = ((c.rng.u32() & 7u) == 0) ? nullptr : blocks[0];
        if (head && (c.rng.u32() & 7u) == 0) {                     // n <= 1: walk skipped (n = 1: only the link)
            head[8] = static_cast<uint8_t>(c.rng.u32() & 1u);
            if (head[8] == 1) lab::putp(head, 0xC, (nb > 1) ? (void*)blocks[1] : nullptr);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, head, a2, a3, a4, a5); },
                  [&] { return h2::impl::FUN_004286a0(self, nullptr, head, a2, a3, a4, a5); });
    }
}
