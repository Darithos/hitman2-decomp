// Differential test: ZEngineDataBase_LoadGame2 (0x0041C9D0) against the original code.
//   * Global fixtures: 0x006A8C64 (g_pSysInterface, sysif.h; +0x18A8 request flag, +0x18A0 / +0x189C / +0x1704 objects (null cases for the first two), +0x98 replaced by a 0x6000-byte
//     engine block so that +0xAD8 (item list) and the unaligned pointer at +0x5D1B fit) and 0x006A8C7C (pointer, null case driven).
//   * Direct calls mocked (tests/lab/callmock.h): 0x004DFA10 (cdecl alloc), 0x0042B790 / 0x0042B9B0 / 0x0042B800 / 0x0042B9D0 / 0x0041C280 / 0x0042B7D0 (thiscall on the stack object O: the mock
//     logs the CONTENTS of O (a stack address cannot be compared) and scribbles over its whole 0x24 bytes), 0x00426D30 (also re-points sys+0x18A0 sometimes: the re-read after it is tested),
//     0x004029D0 (cdecl), 0x00425530.
//   * Virtual slots on sys (3, 4), sys+0x18A0 (16, 17), sys+0x189C (34), sys+0x1704 (35), the second global (51), the item list (21, writes the iterator slot A), the object at engine+0x5D1B (0).
//   * EAX: sys pointer on the early path, else the (scripted, full 32 bits) result of the destructor call 0x0042B7D0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_LoadGame2.cpp"

namespace {
uint8_t* g_items[3] = {};
uint8_t* g_alt = nullptr;
uint8_t* g_sys = nullptr;

void scrib(uint8_t* o) { for (int k = 0; k < 9; ++k) lab::put32(o, 4 * k, lab::ret32()); }
void logO(uint32_t slot, const void* self, const uint8_t* o) { lab::rec(slot, self, lab::get32(o, 0), lab::get32(o, 4), lab::get32(o, 8), lab::get32(o, 0x10), lab::get32(o, 0x20)); }

uint32_t __cdecl MAlloc(uint32_t size) { lab::rec(0x004DFA10u, nullptr, size); return lab::ret32(); }
uint32_t __cdecl MFree(uint32_t p) { lab::rec(0x004029D0u, nullptr, p); return lab::ret32(); }
// thiscall on O, first call (O not initialised yet): log the arguments only, then scribble
template <unsigned S, class... A> struct MCtor { static uint32_t __fastcall fn(uint8_t* o, void*, A... a) { lab::rec(S, nullptr, a...); scrib(o); return lab::ret32(); } };
// thiscall on O afterwards: log the contents of O and the arguments, scribble half of the time
template <unsigned S, class... A> struct MOn { static uint32_t __fastcall fn(uint8_t* o, void*, A... a) { lab::rec(S, nullptr, a...); logO(S, nullptr, o); if (lab::ret32() & 1) scrib(o); return lab::ret32(); } };
uint32_t __fastcall M426D30(void* self, void*, uint8_t* o) {
    lab::rec(0x00426D30u, self);
    logO(0x00426D30u, self, o);
    scrib(o);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_sys, 0x18A0, (r & 4) ? 0u : (uint32_t)(uintptr_t)g_alt);
    return lab::ret32();
}
template <unsigned S> struct MV { static uint32_t __fastcall fn(void* self, void*, uint8_t* o) { lab::rec(S, self); logO(S, self, o); if (lab::ret32() & 1) scrib(o); return lab::ret32(); } };
uint32_t __fastcall M21(void* self, void*, uint8_t* a) {
    lab::rec(21u, self);
    const uint32_t r = lab::ret32();
    lab::put32(a, 0, (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_items[r % 3]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041C9D0, 487, ZEngineDataBase_LoadGame2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041C9D0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x0042B790, (void*)&MCtor<0x0042B790, uint32_t, uint32_t>::fn);
    cm.mock(0x0042B9B0, (void*)&MOn<0x0042B9B0, uint32_t, uint32_t>::fn);
    cm.mock(0x0042B800, (void*)&MOn<0x0042B800, uint32_t, uint32_t>::fn);
    cm.mock(0x00426D30, (void*)&M426D30);
    cm.mock(0x0042B9D0, (void*)&MOn<0x0042B9D0, uint32_t>::fn);
    cm.mock(0x0041C280, (void*)&MOn<0x0041C280>::fn);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.mock(0x00425530, (void*)&lab::MockU32<0x00425530>::fn);
    cm.mock(0x0042B7D0, (void*)&MOn<0x0042B7D0>::fn);
    cm.sites({0x0041CA04, 0x0041CA23, 0x0041CA38, 0x0041CA4F, 0x0041CA92, 0x0041CACE, 0x0041CAEF, 0x0041CB17, 0x0041CB25, 0x0041CBA2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtC, vtG, vtL, vtQ;
    vtA.set(16, (void*)&MV<16>::fn);
    vtA.set(17, (void*)&MV<17>::fn);
    vtB.set(34, (void*)&MV<34>::fn);
    vtC.set(35, (void*)&MV<35>::fn);
    vtG.set(51, (void*)&MV<51>::fn);
    vtL.set(21, (void*)&M21);
    vtQ.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t self[0x1000], pb[0x40], pc[0x40], oA[0x40], oA2[0x40], oB[0x40], oC[0x40], oG[0x40], lst[0x40], q[0x40];
    alignas(16) static uint8_t eng[0x6000];
    alignas(16) uint8_t item[3][0x50];
    for (int k = 0; k < 3; ++k) g_items[k] = item[k];
    g_alt = oA2;
    lab::SysIf sys;
    g_sys = sys.blk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pb, sizeof pb);
    sc.add(pc, sizeof pc);
    sc.add(oA, sizeof oA);
    sc.add(oA2, sizeof oA2);
    sc.add(oB, sizeof oB);
    sc.add(oC, sizeof oC);
    sc.add(lst, sizeof lst);
    sc.add(q, sizeof q);
    sc.add(eng, sizeof eng);
    for (int k = 0; k < 3; ++k) sc.add(item[k], sizeof item[k]);
    sys.declare(sc);
    sc.globalPtr(0x006A8C7C, oG, sizeof oG);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pb, sizeof pb);
        lab::fill(c.rng, pc, sizeof pc);
        lab::fill(c.rng, oA, sizeof oA);
        lab::fill(c.rng, oA2, sizeof oA2);
        lab::fill(c.rng, oB, sizeof oB);
        lab::fill(c.rng, oC, sizeof oC);
        lab::fill(c.rng, oG, sizeof oG);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, eng, sizeof eng);
        sys.fill(c.rng);
        lab::putp(oA, 0, vtA.slot);
        lab::putp(oA2, 0, vtA.slot);
        lab::putp(oB, 0, vtB.slot);
        lab::putp(oC, 0, vtC.slot);
        lab::putp(oG, 0, vtG.slot);
        lab::putp(lst, 0, vtL.slot);
        lab::putp(q, 0, vtQ.slot);
        lab::putp(self, 4, pb);
        lab::putp(self, 0xC4, pc);
        lab::putp(sys.blk, 0x98, eng);
        lab::putp(eng, 0xAD8, lst);
        { const uint32_t qp = (uint32_t)(uintptr_t)q; memcpy(eng + 0x5D1B, &qp, 4); }
        lab::putp(sys.blk, 0x18A0, c.rng.below(5) == 0 ? nullptr : (void*)oA);
        lab::putp(sys.blk, 0x189C, c.rng.below(5) == 0 ? nullptr : (void*)oB);
        lab::putp(sys.blk, 0x1704, oC);
        if (c.rng.below(6) == 0) lab::put32(sys.blk, 0x18A8, 0);
        else if (lab::get32(sys.blk, 0x18A8) == 0) lab::put32(sys.blk, 0x18A8, 1 + c.rng.below(100));
        sc.globalPtr(0x006A8C7C, c.rng.below(4) == 0 ? nullptr : (void*)oG, 0);
        // the item list: first item null or one of three; flags: bit14 / bit18 / (bits 10,11,13) each set or clear
        lab::putp(lst, 8, c.rng.below(6) == 0 ? nullptr : (void*)item[c.rng.below(3)]);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, item[k], sizeof item[k]);
            uint32_t f = c.rng.u32() & ~0x2C00u & ~0x4000u & ~0x40000u;
            if (c.rng.below(4) != 0) f |= 0x4000u;
            if (c.rng.below(4) != 0) f |= 0x40000u;
            if (c.rng.below(3) == 0) f |= (0x400u << c.rng.below(2) * 1) | (c.rng.below(2) ? 0x2000u : 0u);
            lab::put32(item[k], 0x3C, f);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_LoadGame2(self, nullptr); });
    }
}
