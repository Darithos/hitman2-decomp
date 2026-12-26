// Differential test: ZWINOBJSPRITEHOLDER_vf031 (0x005AF100) against the original code.
// Mocked: the pool object at this+0x24 (vtable slots 0 dtor(1), 5, 17, 18, 20: 18/20/17 take a pointer to the caller's 12-byte stack local and the mocks write all 12 bytes of it; they log
// `this`, whether the pointer is the one given to slot 18, and the 3 dwords they see, so a wrong buffer or a clobbered buffer shows up) and the direct call 0x005ADEC0 (vf001, thiscall,
// 1 stack arg; returns elem+4). Paths: pool == null (vf001), pool with L[0] != 0 (elem = r + (2-sz)*4), pool with L[0] == 0 (elem = value), vf5 zero (dtor called, with the pool pointer
// re-read as null in some cases) / non-zero; tail append with tail == 0 / != 0. Every pointer that the function dereferences is a "safe" dword (null or inside the test blocks), the new
// header is sometimes placed on `this` (n at this+0x14..0x24) so the re-read of this+0x20 after the header stores is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf031.cpp"

namespace {
uint8_t* g31_self = nullptr;
uint32_t g31_r = 0, g31_vf001Ret = 0;
bool g31_l0zero = false, g31_nullPool = false;
uint32_t* g31_L = nullptr;
uint8_t* g31_pools[4];                                              // 4 pool objects sharing one vtable: the mocks sometimes switch this->0x24 to another one

void g31_switchPool() { const uint32_t r = lab::ret32(); if ((r & 3) == 0) lab::putp(g31_self, 0x24, g31_pools[(r >> 2) & 3]); }
void g31_fillL(uint32_t* L, bool zero0) { L[0] = zero0 ? 0u : (lab::ret32() | 1u); L[1] = lab::ret32(); L[2] = lab::ret32(); }

uint32_t __fastcall G31_18(void* self, void*, uint32_t* L) {            // slot 18 (+0x48): writes the whole 12-byte local, random L[0]
    g31_L = L;
    lab::rec(18, self);
    L[0] = lab::ret32(); L[1] = lab::ret32(); L[2] = lab::ret32();
    g31_switchPool();
    return lab::ret32();
}
uint32_t __fastcall G31_20(void* self, void*, uint32_t* L) {            // slot 20 (+0x50): the test decides whether L[0] ends up zero; returns r (kept by the caller)
    lab::rec(20, self, (uint32_t)(L == g31_L), L[0], L[1], L[2]);
    g31_fillL(L, g31_l0zero);
    g31_switchPool();
    return g31_r;
}
uint32_t __fastcall G31_17(void* self, void*, uint32_t* L) {            // slot 17 (+0x44): result ignored by the caller
    lab::rec(17, self, (uint32_t)(L == g31_L), L[0], L[1], L[2]);
    g31_fillL(L, false);
    g31_switchPool();
    return lab::ret32();
}
uint32_t __fastcall G31_5(void* self, void*) {                           // slot 5 (+0x14): no argument; the whole EAX is tested. Zero about half of the time (then maybe nulls this+0x24)
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (r & 1u) return r | 2u;
    if (g31_nullPool) lab::put32(g31_self, 0x24, 0);
    return 0;
}
uint32_t __fastcall G31_001(void* self, void*, uint32_t value) {         // 0x005ADEC0 (vf001): returns the scripted address
    lab::rec(0x005ADEC0, self, value);
    return g31_vf001Ret;
}
} // namespace

LAB_TEST(0x005AF100, 207, ZWINOBJSPRITEHOLDER_vf031) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AF100;
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vt.set(5, (void*)&G31_5);
    vt.set(17, (void*)&G31_17);
    vt.set(18, (void*)&G31_18);
    vt.set(20, (void*)&G31_20);
    lab::CallMocks cm;
    cm.mock(0x005ADEC0, (void*)&G31_001);
    cm.sites({0x005AF17C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfBlk[0x100], poolObjs[4][0x20], arena[0x400];
    uint8_t* const self = selfBlk + 0x40;
    g31_self = self;
    for (int k = 0; k < 4; ++k) g31_pools[k] = poolObjs[k];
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
        lab::put32(self, 0x18, sz);
        lab::put32(self, 0x1C, safe());
        uint32_t tail = safe();
        if (c.rng.below(4) == 0) tail = n;
        lab::put32(self, 0x20, tail);
        lab::putp(self, 0x24, poolNull ? nullptr : (void*)poolObjs[c.rng.below(4)]);
        const uint32_t value = l0zero && !poolNull ? elem : safe();
        g31_l0zero = l0zero;
        g31_nullPool = c.rng.below(3) == 0;
        g31_r = elem - (2u - sz) * 4u;                                    // elem = r + (2 - sz) * 4
        g31_vf001Ret = elem + 4u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf031(self, nullptr, value); });
    }
}
