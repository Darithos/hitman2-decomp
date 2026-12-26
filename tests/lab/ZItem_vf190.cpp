// Differential test: ZItem_vf190 (0x00473B40) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h) with TWO blocks A and B: the mocks re-point the GLOBAL between them
// (and change [sys+0x38]), so the original's ONE read of +0x38 at the entry (kept in EBP) and its re-read of the global + [sys+0x98] for every list entry are all observable.
// Direct calls mocked (callmock.h): 0x00424330 (helper, ref; RET 4) -> 0 or the object `gobj` (slot 127); 0x005A145C (__ftol: a NAKED stub that pops ST0, logs it as a double and returns a
//   scripted boundary value).
// Virtual calls (MockVT): list object at this+0x74: slot 18 (0x48), 21 (0x54), 17 (0x44), each taking `&iterator` (they write the WHOLE 12-byte iterator, a stack address that is not logged);
//   slot 21 walks a scripted array of entry blocks, then returns 0; slot 33 (0x84): (entry) -> float in ST0. Objects at this+0x70 / this+0x6C: slot 16 (0x40, (first dword of the entry)).
//   gobj: slot 127 (0x1FC, (1)).
// EAX is compared in full: the global's pointer (no list), 0 (exhausted), the __ftol result (stop).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf190.cpp"

namespace {
uint8_t* g_el[4];
int g_n = 0, g_idx = 0;
uint8_t* g_gobj = nullptr;
lab::SysIf* g_A = nullptr;
lab::SysIf* g_B = nullptr;

const uint32_t kB[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 5u, 0xFFFFFFFBu, 2u, 0xFFFFFFFEu};
uint32_t bound(uint32_t r) { return kB[r % (sizeof kB / sizeof kB[0])]; }

void churn() {                                  // may re-point the global at the other block and change both time stamps
    const uint32_t r = lab::ret32();
    if (r & 1) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 2) ? g_B->blk : g_A->blk));
    if (r & 4) lab::put32(g_A->blk, 0x38, bound(lab::ret32()));
    if (r & 8) lab::put32(g_B->blk, 0x38, bound(lab::ret32()));
}
void fillIt(uint8_t* p) { for (int i = 0; i < 12; i += 4) { const uint32_t w = lab::ret32(); memcpy(p + i, &w, 4); } }
uint32_t __fastcall M18(void* self, void*, uint8_t* p) { lab::rec(18, self); fillIt(p); return lab::ret32(); }
uint32_t __fastcall M17(void* self, void*, uint8_t* p) { lab::rec(17, self); fillIt(p); return lab::ret32(); }
uint32_t __fastcall M21(void* self, void*, uint8_t* p) {
    lab::rec(21, self);
    fillIt(p);
    churn();
    return g_idx < g_n ? (uint32_t)(uintptr_t)g_el[g_idx++] : 0u;
}
float __fastcall M33(void* self, void*, uint32_t entry) {
    lab::rec(33, self, entry);
    churn();
    return lab::retF() * 4.0f;
}
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    churn();
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_gobj;
}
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

LAB_TEST(0x00473B40, 205, ZItem_vf190) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00473B40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00473B8F, 0x00473BB6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t o74[0x20], o70[0x20], o6c[0x20], gobj[0x20], el0[0x20], el1[0x20], el2[0x20], el3[0x20];
    lab::MockVT v74, v70, v6c, vg;
    v74.set(18, (void*)&M18);
    v74.set(21, (void*)&M21);
    v74.set(17, (void*)&M17);
    v74.set(33, (void*)&M33);
    v70.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    v6c.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    vg.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    g_el[0] = el0; g_el[1] = el1; g_el[2] = el2; g_el[3] = el3;
    g_gobj = gobj;
    lab::SysIf sysA, sysB;
    g_A = &sysA; g_B = &sysB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sysA.declare(sc);
    sc.add(sysB.blk, sizeof sysB.blk);                                                   // B's +0x38 is changed by the mocks too: restored between the two runs
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o74, sizeof o74); lab::fill(c.rng, o70, sizeof o70); lab::fill(c.rng, o6c, sizeof o6c); lab::fill(c.rng, gobj, sizeof gobj);
        lab::fill(c.rng, el0, sizeof el0); lab::fill(c.rng, el1, sizeof el1); lab::fill(c.rng, el2, sizeof el2); lab::fill(c.rng, el3, sizeof el3);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp(o74, 0, v74.slot);
        lab::putp(o70, 0, v70.slot);
        lab::putp(o6c, 0, v6c.slot);
        lab::putp(gobj, 0, vg.slot);
        lab::putp(self, 0x74, o74);
        lab::putp(self, 0x70, o70);
        lab::putp(self, 0x6C, o6c);
        if (c.rng.below(8) == 0) lab::put32(self, 0x74, 0);                              // no list: EAX = the pointer in the global
        lab::put32(sysA.blk, 0x38, bound(c.rng.u32()));
        lab::put32(sysB.blk, 0x38, bound(c.rng.u32()));
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysA.blk);
        g_n = (int)c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self); }, [&] { reset(); return h2::impl::ZItem_vf190(self, nullptr); });
    }
}
