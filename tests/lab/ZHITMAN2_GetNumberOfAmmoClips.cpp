// Differential test: ZHITMAN2_GetNumberOfAmmoClips (0x0051DB40, __thiscall, 1 stack argument = weapon, RET 4) against the original code. this has
// slot 72 (3 args: logs this / the word, writes the iterator mock through the out-pointer); the iterator has slots 5 (0 args: 0 or not), 18 (1 arg) and
// 20 (1 arg: writes ref through its pointer, 0 in a quarter of the calls so the loop ends through the callee's side effect, and returns a random
// "next" value); the weapon has slots 203 (template or 0) and 208 (clip size 1..4, never 0: the original divides by it); the template has 193 (AL 0 or
// not) and 200 (1 arg: the ammo type 1 / 2); 0x00424330 (GeomRefToPtr, thiscall 1 arg, mocked at 0x0051DBFC) returns one of three ammo objects with
// slots 115 (1 arg, AL), 177 (type 1..3) and 191 (rounds -2..9). Out-pointers into the function's stack are written, never logged. EAX in full.
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHITMAN2_GetNumberOfAmmoClips.cpp"

namespace {
alignas(16) uint8_t Tgc_this[0x1200], Tgc_iter[0x20], Tgc_weap[0x20], Tgc_tmpl[0x20], Tgc_o[3][0x20], Tgc_sys[0x100], Tgc_edb[0x20];
uint32_t Tgc_P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t __fastcall Tgc_V72(void* self, void*, uint32_t a, uint32_t w, void* outp) { lab::rec(72u, self, a, w); lab::putp(outp, 0, Tgc_iter); return lab::ret32(); }
uint32_t __fastcall Tgc_V5(void* self, void*) { lab::rec(5u, self); return (lab::ret32() % 6u == 0) ? 0u : lab::ret32() | 1u; }
uint32_t __fastcall Tgc_V18(void* self, void*, void* p) { lab::rec(18u, self); lab::refRunInit(p, lab::ret32()); return lab::ret32(); }
uint32_t __fastcall Tgc_V20(void* self, void*, void* p) { lab::rec(20u, self); lab::refRunSeen(p); lab::refRunNext(p, (lab::ret32() % 4u == 0) ? 0u : lab::ret32(), lab::get32(p, 4) + 1u); return lab::ret32(); }
uint32_t __fastcall Tgc_V203(void* self, void*) { lab::rec(203u, self); return (lab::ret32() % 6u == 0) ? 0u : Tgc_P(Tgc_tmpl); }
uint32_t __fastcall Tgc_V208(void* self, void*) { lab::rec(208u, self); return 1u + lab::ret32() % 4u; }
uint32_t __fastcall Tgc_V193(void* self, void*) { lab::rec(193u, self); return (lab::ret32() % 6u == 0) ? (lab::ret32() & 0xFFFFFF00u) : (lab::ret32() | 1u); }
uint32_t __fastcall Tgc_V200(void* self, void*, uint32_t a) { lab::rec(200u, self, a); return 1u + lab::ret32() % 2u; }
uint32_t __fastcall Tgc_Geom(void* self, void*, uint32_t r) { lab::rec(0x00424330u, self, r); return Tgc_P(Tgc_o[lab::ret32() % 3u]); }
uint32_t __fastcall Tgc_V115(void* self, void*, uint32_t a) { lab::rec(115u, self, a); return (lab::ret32() % 4u == 0) ? (lab::ret32() & 0xFFFFFF00u) : (lab::ret32() | 1u); }
uint32_t __fastcall Tgc_V177(void* self, void*) { lab::rec(177u, self); return 1u + lab::ret32() % 3u; }
uint32_t __fastcall Tgc_V191(void* self, void*) { lab::rec(191u, self); return static_cast<uint32_t>(static_cast<int32_t>(lab::ret32() % 12u) - 2); }
}

LAB_TEST(0x0051DB40, 383, ZHITMAN2_GetNumberOfAmmoClips) {
    lab::FrameWatch(true);
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0051DB40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Tgc_Geom);
    cm.sites({0x0051DBFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT hvt, ivt, wvt, tvt, ovt;
    hvt.set(72, (void*)&Tgc_V72);
    ivt.set(5, (void*)&Tgc_V5);
    ivt.set(18, (void*)&Tgc_V18);
    ivt.set(20, (void*)&Tgc_V20);
    wvt.set(203, (void*)&Tgc_V203);
    wvt.set(208, (void*)&Tgc_V208);
    tvt.set(193, (void*)&Tgc_V193);
    tvt.set(200, (void*)&Tgc_V200);
    ovt.set(115, (void*)&Tgc_V115);
    ovt.set(177, (void*)&Tgc_V177);
    ovt.set(191, (void*)&Tgc_V191);
    lab::Scene sc;
    sc.add(Tgc_this, sizeof Tgc_this);
    sc.add(Tgc_iter, sizeof Tgc_iter);
    sc.add(Tgc_weap, sizeof Tgc_weap);
    sc.add(Tgc_tmpl, sizeof Tgc_tmpl);
    for (int k = 0; k < 3; ++k) sc.add(Tgc_o[k], sizeof Tgc_o[k]);
    sc.add(Tgc_sys, sizeof Tgc_sys);
    sc.add(Tgc_edb, sizeof Tgc_edb);
    sc.globalPtr(0x006A8C64, Tgc_sys, 0);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, Tgc_this, sizeof Tgc_this);
        lab::fill(c.rng, Tgc_iter, sizeof Tgc_iter);
        lab::fill(c.rng, Tgc_weap, sizeof Tgc_weap);
        lab::fill(c.rng, Tgc_tmpl, sizeof Tgc_tmpl);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, Tgc_o[k], sizeof Tgc_o[k]);
        lab::fill(c.rng, Tgc_sys, sizeof Tgc_sys);
        lab::fill(c.rng, Tgc_edb, sizeof Tgc_edb);
        sc.globalPtr(0x006A8C64, Tgc_sys, 0);
        lab::putp(Tgc_sys, 0x98, Tgc_edb);
        lab::putp(Tgc_this, 0, hvt.slot);
        lab::putp(Tgc_iter, 0, ivt.slot);
        lab::putp(Tgc_weap, 0, wvt.slot);
        lab::putp(Tgc_tmpl, 0, tvt.slot);
        for (int k = 0; k < 3; ++k) lab::putp(Tgc_o[k], 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tgc_this, Tgc_weap); }, [&] { return h2::impl::ZHITMAN2_GetNumberOfAmmoClips(Tgc_this, nullptr, Tgc_weap); });
    }
}
