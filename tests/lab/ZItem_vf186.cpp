// Differential test: ZItem_vf186 (0x004744D0) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h) with TWO blocks A and B: the mocks re-point the GLOBAL between them,
// so the original's read of the global (and of +0x98) once per list entry is observable (the helper object passed as ECX to 0x00424330 is logged).
// Direct calls mocked (callmock.h): 0x00424330 (helper, ref; RET 4) -> 0 or the object block `gb` (its +4 is a string pointer, or 0 to select the .rdata default 0x00684A94);
//   0x00619070 (__cdecl, (s, name)): logs both arguments, returns 0 about a third of the time (the match), else a non-zero value.
// Virtual calls (MockVT): list object at this+0x70: slot 18 (0x48), 21 (0x54), 17 (0x44), each taking `&iterator` (they write the WHOLE 12-byte iterator, a stack address that is not logged);
//   slot 21 walks a scripted array of entry blocks, then returns 0. Objects at this+0x6C / this+0x74: slot 16 (0x40, (first dword of the entry)).
// EAX is compared in full: 0 (empty / not found) or the 0x00424330 result.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf186.cpp"

namespace {
uint8_t* g_el[4];
int g_n = 0, g_idx = 0;
uint8_t* g_gb = nullptr;
lab::SysIf* g_A = nullptr;
lab::SysIf* g_B = nullptr;

void churn() {
    const uint32_t r = lab::ret32();
    if (r & 1) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 2) ? g_B->blk : g_A->blk));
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
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    churn();
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_gb;
}
uint32_t __cdecl M619070(uint32_t s, uint32_t name) {
    lab::rec(0x00619070, nullptr, s, name);
    const uint32_t r = lab::ret32();
    return (r % 3) == 0 ? 0u : (r | 1u);
}
void reset() { g_idx = 0; }
} // namespace

LAB_TEST(0x004744D0, 194, ZItem_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004744D0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x00474510, 0x00474538});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t o70[0x20], o6c[0x20], o74[0x20], gb[0x20], el0[0x20], el1[0x20], el2[0x20], el3[0x20];
    lab::MockVT v70, v6c, v74;
    v70.set(18, (void*)&M18);
    v70.set(21, (void*)&M21);
    v70.set(17, (void*)&M17);
    v6c.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    v74.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    g_el[0] = el0; g_el[1] = el1; g_el[2] = el2; g_el[3] = el3;
    g_gb = gb;
    lab::SysIf sysA, sysB;
    g_A = &sysA; g_B = &sysB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sysA.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o70, sizeof o70); lab::fill(c.rng, o6c, sizeof o6c); lab::fill(c.rng, o74, sizeof o74); lab::fill(c.rng, gb, sizeof gb);
        lab::fill(c.rng, el0, sizeof el0); lab::fill(c.rng, el1, sizeof el1); lab::fill(c.rng, el2, sizeof el2); lab::fill(c.rng, el3, sizeof el3);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp(o70, 0, v70.slot);
        lab::putp(o6c, 0, v6c.slot);
        lab::putp(o74, 0, v74.slot);
        lab::putp(self, 0x70, o70);
        lab::putp(self, 0x6C, o6c);
        lab::putp(self, 0x74, o74);
        if (c.rng.below(8) == 0) lab::put32(self, 0x70, 0);                              // no list: EAX = 0
        if (c.rng.below(3) == 0) lab::put32(gb, 4, 0);                                   // no name: the default string
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysA.blk);
        g_n = (int)c.rng.below(5);
        const uint32_t nm = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self, nm); }, [&] { reset(); return h2::impl::ZItem_vf186(self, nullptr, nm); });
    }
}
