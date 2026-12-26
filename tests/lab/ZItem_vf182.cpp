// Differential test: ZItem_vf182 (0x00476CF0) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h) with TWO blocks A and B: the mocks re-point the GLOBAL between them
// before the original reads it (the helper object passed as ECX to 0x00424310 is logged).
// Direct calls mocked (callmock.h): 0x005BF190 (ECX = [v+8], plain RET) -> the block `eb`; 0x004739E0 (this; P2, P1; RET 8): writes the WHOLE 0x30-byte frame with scripted bytes (the original's
//   `sub esp,0x30`), logs P2-P1; 0x00424310 (helper, r180; RET 4); 0x00441320 (ECX = edi; P2, P1, a1, 0, r424, 0; RET 0x18): logs P2-P1, the arguments and the 0x30 bytes at P1; random full EAX.
// Virtual calls (MockVT): this: slot 180 (0x2D0, plain RET, no argument; called up to three times: 0 or `ob` first, `ob` again when the first was non-zero, then anything), slot 38 (0x98; P2, P1;
//   writes the whole frame); ob: slot 9 (0x24, plain RET) -> the block `vb` (+8 = any value); eb: slot 38.
// EAX is compared in full (0 for a1 == 0, else the 0x00441320 result). Post-state: the global itself.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf182.cpp"

namespace {
uint8_t* g_ob = nullptr;
uint8_t* g_vb = nullptr;
uint8_t* g_eb = nullptr;
lab::SysIf* g_A = nullptr;
lab::SysIf* g_B = nullptr;
int g_n180 = 0;
uint32_t g_r0 = 0;

void churn() {
    const uint32_t r = lab::ret32();
    if (r & 1) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 2) ? g_B->blk : g_A->blk));
}
void fillFrame(uint8_t* p1) { for (int i = 0; i < 0x30; i += 4) { const uint32_t w = lab::ret32(); memcpy(p1 + i, &w, 4); } }
uint32_t __fastcall M180(void* self, void*) {
    lab::rec(180, self);
    uint32_t r;
    const int n = g_n180++;
    if (n == 0) { r = (lab::ret32() % 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_ob; g_r0 = r; }
    else if (n == 1 && g_r0 != 0) r = (uint32_t)(uintptr_t)g_ob;
    else { const uint32_t x = lab::ret32(); r = (x & 1) ? x : 0u; churn(); }
    return r;
}
uint32_t __fastcall M9(void* self, void*) { lab::rec(9, self); return (uint32_t)(uintptr_t)g_vb; }
uint32_t __fastcall M5BF190(void* self, void*) { lab::rec(0x005BF190, self); return (uint32_t)(uintptr_t)g_eb; }
uint32_t __fastcall M4739E0(void* self, void*, uint8_t* p2, uint8_t* p1) {
    lab::rec(0x004739E0, self, (uint32_t)(p2 - p1));
    fillFrame(p1);
    return lab::ret32();
}
uint32_t __fastcall M38(void* self, void*, uint8_t* p2, uint8_t* p1) {
    lab::rec(38, self, (uint32_t)(p2 - p1));
    fillFrame(p1);
    churn();
    return lab::ret32();
}
uint32_t __fastcall M441320(void* self, void*, uint8_t* p2, uint8_t* p1, uint32_t a1, uint32_t z1, uint32_t r424, uint32_t z2) {
    lab::rec(0x00441320, self, (uint32_t)(p2 - p1), a1, z1, r424, z2);
    for (int i = 0; i < 0x30; ++i) lab::g_env.log.push_back(p1[i]);
    return lab::ret32();
}
void reset() { g_n180 = 0; g_r0 = 0; }
} // namespace

LAB_TEST(0x00476CF0, 161, ZItem_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00476CF0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x005BF190, (void*)&M5BF190);
    cm.mock(0x004739E0, (void*)&M4739E0);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, U>::fn);
    cm.mock(0x00441320, (void*)&M441320);
    cm.sites({0x00476D26, 0x00476D3D, 0x00476D6E, 0x00476D83});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t ob[0x20], vb[0x20], eb[0x20];
    lab::MockVT svt, ovt, evt;
    svt.set(180, (void*)&M180);
    svt.set(38, (void*)&M38);
    ovt.set(9, (void*)&M9);
    evt.set(38, (void*)&M38);
    g_ob = ob; g_vb = vb; g_eb = eb;
    lab::SysIf sysA, sysB;
    g_A = &sysA; g_B = &sysB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sysA.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ob, sizeof ob); lab::fill(c.rng, vb, sizeof vb); lab::fill(c.rng, eb, sizeof eb);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(ob, 0, ovt.slot);
        lab::putp(eb, 0, evt.slot);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysA.blk);
        const uint32_t a1 = (c.rng.below(6) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { reset(); return original(self, a1); }, [&] { reset(); return h2::impl::ZItem_vf182(self, nullptr, a1); });
    }
}
