// Differential test: ZWINOBJSPRITEHOLDER_vf059 (0x005AEFF0) against the original code.
// Mocked: the pool object at this+0x24 (vtable slots 0 dtor(1), 5, 17, 18, 20: 18/20/17 take a pointer to the caller's 12-byte stack local and the mocks write all 12 bytes of it; they log
// `this`, whether the pointer is the one given to slot 18, and the 3 dwords they see, so a wrong buffer or a clobbered buffer shows up) and the direct call 0x005ADEC0 (vf001, thiscall,
// 1 stack arg; returns elem+4). Paths: pool == null (vf001), pool with L[0] != 0 (elem = r + (2-sz)*4), pool with L[0] == 0 (elem = value), vf5 zero (dtor called, with the pool pointer
// re-read as null in some cases) / non-zero; list insert before a header (prev == 0 / != 0) and the append case (header address == 0; tail == 0 / != 0). Every pointer that the
// function dereferences is a "safe" dword (null or inside the test blocks), the new header is sometimes placed on `this` (n at this+0x14..0x24) so the re-reads of this+0x18 / this+0x20 after
// the header stores are checked, and the header of `pos` is sometimes the new header or one of its neighbours.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf059.cpp"

namespace {
uint8_t* g59_self = nullptr;
uint32_t g59_r = 0, g59_vf001Ret = 0;
bool g59_l0zero = false, g59_nullPool = false;
uint32_t* g59_L = nullptr;
uint8_t* g59_pools[4];                                              // 4 pool objects sharing one vtable: the mocks sometimes switch this->0x24 to another one

void g59_switchPool() { const uint32_t r = lab::ret32(); if ((r & 3) == 0) lab::putp(g59_self, 0x24, g59_pools[(r >> 2) & 3]); }
void g59_fillL(uint32_t* L, bool zero0) { L[0] = zero0 ? 0u : (lab::ret32() | 1u); L[1] = lab::ret32(); L[2] = lab::ret32(); }

uint32_t __fastcall G59_18(void* self, void*, uint32_t* L) {            // slot 18 (+0x48): writes the whole 12-byte local, random L[0]
    g59_L = L;
    lab::rec(18, self);
    L[0] = lab::ret32(); L[1] = lab::ret32(); L[2] = lab::ret32();
    g59_switchPool();
    return lab::ret32();
}
uint32_t __fastcall G59_20(void* self, void*, uint32_t* L) {            // slot 20 (+0x50): the test decides whether L[0] ends up zero; returns r (kept by the caller)
    lab::rec(20, self, (uint32_t)(L == g59_L), L[0], L[1], L[2]);
    g59_fillL(L, g59_l0zero);
    g59_switchPool();
    return g59_r;
}
uint32_t __fastcall G59_17(void* self, void*, uint32_t* L) {            // slot 17 (+0x44): result ignored by the caller
    lab::rec(17, self, (uint32_t)(L == g59_L), L[0], L[1], L[2]);
    g59_fillL(L, false);
    g59_switchPool();
    return lab::ret32();
}
uint32_t __fastcall G59_5(void* self, void*) {                           // slot 5 (+0x14): no argument; the whole EAX is tested. Zero about half of the time (then maybe nulls this+0x24)
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (r & 1u) return r | 2u;
    if (g59_nullPool) lab::put32(g59_self, 0x24, 0);
    return 0;
}
uint32_t __fastcall G59_001(void* self, void*, uint32_t value) {         // 0x005ADEC0 (vf001): returns the scripted address
    lab::rec(0x005ADEC0, self, value);
    return g59_vf001Ret;
}
} // namespace

LAB_TEST(0x005AEFF0, 265, ZWINOBJSPRITEHOLDER_vf059) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005AEFF0;
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vt.set(5, (void*)&G59_5);
    vt.set(17, (void*)&G59_17);
    vt.set(18, (void*)&G59_18);
    vt.set(20, (void*)&G59_20);
    lab::CallMocks cm;
    cm.mock(0x005ADEC0, (void*)&G59_001);
    cm.sites({0x005AF06C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBlk[0x100], poolObjs[4][0x20], arena[0x400];
    uint8_t* const self = selfBlk + 0x40;
    g59_self = self;
    for (int k = 0; k < 4; ++k) g59_pools[k] = poolObjs[k];
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(poolObjs, sizeof poolObjs);
    sc.add(arena, sizeof arena);
    const uint32_t selfA = (uint32_t)(uintptr_t)self;
    const uint32_t arenaA = (uint32_t)(uintptr_t)arena;
    auto safe = [&]() -> uint32_t {                                       // null, or an address inside the arena that leaves room for [p+4]
        const uint32_t r = c.rng.u32();
        if ((r & 3) == 0) return 0;
        return arenaA + 0x40 + 4 * ((r >> 2) % 0xE0);
    };
    for (int i = 0; i < 20000; ++i) {
        for (size_t o = 0; o < sizeof arena; o += 4) lab::put32(arena, o, safe());
        for (size_t o = 0; o < sizeof selfBlk; o += 4) lab::put32(selfBlk, o, safe());
        lab::fill(c.rng, poolObjs, sizeof poolObjs);
        for (int k = 0; k < 4; ++k) lab::putp(poolObjs[k], 0, vt.slot);
        const uint32_t sz = c.rng.below(8);
        const uint32_t pathSel = c.rng.below(10);
        const bool poolNull = pathSel < 3;                                // vf001 path
        const bool l0zero = pathSel >= 7;                                 // elem = value path
        // header n of the new element (elem + sz*4 - 8), sometimes on `this` (this+0x14 .. this+0x24)
        uint32_t n, elem;
        for (;;) {
            n = (c.rng.below(10) < 3) ? selfA + 0x14 + 4 * c.rng.below(5) : arenaA + 0x80 + 4 * c.rng.below(0xC0);
            elem = n + 8u - 4u * sz;
            if (!poolNull && (elem == selfA + 0x18 || elem == selfA + 0x24)) continue;      // the elem store would break this->0x18 / the pool pointer
            break;
        }
        const bool clobberSz = (n == selfA + 0x14 || n == selfA + 0x18);                      // the header stores zero this->0x18 before pos is turned into a header address
        uint32_t m = 0;
        for (;;) {
            const uint32_t msel = c.rng.below(10);
            if (msel < 2 && !clobberSz) {
                m = 0;
            } else if (msel < 5) {
                static const int32_t d[] = {-8, -4, 0, 4, 8};
                m = n + (uint32_t)d[c.rng.below(5)];
            } else {
                m = arenaA + 0x80 + 4 * c.rng.below(0xC0);
            }
            const uint32_t mActual = clobberSz ? m - 4u * sz : m;                                  // the header address the function really reads (this->0x18 re-read as 0)
            if (m != 0 && (m == selfA + 0x18 || mActual == selfA + 0x18)) continue;                // this->0x18 holds a small integer, not a pointer
            break;
        }
        const uint32_t pos = m + 8u - 4u * sz;
        // contents the function reads: [m] (prev of pos) first (m may lie on `this`), then this->0x18, head, tail, pool pointer
        if (m != 0) {
            uint32_t p;
            switch (c.rng.below(5)) {
                case 0: p = 0; break;
                case 1: p = n; break;
                case 2: p = m; break;
                default: p = safe(); break;
            }
            lab::put32((void*)(uintptr_t)m, 0, p);
        }
        lab::put32(self, 0x18, sz);
        lab::put32(self, 0x1C, safe());
        uint32_t tail = safe();
        if (c.rng.below(4) == 0) tail = n;
        lab::put32(self, 0x20, tail);
        lab::putp(self, 0x24, poolNull ? nullptr : (void*)poolObjs[c.rng.below(4)]);
        const uint32_t value = l0zero && !poolNull ? elem : safe();
        g59_l0zero = l0zero;
        g59_nullPool = c.rng.below(3) == 0;
        g59_r = elem - (2u - sz) * 4u;                                    // elem = r + (2 - sz) * 4
        g59_vf001Ret = elem + 4u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pos, value); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf059(self, nullptr, pos, value); });
    }
}
