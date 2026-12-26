// Differential test: ZBaseGeom_GetOwner (0x005BF0F0, __thiscall(byte), RET 4) against the original. `this` is block 0 of a pool of 10 equal blocks (0x80 bytes) linked as a DAG (block k points
// only at blocks > k or null, so the owner walk terminates): the pointer fields +0x08, +0x0C, +0x50, +0x54 are random pool pointers (or null), the unaligned dword at +0x23 is 0x00100021 half
// of the time, +0x30 has bit 0x04000000 half of the time, +0x3C has bit 0x00040000 a third of the time (the g_pSysInterface path, fixture lab::SysIf: [[sys]+0x98]+0xAD8) and the type word the
// mask path tests (bit 0x100000) varies. The byte argument takes 0, 1, random (only its low byte counts: the upper bits are random). EAX compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBaseGeom_GetOwner.cpp"

LAB_TEST(0x005BF0F0, 148, ZBaseGeom_GetOwner) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BF0F0;
    static const int N = 10;
    alignas(16) uint8_t pool[N][0x80];
    lab::SysIf sys;
    lab::Scene sc;
    for (int k = 0; k < N; ++k) sc.add(pool[k], sizeof pool[k]);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        sys.fill(c.rng);
        for (int k = 0; k < N; ++k) {
            lab::fill(c.rng, pool[k], sizeof pool[k]);
            // +0x0C (type block) and +0x08 (owner) are dereferenced unconditionally by the original: always valid; +0x50 / +0x54 are tested for null.
            lab::putp(pool[k], 0x0C, pool[c.rng.below(N)]);
            lab::putp(pool[k], 0x08, pool[k < N - 1 ? k + 1 + (int)c.rng.below(N - 1 - k) : k]);
            for (unsigned off : {0x50u, 0x54u}) {
                if (k == N - 1 || c.rng.below(5) == 0) lab::put32(pool[k], off, 0);
                else lab::putp(pool[k], off, pool[k + 1 + (int)c.rng.below(N - 1 - k)]);
            }
            if (c.rng.below(2)) lab::put32(pool[k], 0x23, 0x100021);
            lab::put32(pool[k], 0x30, c.rng.below(2) ? (c.rng.u32() | 0x4000000u) : (c.rng.u32() & ~0x4000000u));
            lab::put32(pool[k], 0x3C, c.rng.below(3) == 0 ? (c.rng.u32() | 0x40000u) : (c.rng.u32() & ~0x40000u));
            if (c.rng.below(3) == 0) lab::put32(pool[k], 0x23, c.rng.u32() | 0x100000u);
        }
        const uint32_t flag = (c.rng.below(3) == 0) ? (c.rng.u32() & ~0xFFu) : (c.rng.below(2) ? 1u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool[0], flag); }, [&] { return h2::impl::ZBaseGeom_GetOwner(pool[0], nullptr, flag); });
    }
}
