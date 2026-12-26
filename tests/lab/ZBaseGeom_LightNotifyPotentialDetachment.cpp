// Differential test: ZBaseGeom::LightNotifyPotentialDetachment (0x005BF750) against the original code. __thiscall, one stack argument (RET 4: a flag tested through its low byte); the early exits return the caller's EAX with
// AL = [this+0x58]: the original is called through lab::EaxThunk with a random entry EAX k (also passed as `entryEax`) and all 32 bits are compared.
// Fixture: a private system-interface block (sys+0x98 -> a 0x5D40-byte engine block whose unaligned dword +0x5D1F is the manager object or null; the shared lab::SysIf engine block is too small for that offset), g_pSysInterface := it.
// Manager slot 2 (+8, 2 args: &count, [this+0x6C]; RET 8): writes the count (0..4, at random 0) and returns an array of pointers to four objects (entries may repeat), logging [this+0x6C]. The objects' counter byte (+0x58) and flag dword (+0x3C) are compared in the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZBaseGeom_LightNotifyPotentialDetachment.cpp"

namespace {
alignas(16) uint8_t Tlp_self[0x80], Tlp_sys[0x100], Tlp_eng[0x5D40], Tlp_mgr[0x20], Tlp_obj[4][0x80];
alignas(16) uint32_t Tlp_arr[8];
lab::MockVT Tlp_mvt;
uint32_t Tlp_count = 0;
uint32_t __fastcall Tlp_M2(void* self, void*, uint32_t* out, uint32_t a) {
    lab::rec(2u, self, a, Tlp_count);
    *out = Tlp_count;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tlp_arr));
}
} // namespace

LAB_TEST(0x005BF750, 194, ZBaseGeom_LightNotifyPotentialDetachment) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005BF750);
    const Fn original = th.as<Fn>();
    Tlp_mvt.set(2, (void*)&Tlp_M2);
    lab::Scene sc;
    sc.add(Tlp_self, sizeof Tlp_self);
    sc.add(Tlp_sys, sizeof Tlp_sys);
    sc.add(Tlp_eng, sizeof Tlp_eng);
    sc.add(Tlp_mgr, sizeof Tlp_mgr);
    sc.add(reinterpret_cast<uint8_t*>(Tlp_arr), sizeof Tlp_arr);
    for (auto& o : Tlp_obj) sc.add(o, sizeof o);
    sc.globalPtr(0x006A8C64, Tlp_sys, sizeof Tlp_sys);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tlp_self, sizeof Tlp_self);
        lab::fill(c.rng, Tlp_sys, sizeof Tlp_sys);
        lab::fill(c.rng, Tlp_eng, sizeof Tlp_eng);
        lab::fill(c.rng, Tlp_mgr, sizeof Tlp_mgr);
        for (auto& o : Tlp_obj) { lab::fill(c.rng, o, sizeof o); if (c.rng.below(3) == 0) o[0x58] = 0; }
        lab::putp(Tlp_sys, 0x98, Tlp_eng);
        lab::putp(Tlp_mgr, 0, Tlp_mvt.slot);
        lab::putp(Tlp_eng, 0x5D1F, c.rng.below(4) == 0 ? nullptr : (void*)Tlp_mgr);
        for (auto& e : Tlp_arr) e = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tlp_obj[c.rng.below(4)]));
        Tlp_count = c.rng.below(5) == 0 ? 0u : 1u + c.rng.below(4);
        if (c.rng.below(3) == 0) Tlp_self[0x58] = 0;
        const uint32_t a1 = c.rng.below(2) ? 0u : (1u + c.rng.below(255)) | (c.rng.u32() << 8);
        const uint32_t a1x = c.rng.below(5) == 0 ? (c.rng.u32() & ~0xFFu) : a1;                // low byte zero, junk above
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tlp_self, a1x); }, [&] { return h2::impl::ZBaseGeom_LightNotifyPotentialDetachment(Tlp_self, k, a1x); });
    }
}
