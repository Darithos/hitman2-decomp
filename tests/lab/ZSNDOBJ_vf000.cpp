// Differential test: ZSNDOBJ_vf000 (0x00454D10) against the original code (x87 float doubling: run it at FNLAB_PC=24, 53 and 64). Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h;
// the dword at +0x189C is only tested for zero). The direct calls 0x005BBCE0 (3 args), 0x005BA9B0 / 0x005BBD00 (a pointer to a 12-byte vector: the mock logs the BYTES behind it, never the
// stack address), 0x005BBCC0 (1 arg, EAX = the result: a mock result, full EAX) are mocked. The emitter pointer this+8 is re-read by the original before every call: the mocks sometimes
// switch it to another block, so a stale copy shows up in the call log. this+0x18 points at an object whose float at +0x50 is doubled (specials: NaN, denormal, huge).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_vf000.cpp"

namespace {
struct Chaos {
    uint8_t* self = nullptr;
    uint8_t* snd[3] = {};
    void apply() { if ((lab::ret32() & 3) == 0) lab::putp(self, 8, snd[lab::ret32() % 3]); }      // the emitter pointer may change under the function's feet
} g_ch;

uint32_t __fastcall M5BBCE0(void* s, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(0x5BBCE0, s, a, b, c); g_ch.apply(); return lab::ret32(); }          // RET 0xC
uint32_t __fastcall M5BBCC0(void* s, void*, uint32_t a) { lab::rec(0x5BBCC0, s, a); g_ch.apply(); return lab::ret32(); }                                       // RET 4: full EAX result
uint32_t __fastcall M5BA9B0(void* s, void*, const uint32_t* p) { lab::rec(0x5BA9B0, s, p[0], p[1], p[2]); g_ch.apply(); return lab::ret32(); }                  // RET 4: vector by value
uint32_t __fastcall M5BBD00(void* s, void*, const uint32_t* p) { lab::rec(0x5BBD00, s, p[0], p[1], p[2]); g_ch.apply(); return lab::ret32(); }                  // RET 4
} // namespace

LAB_TEST(0x00454D10, 204, ZSNDOBJ_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00454D10;
    lab::CallMocks cm;
    cm.mock(0x005BBCE0, (void*)&M5BBCE0);
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBCC0, (void*)&M5BBCC0);
    cm.mock(0x005BBD00, (void*)&M5BBD00);
    cm.sites({0x00454D25, 0x00454D4A, 0x00454D54, 0x00454D8C, 0x00454DAD, 0x00454DD2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t snd0[0x20], snd1[0x20], snd2[0x20];
    alignas(16) uint8_t fobj[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(snd0, sizeof snd0); sc.add(snd1, sizeof snd1); sc.add(snd2, sizeof snd2);
    sc.add(fobj, sizeof fobj);
    sys.declare(sc);
    g_ch.self = self; g_ch.snd[0] = snd0; g_ch.snd[1] = snd1; g_ch.snd[2] = snd2;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, snd0, sizeof snd0); lab::fill(c.rng, snd1, sizeof snd1); lab::fill(c.rng, snd2, sizeof snd2);
        lab::fill(c.rng, fobj, sizeof fobj);
        sys.fill(c.rng);
        lab::putp(self, 8, snd0);
        lab::putp(self, 0x18, fobj);
        if (c.rng.coin()) self[0x14] |= 1; else self[0x14] &= (uint8_t)~1u;                 // bit 0 selects the branch (the other bits stay random)
        if (c.rng.below(3) == 0) lab::put32(sys.blk, 0x189C, 0);                            // the "no pointer" case: f = 200.0f
        lab::put32(fobj, 0x50, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSNDOBJ_vf000(self, nullptr); });
    }
}
