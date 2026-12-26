// Differential test: ZGROUP_vf108 (0x0043FCE0) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h); every callee is mocked:
//   this slot 107 (5 stack args; returns the child object or 0; also resets the per-run scripts), child slots 21 (iterator, takes &X) and 30 (2 args), child-of-object slots 82 / 83 (no args),
//   0x00424310 / 0x00424300 / 0x00424320 (engine lookups, 1 arg: 0x00424320 returns one of three test objects or 0 and sometimes OVERWRITES the local X behind the function's back: the function
//   re-reads X before every use), 0x005AE590 (list ctor on the frame object L), 0x005ADEC0, 0x005AE270 / 0x005AE2D0 (iteration: they write the local Y through the pointer they get; Y is non-zero for
//   a scripted number of rounds), 0x005BDB80 (4 args), 0x005BBFA0 (2 args), 0x005AE5C0 (list dtor).
// R2: the function's frame (`sub esp,0xBC`: X at +0, Y at +4, the list object at +0x10) is a 0xBC-byte area. The mocks learn its base from the first call on the list object (ECX - 0x10) and
//   (a) log every pointer into the area as an OFFSET from that base (never the stack address; both runs must agree that X is at +0, Y at +4, L at +0x10),
//   (b) scribble the WHOLE room behind the pointer they receive (up to base + 0xBC) with random dwords, then write the scripted value into the dword they own.
// The child's [+8] (first iterator value) is zero a quarter of the time; the number of rounds of both loops is 0..4. The MSVC exception frame is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf108.cpp"

namespace {
uint8_t* g_base = nullptr;                    // frame base (set by the list ctor mock of each run)
int g_cntA = 0, g_cntB = 0;
void* g_objs[3] = {};
lab::SysIf* g_sys2 = nullptr;
uint8_t* g_blk1 = nullptr;
void maybeSwitch(uint32_t r) {                  // the engine object / the global system interface may change under the function (it re-reads both before every use)
    if ((r & 63) == 0) lab::putp(g_blk1, 0x98, g_sys2->engine);
    if ((r & 63) == 1) *(uint32_t*)(uintptr_t)0x006A8C64 = (uint32_t)(uintptr_t)g_sys2->blk;
}

uint32_t off(const void* p) {                 // pointer into the frame -> offset, else the pointer itself
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (g_base && b >= g_base && b < g_base + 0xBC) return 0xF0000000u | (uint32_t)(b - g_base);
    return (uint32_t)(uintptr_t)p;
}
void scribble(void* p) {                      // the whole room behind p up to the end of the frame
    uint8_t* b = static_cast<uint8_t*>(p);
    if (!g_base) return;
    for (uint8_t* q = b; q + 4 <= g_base + 0xBC; q += 4) lab::put32(q, 0, lab::ret32());
}

uint32_t __fastcall M107(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a5, uint32_t a6, uint32_t a7) {
    lab::rec(107u, self, a1, a2, a5, a6, a7);
    g_base = nullptr;
    const uint32_t r = lab::ret32();
    g_cntA = (int)(lab::ret32() % 5);
    g_cntB = (int)(lab::ret32() % 5);
    return (r & 7) == 0 ? 0u : lab::u32Of(lab::g_retPtrs[0]);
}
uint32_t __fastcall M21(void* self, void*, void* px) {
    lab::rec(21u, self, off(px));
    scribble(px);
    lab::put32(px, 0, g_cntA > 0 ? (lab::ret32() | 1u) : 0u);
    if (g_cntA > 0) --g_cntA;
    return lab::ret32();
}
uint32_t __fastcall M5AE590(void* self, void*) {
    g_base = static_cast<uint8_t*>(self) - 0x10;        // the first frame pointer of the run: ECX = the list object at frame+0x10
    lab::rec(0x005AE590u, nullptr, off(self));
    scribble(self);
    return lab::ret32();
}
uint32_t __fastcall M5ADEC0(void* self, void*, uint32_t ref) {
    lab::rec(0x005ADEC0u, nullptr, off(self), ref);
    const uint32_t r = lab::ret32();
    maybeSwitch(lab::ret32());
    return r;
}
uint32_t __fastcall M5AE270(void* self, void*, void* py) {
    lab::rec(0x005AE270u, nullptr, off(self), off(py));
    scribble(py);
    lab::put32(py, 0, g_cntB > 0 ? (lab::ret32() | 1u) : 0u);
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* self, void*, void* py) {
    lab::rec(0x005AE2D0u, nullptr, off(self), off(py));
    scribble(py);
    lab::put32(py, 0, g_cntB > 0 ? (lab::ret32() | 1u) : 0u);
    if (g_cntB > 0) --g_cntB;
    return lab::ret32();
}
uint32_t __fastcall M5AE5C0(void* self, void*) {
    lab::rec(0x005AE5C0u, nullptr, off(self));
    return lab::ret32();
}
uint32_t __fastcall M424320(void* self, void*, uint32_t ref) {
    lab::rec(0x00424320u, self, ref);
    const uint32_t r = lab::ret32();
    maybeSwitch(lab::ret32());
    if ((r & 15) == 0 && g_base) lab::putp(g_base, 0, g_objs[(r >> 4) % 3]);        // the local X is changed behind the function's back
    const uint32_t k = (r >> 8) % 8;
    return k < 2 ? 0u : lab::u32Of(g_objs[k % 3]);
}
} // namespace

LAB_TEST(0x0043FCE0, 577, ZGROUP_vf108) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 28
    const Fn original = (Fn)0x0043FCE0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005ADEC0, (void*)&M5ADEC0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.mock(0x005BDB80, (void*)&lab::MockU32<0x005BDB80, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043FD41, 0x0043FD6B, 0x0043FD92, 0x0043FD9C, 0x0043FDBE, 0x0043FDCC, 0x0043FDEC, 0x0043FE27, 0x0043FE40, 0x0043FE52, 0x0043FE67, 0x0043FE79, 0x0043FE8D, 0x0043FEB1,
              0x0043FEBF, 0x0043FEDF, 0x0043FEF9, 0x0043FF02});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT thisVt, childVt, cVt;
    thisVt.set(107, (void*)&M107);
    childVt.set(21, (void*)&M21);
    childVt.set(30, (void*)&lab::MockU32<30, uint32_t, uint32_t>::fn);
    cVt.set(82, (void*)&lab::MockU32<82>::fn);
    cVt.set(83, (void*)&lab::MockU32<83>::fn);
    alignas(16) static uint8_t selfBlk[0x40], childBlk[0x40], objs[3][0x80], cobjs[3][0x20];
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    g_blk1 = sys.blk;
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(childBlk, sizeof childBlk);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (auto& o : cobjs) sc.add(o, sizeof o);
    sys2.declare(sc);
    sys.declare(sc);                                                                      // declared last: the global starts at sys.blk
    lab::g_retPtrs.assign(1, childBlk);
    for (int k = 0; k < 3; ++k) g_objs[k] = objs[k];
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, childBlk, sizeof childBlk);
        for (auto& o : objs) lab::fill(c.rng, o, sizeof o);
        for (auto& o : cobjs) lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);
        lab::putp(selfBlk, 0, thisVt.slot);
        lab::putp(childBlk, 0, childVt.slot);
        if (c.rng.below(4) == 0) lab::put32(childBlk, 8, 0u);                             // no first element: loop A skipped
        for (int k = 0; k < 3; ++k) {
            lab::putp(cobjs[k], 0, cVt.slot);
            lab::putp(objs[k], 0x54, c.rng.below(3) == 0 ? nullptr : (void*)cobjs[c.rng.below(3)]);
            const uint32_t flags = lab::get32(objs[k], 0x3C);
            lab::put32(objs[k], 0x3C, c.rng.coin() ? (flags | 0x800000u) : (flags & ~0x800000u));
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        const uint32_t a3 = c.rng.coin() ? 0u : c.rng.u32() | 1u, a4 = c.rng.coin() ? 0u : c.rng.u32() | 1u;       // the two that gate the slot-30 call
        lab::Both(c, sc, c.rng.u32(), [&] { return original(selfBlk, a1, a2, a3, a4, a5, a6, a7); },
                  [&] { return h2::impl::ZGROUP_vf108(selfBlk, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
}
