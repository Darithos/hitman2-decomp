// Differential test: ZInputActions::GetActiveActions (0x00409710) against the original code. __thiscall, one stack argument (RET 4: the collector a1 with slot 1); the original returns the caller's EAX when
// [this+0x121C] is null and 0 otherwise: it is called through lab::EaxThunk with a random entry EAX k (also passed as `entryEax`), all 32 bits compared.
// Mocks: the outer list (slots 18 / 20: scripted element count 0..3, it = index + 1 and the element pointer, then it = 0), the elements (inner list at [e+0x1D], null a third of the time), the inner lists (same slots,
// their own scripted counts 0..3), the action records s ({kind 0 / 1 / 2 / 5, target}), 0x0040B8B0 (mocked at 0x00409789) and 0x0040A870 (0x004097A4): thiscall, RET 0, AL = 0/1 with junk above, logging the target;
// the collector's slot 1 logs the record index.
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputActions_GetActiveActions.cpp"

namespace {
alignas(16) uint8_t Tga_self[0x1240], Tga_outer[0x20], Tga_E[4][0x40], Tga_in[4][0x20], Tga_S[4][0x10], Tga_coll[0x20];
lab::MockVT Tga_lvt, Tga_cvt;
uint32_t Tga_nOuter = 0, Tga_nIn[4] = {0, 0, 0, 0}, Tga_cnt[5] = {0, 0, 0, 0, 0};
int Tga_li(const void* p) { if (p == Tga_outer) return 4; for (int k = 0; k < 4; ++k) if (p == Tga_in[k]) return k; return 9; }
uint32_t __fastcall Tga_M18(void* self, void*, uint32_t* it) { lab::rec(18u, nullptr, Tga_li(self)); Tga_cnt[Tga_li(self)] = 0; lab::refRunInit(it, lab::ret32()); return lab::ret32(); }
uint32_t __fastcall Tga_M20(void* self, void*, uint32_t* it) {
    const int li = Tga_li(self);
    const uint32_t j = Tga_cnt[li]++;
    lab::rec(20u, nullptr, li, j);
    lab::refRunSeen(it);
    const uint32_t n = li == 4 ? Tga_nOuter : Tga_nIn[li];
    if (j < n) { lab::refRunNext(it, 1u + j, lab::get32(it, 4) + 1u); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(li == 4 ? static_cast<void*>(Tga_E[j]) : static_cast<void*>(Tga_S[j]))); }
    lab::refRunNext(it, 0u, lab::get32(it, 4) + 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tga_E[3]));
}
uint32_t __fastcall Tga_M40b8b0(void* self, void*) { lab::rec(0x0040B8B0u, self); const uint32_t r = lab::ret32(); return (r & 0xFFFFFF00u) | ((r >> 3) & 1u); }
uint32_t __fastcall Tga_M40a870(void* self, void*) { lab::rec(0x0040A870u, self); const uint32_t r = lab::ret32(); return (r & 0xFFFFFF00u) | ((r >> 4) & 1u); }
uint32_t __fastcall Tga_M1(void* self, void*, void* s) { lab::rec(1u, nullptr, static_cast<uint32_t>((static_cast<uint8_t*>(s) - &Tga_S[0][0]) / 0x10)); return lab::ret32(); }
} // namespace

LAB_TEST(0x00409710, 232, ZInputActions_GetActiveActions) {
    lab::FrameWatch(true);
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00409710);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040B8B0, (void*)&Tga_M40b8b0);
    cm.mock(0x0040A870, (void*)&Tga_M40a870);
    cm.sites({0x00409789, 0x004097A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tga_lvt.set(18, (void*)&Tga_M18);
    Tga_lvt.set(20, (void*)&Tga_M20);
    Tga_cvt.set(1, (void*)&Tga_M1);
    lab::Scene sc;
    sc.add(Tga_self, sizeof Tga_self);
    sc.add(Tga_outer, sizeof Tga_outer);
    for (auto& e : Tga_E) sc.add(e, sizeof e);
    for (auto& i : Tga_in) sc.add(i, sizeof i);
    for (auto& s : Tga_S) sc.add(s, sizeof s);
    sc.add(Tga_coll, sizeof Tga_coll);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tga_self, sizeof Tga_self);
        lab::fill(c.rng, Tga_outer, sizeof Tga_outer);
        for (auto& e : Tga_E) lab::fill(c.rng, e, sizeof e);
        for (auto& l : Tga_in) lab::fill(c.rng, l, sizeof l);
        for (auto& s : Tga_S) lab::fill(c.rng, s, sizeof s);
        lab::fill(c.rng, Tga_coll, sizeof Tga_coll);
        lab::putp(Tga_outer, 0, Tga_lvt.slot);
        for (auto& l : Tga_in) lab::putp(l, 0, Tga_lvt.slot);
        lab::putp(Tga_coll, 0, Tga_cvt.slot);
        lab::putp(Tga_self, 0x121C, c.rng.below(5) == 0 ? nullptr : (void*)Tga_outer);
        Tga_nOuter = c.rng.below(4);
        for (int k = 0; k < 4; ++k) {
            lab::putp(Tga_E[k], 0x1D, c.rng.below(3) == 0 ? nullptr : (void*)Tga_in[k]);
            Tga_nIn[k] = c.rng.below(4);
        }
        for (auto& s : Tga_S) { static const uint32_t kinds[4] = {0, 1, 2, 5}; lab::put32(s, 0, kinds[c.rng.below(4)]); }
        for (auto& n : Tga_cnt) n = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tga_self, Tga_coll); }, [&] { return h2::impl::ZInputActions_GetActiveActions(Tga_self, k, Tga_coll); });
    }
}
