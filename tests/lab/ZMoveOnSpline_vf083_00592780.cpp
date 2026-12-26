// Differential test: ZMoveOnSpline_vf083_00592780 (0x00592780, body incl. the jmp target 0x005927A0) against the original. Lab v2 + g_pSysInterface fixture (sysif.h).
// Direct calls mocked: 0x43E670, 0x424310 (x2, RET 4), 0x4206E0 (x2, RET 16), 0x424330 (RET 4, returns null or the geom block), 0x5BCC30 (RET 4).
// Virtual: this (62: 2 args, 72: 3 args), the object at engine+0xAD8 (144: 2 args), the list object at geom+0x18 (18, 20: 1 arg each).
// The frame pointers (&F+8, &F+0x10, &F+0x1C, &F+0x28) differ between the two runs: the mocks log them relative to the frame base learnt from 0x5BCC30's argument
// (&F+0x10) and fill the whole frame room behind the pointer (R2) with memset + random dwords; vf72 also logs the 16 bytes it receives. vf20 is a NAKED mock that returns its entry
// EAX (= &F+0x1C in the original) half of the time: the returned EAX is compared relative to the frame base when it points into the frame. The 0x5BCC30 mock puts special float
// values at F+0x14 (the fadd input). vf72 sometimes switches geom+0x18 to a second list object (the original re-reads it before every vf20 call).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf083_00592780.cpp"

namespace {
uint8_t* g_base = nullptr;
uint8_t* g_geom = nullptr;
uint8_t* g_listB = nullptr;
uint32_t g_N = 0, g_m = 0;
constexpr uint32_t FRAME = 0x38;
inline uint32_t relp(uint32_t p) { return g_base ? p - (uint32_t)(uintptr_t)g_base : 0xEEEEEEEEu; }
void fillFrom(uint32_t p) {
    uint8_t* e = g_base + FRAME;
    uint8_t* q = (uint8_t*)(uintptr_t)p;
    if (!g_base || q < g_base || q >= e) return;
    const size_t n = (size_t)(e - q);
    memset(q, (int)(lab::ret32() & 0xFF), n);
    for (size_t i = 0; i < 3 && 4 * (i + 1) <= n; ++i) lab::put32(q, 4 * i, lab::ret32());
}
uint32_t norm(uint32_t v) {
    const uint32_t b = (uint32_t)(uintptr_t)g_base;
    return (g_base && v >= b && v < b + FRAME) ? 0xF0000000u + (v - b) : v;
}
// (the frame dwords handed to vf72 may hold the stack address that vf20 passed back in EAX: logged relative to the frame too)
uint32_t __fastcall M5BCC30(void* self, void*, uint32_t p) {
    g_base = (uint8_t*)(uintptr_t)p - 0x10;
    lab::rec(0x005BCC30u, self, relp(p));
    fillFrom(p);
    lab::put32((void*)(uintptr_t)p, 4, lab::specialF32q(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall M72(void* self, void*, uint32_t id, uint32_t a, uint32_t p) {
    const uint8_t* q = (const uint8_t*)(uintptr_t)p;
    lab::rec(72, self, id, a, relp(p), norm(lab::get32(q, 0)), norm(lab::get32(q, 4)), norm(lab::get32(q, 8)), norm(lab::get32(q, 12)));
    fillFrom(p);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_geom, 0x18, g_listB);
    return r;
}
uint32_t __fastcall M18(void* self, void*, uint32_t p) {
    lab::rec(18, self, relp(p));
    g_m = 0;
    fillFrom(p);
    return lab::ret32();
}
uint32_t __cdecl H20(uint32_t ecx, uint32_t eaxIn, uint32_t p) {
    lab::rec(20, (void*)(uintptr_t)ecx, relp(p), norm(eaxIn));
    fillFrom(p);
    const uint32_t k = g_m++;
    lab::put32((void*)(uintptr_t)p, 0, k < g_N ? (lab::ret32() | 1u) : 0u);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M20() { __asm { push dword ptr [esp + 4]
                                         push eax
                                         push ecx
                                         call H20
                                         add  esp, 12
                                         ret  4 } }
}

LAB_TEST(0x00592780, 419, ZMoveOnSpline_vf083_00592780) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00592780;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.sites({0x00592783, 0x005927D7, 0x005927FF, 0x00592825, 0x00592841, 0x00592850, 0x00592887});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t adObj[0x40];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    lab::MockVT vtThis, vtAd, vtL;
    vtThis.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    vtThis.set(72, (void*)&M72);
    vtAd.set(144, (void*)&lab::MockU32<144, uint32_t, uint32_t>::fn);
    vtL.set(18, (void*)&M18);
    vtL.set(20, (void*)&M20);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(adObj, sizeof adObj);
    sc.add(geom, sizeof geom);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sys.declare(sc);
    g_geom = geom; g_listB = listB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, adObj, sizeof adObj);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        sys.fill(c.rng);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(adObj, 0, vtAd.slot);
        lab::putp(listA, 0, vtL.slot);
        lab::putp(listB, 0, vtL.slot);
        lab::putp(sys.engine, 0xAD8, adObj);
        lab::putp(geom, 0x18, c.rng.below(5) == 0 ? nullptr : (void*)listA);
        lab::g_retPtrs.assign({nullptr, geom, geom, geom});
        g_N = c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; g_m = 0; const uint32_t v = original(self); return norm(v); },
                  [&] { g_base = nullptr; g_m = 0; const uint32_t v = h2::impl::ZMoveOnSpline_vf083_00592780(self, nullptr); return norm(v); });
    }
}
