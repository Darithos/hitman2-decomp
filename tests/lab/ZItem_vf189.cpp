// Differential test: ZItem_vf189 (0x00473A90) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h): +0x38 is the time stamp the original keeps on its stack,
// +0x98 the helper object passed (ECX) to 0x00424330.
// Direct calls mocked (callmock.h): 0x00424330 (helper, ref; RET 4) -> 0 or the object `r330` (vtable slot 179); 0x0040D7D0 (ECX = [entry], plain RET) -> the block `tgt`
//   (the original reads the unaligned dword at +0x6E); 0x005A145C (__ftol: a NAKED stub that pops ST0, logs it as a double and returns a scripted value near the time stamp).
// Virtual calls (MockVT): list object at this+0x78: slot 18 (0x48), 21 (0x54), 17 (0x44), each taking `&iterator`; they write the WHOLE 12-byte iterator (the original's frame room, a stack
//   address that is not logged); slot 21 walks a scripted array of entry blocks and then returns 0. Object at this+0x74: slot 33 (0x84, (entry) -> float in ST0; sometimes it also changes
//   [sys+0x38]: the original compares against the value it read at the start). r330: slot 179 (0x2CC, (this, b)).
// Time stamps and __ftol results are boundary values (signed compare: 0, 1, -1, INT_MAX, INT_MIN ...). EAX is compared in full (r330 / 0 / the __ftol result).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf189.cpp"

namespace {
uint8_t* g_el[4];
int g_n = 0, g_idx = 0;
uint8_t* g_tgt = nullptr;
uint8_t* g_r330 = nullptr;
uint8_t* g_blk = nullptr;

const uint32_t kB[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 5u, 0xFFFFFFFBu, 2u, 0xFFFFFFFEu};
uint32_t bound(uint32_t r) { return kB[r % (sizeof kB / sizeof kB[0])]; }

void fillIt(uint8_t* p) { for (int i = 0; i < 12; i += 4) { const uint32_t w = lab::ret32(); memcpy(p + i, &w, 4); } }
uint32_t __fastcall M18(void* self, void*, uint8_t* p) { lab::rec(18, self); fillIt(p); return lab::ret32(); }
uint32_t __fastcall M17(void* self, void*, uint8_t* p) { lab::rec(17, self); fillIt(p); return lab::ret32(); }
uint32_t __fastcall M21(void* self, void*, uint8_t* p) {
    lab::rec(21, self);
    fillIt(p);
    const uint32_t junk = lab::ret32();
    (void)junk;
    return g_idx < g_n ? (uint32_t)(uintptr_t)g_el[g_idx++] : 0u;
}
float __fastcall M33(void* self, void*, uint32_t entry) {
    lab::rec(33, self, entry);
    if (lab::ret32() & 1) lab::put32(g_blk, 0x38, bound(lab::ret32()));
    return lab::retF() * 4.0f;
}
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_r330;
}
uint32_t __fastcall M40D7D0(void* self, void*) { lab::rec(0x0040D7D0, self); return (uint32_t)(uintptr_t)g_tgt; }
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return bound(lab::ret32());
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
void reset() { g_idx = 0; }
} // namespace

LAB_TEST(0x00473A90, 176, ZItem_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00473A90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00473AAF, 0x00473AE2, 0x00473AFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t o78[0x20], o74[0x20], r330[0x20], tgt[0x80], el0[0x20], el1[0x20], el2[0x20], el3[0x20];
    lab::MockVT v78, v74, v330;
    v78.set(18, (void*)&M18);
    v78.set(21, (void*)&M21);
    v78.set(17, (void*)&M17);
    v74.set(33, (void*)&M33);
    v330.set(179, (void*)&lab::MockU32<179, void*, uint32_t>::fn);
    g_el[0] = el0; g_el[1] = el1; g_el[2] = el2; g_el[3] = el3;
    g_tgt = tgt; g_r330 = r330;
    lab::SysIf sys;
    g_blk = sys.blk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o78, sizeof o78);
        lab::fill(c.rng, o74, sizeof o74);
        lab::fill(c.rng, r330, sizeof r330);
        lab::fill(c.rng, tgt, sizeof tgt);
        lab::fill(c.rng, el0, sizeof el0); lab::fill(c.rng, el1, sizeof el1); lab::fill(c.rng, el2, sizeof el2); lab::fill(c.rng, el3, sizeof el3);
        sys.fill(c.rng);
        lab::putp(o78, 0, v78.slot);
        lab::putp(o74, 0, v74.slot);
        lab::putp(r330, 0, v330.slot);
        lab::putp(self, 0x78, o78);
        if (c.rng.below(8) == 0) lab::put32(self, 0x78, 0);                              // no list: EAX = the result of 0x00424330
        lab::putp(self, 0x74, o74);
        lab::put32(sys.blk, 0x38, bound(c.rng.u32()));
        g_n = (int)c.rng.below(5);
        if (g_n > 4) g_n = 4;
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self); }, [&] { reset(); return h2::impl::ZItem_vf189(self, nullptr); });
    }
}
