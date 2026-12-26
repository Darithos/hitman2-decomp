// Differential test: ZWINDOWS_vf006 (0x004BCDB0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = ECX of the two GeomRefToPtr calls).
//   Mocked direct calls: 0x0043F130 (parent loader: AL = 0 about 1/4 of the time with random upper EAX bits -> path 1 returns its FULL EAX; resets the stream script), 0x0042BDE0 (read int) and
//   0x0042BE20 (read bool) as a SCRIPT: the first four int reads return random values, then each `count` read returns plan.n[k] (INT_MIN, negatives, 0, 1..4) and the loop reads that follow
//   (n, n and 2n of them) random values: a wrong order / count of reads or a wrong pointer shows up in the log and in the later arguments; the pointers into `this` are logged as offsets,
//   pointers to the original's stack locals as a marker (never as addresses), 0x00424330 (GeomRefToPtr, RET 4), 0x004BCF80 (post-load, full random EAX; mine must return its upper 24 bits | 1).
//   Mocked virtual calls: the three embedded objects this+0x1A0 / +0xC4 / +0x98 (slots 1, 3, 32) and the stream (slot 6), each with TWO vtables with different log tags. Chaos in every mock
//   (bits of ret32 & ret32): the four vtable pointers are switched between the two vtables (the original re-reads them before every call, the stream's before each slot-6 call), and
//   g_pSysInterface is switched to a second block (re-read for the second GeomRefToPtr). Full 32-bit EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf006.cpp"

namespace {
enum { kSelf = 0x640 };
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* stream = nullptr;
    lab::MockVT* vt[4][2] = {};
    uint8_t* sysA = nullptr; uint8_t* sysB = nullptr;
    void apply() {
        const uint32_t r = lab::ret32() & lab::ret32();
        if (r & 0x01) lab::putp(self, 0x1A0, vt[0][(r >> 8) & 1]->slot);
        if (r & 0x02) lab::putp(self, 0xC4, vt[1][(r >> 9) & 1]->slot);
        if (r & 0x04) lab::putp(self, 0x98, vt[2][(r >> 10) & 1]->slot);
        if (r & 0x08) lab::putp(stream, 0, vt[3][(r >> 11) & 1]->slot);
        if (r & 0x10) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 0x1000) ? sysB : sysA));
    }
} g_ch;

struct Plan { int32_t n[3]; } g_plan;
struct St { int k, stage, rem; } g_st;

uint32_t ptrTag(const void* p) { return ((const uint8_t*)p >= g_ch.self && (const uint8_t*)p < g_ch.self + kSelf) ? (uint32_t)((const uint8_t*)p - g_ch.self) : 0xFFFFFFFFu; }

uint32_t __fastcall M43F130(void* s, void*, void* stream) {
    g_st = St{0, 0, 0};
    lab::rec(0x0043F130u, s, (uint32_t)(uintptr_t)stream);
    g_ch.apply();
    const uint32_t r = lab::ret32();
    uint32_t al = (r & 3) == 0 ? 0u : ((r >> 8) & 0xFFu);
    if (al == 0 && (r & 3) != 0) al = 1;
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall MBde0(void* s, void*, uint32_t* ptr) {
    uint32_t v;
    if (g_st.k < 4) v = lab::ret32();
    else if (g_st.rem > 0) { v = lab::ret32(); --g_st.rem; }
    else {
        v = g_st.stage < 3 ? (uint32_t)g_plan.n[g_st.stage] : 0u;
        const int32_t n = (int32_t)v;
        ++g_st.stage;
        g_st.rem = n > 0 ? (g_st.stage == 3 ? 2 * n : n) : 0;
    }
    lab::rec(0x0042BDE0u, s, (uint32_t)g_st.k, ptrTag(ptr), v);
    ++g_st.k;
    *ptr = v;
    g_ch.apply();
    return lab::ret32();
}
uint32_t __fastcall MBe20(void* s, void*, uint8_t* ptr) {
    const uint8_t v = (uint8_t)lab::ret32();
    lab::rec(0x0042BE20u, s, ptrTag(ptr), v);
    *ptr = v;
    g_ch.apply();
    return lab::ret32();
}
uint32_t __fastcall M424330(void* s, void*, uint32_t a) {
    lab::rec(0x00424330u, s, a);
    g_ch.apply();
    return lab::ret32();
}
template <uint32_t TAG> uint32_t __fastcall M1(void* s, void*, uint32_t a) { lab::rec(TAG + 1, s, a); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M3(void* s, void*) { lab::rec(TAG + 3, s); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M32(void* s, void*, uint32_t a, uint32_t b, uint32_t d) { lab::rec(TAG + 32, s, a, b, d); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M6(void* s, void*, uint32_t a, uint32_t b) { lab::rec(TAG + 6, s, a, b); g_ch.apply(); return lab::ret32(); }

template <uint32_t TAG> void setObj(lab::MockVT& v) { v.set(1, (void*)&M1<TAG>); v.set(3, (void*)&M3<TAG>); v.set(32, (void*)&M32<TAG>); v.set(6, (void*)&M6<TAG>); }
} // namespace

LAB_TEST(0x004BCDB0, 458, ZWINDOWS_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BCDB0;
    static lab::MockVT v1A, v1B, v2A, v2B, v3A, v3B, v4A, v4B;
    setObj<0x1100>(v1A); setObj<0x2100>(v1B);
    setObj<0x1200>(v2A); setObj<0x2200>(v2B);
    setObj<0x1300>(v3A); setObj<0x2300>(v3B);
    setObj<0x1400>(v4A); setObj<0x2400>(v4B);
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&M43F130);
    cm.mock(0x0042BDE0, (void*)&MBde0);
    cm.mock(0x0042BE20, (void*)&MBe20);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004BCF80, (void*)&lab::MockU32<0x004BCF80>::fn);
    cm.sites({0x004BCDBC, 0x004BCDD6, 0x004BCDE1, 0x004BCDED, 0x004BCDFB, 0x004BCE09, 0x004BCE17, 0x004BCE25, 0x004BCE3B, 0x004BCE54, 0x004BCE97, 0x004BCEAB,
              0x004BCED0, 0x004BCEE7, 0x004BCF14, 0x004BCF28, 0x004BCF34, 0x004BCF69});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[kSelf];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t sysB[0x2000], engineB[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(sysB, sizeof sysB); sc.add(engineB, sizeof engineB);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.stream = stream; g_ch.sysA = sys.blk; g_ch.sysB = sysB;
    g_ch.vt[0][0] = &v1A; g_ch.vt[0][1] = &v1B; g_ch.vt[1][0] = &v2A; g_ch.vt[1][1] = &v2B;
    g_ch.vt[2][0] = &v3A; g_ch.vt[2][1] = &v3B; g_ch.vt[3][0] = &v4A; g_ch.vt[3][1] = &v4B;
    static const int32_t kCounts[] = {INT32_MIN, -5, -1, 0, 0, 1, 1, 2, 3, 4};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sysB, sizeof sysB); lab::fill(c.rng, engineB, sizeof engineB);
        lab::putp(sysB, 0x98, engineB);
        sys.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);          // a mock may have switched the global in the previous case
        lab::putp(self, 0x1A0, v1A.slot);
        lab::putp(self, 0xC4, v2A.slot);
        lab::putp(self, 0x98, v3A.slot);
        lab::putp(stream, 0, v4A.slot);
        for (int k = 0; k < 3; ++k) g_plan.n[k] = kCounts[c.rng.below(sizeof kCounts / sizeof kCounts[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINDOWS_vf006(self, nullptr, stream); });
    }
}
