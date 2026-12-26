// Differential test: ZHM2Camera1stp_NightvisionGoggles (0x004ECE90, __thiscall(on), RET 4, entryEax) against the original code, entered through lab::EaxThunk with a random entry EAX K (also the
// `entryEax` of the reimplementation). Global g_pSysInterface (lab::SysIf): sys+0x170C -> the object C (slots 31: 2 args, 34: 1 arg), sys+0x98 -> engine (receiver of the mocked 0x00422270
// (returns the names object N, slot 34: 2 args, logs the out local's content and writes a random id) and 0x00424330 (thiscall RET 4)). this+0x1E1 = 0 / 1 / other and `on` = 0 / 1 / other
// (only the low byte counts), this+0x1E2 = the effect object E (slots 11, 12; 0x004EEE90 thiscall RET 0 and 0x004EEDB0 thiscall RET 4 mocked) or null; E+0x197 -> block P; this+0x6E -> the
// control object L (slot 71: 3 args, NAKED pass-through returning its entry EAX in some cases, so the EAX = id preload is checked). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZHM2Camera1stp_NightvisionGoggles.cpp"

namespace {
uint8_t* gNv_n = nullptr;
uint32_t nv_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl nv_H71(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) { lab::rec(71, self, a, b, d, eaxIn); return nv_pol(eaxIn); }
__declspec(naked) void nv_M71() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call nv_H71
        add  esp, 20
        ret  12
    }
}
void* __fastcall nv_M2270(void* s, void*) { lab::rec(0x00422270, s); return gNv_n; }
uint32_t __fastcall nv_N34(void* s, void*, uint32_t a, uint32_t* out) { lab::rec(34, s, a, *out); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x004ECE90, 443, ZHM2Camera1stp_NightvisionGoggles) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004ECE90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&nv_M2270);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004EEE90, (void*)&lab::MockU32<0x004EEE90>::fn);
    cm.mock(0x004EEDB0, (void*)&lab::MockU32<0x004EEDB0, uint32_t>::fn);
    cm.sites({0x004ECED3, 0x004ECF00, 0x004ECF11, 0x004ECF59, 0x004ECF71, 0x004ECFC7, 0x004ED00D});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vtC, vtN, vtE, vtL;
    vtC.set(31, (void*)&lab::MockU32<31, uint32_t, uint32_t>::fn); vtC.set(34, (void*)&lab::MockU32<1034, uint32_t>::fn);
    vtN.set(34, (void*)&nv_N34);
    vtE.set(11, (void*)&lab::MockU32<11>::fn); vtE.set(12, (void*)&lab::MockU32<12>::fn);
    vtL.set(71, (void*)&nv_M71);
    alignas(16) static uint8_t self[0x200], cobj[0x20], n[0x20], e[0x200], p[0x200], l[0x200];
    gNv_n = n;
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(cobj, sizeof cobj); sc.add(n, sizeof n); sc.add(e, sizeof e); sc.add(p, sizeof p); sc.add(l, sizeof l);
    sys.declare(sc);
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, cobj, sizeof cobj); lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, e, sizeof e); lab::fill(c.rng, p, sizeof p); lab::fill(c.rng, l, sizeof l);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, cobj);
        lab::putp(cobj, 0, vtC.slot); lab::putp(n, 0, vtN.slot); lab::putp(e, 0, vtE.slot); lab::putp(l, 0, vtL.slot);
        lab::putp(e, 0x197, p);
        lab::putp(self, 0x6E, l);
        if (c.rng.below(5) == 0) lab::put32(self, 0x1E2, 0u); else lab::putp(self, 0x1E2, e);
        static const uint8_t S[] = {0, 0, 1, 1, 0x80};
        self[0x1E1] = S[c.rng.below(5)];
        uint32_t on = c.rng.u32();
        switch (c.rng.below(4)) { case 0: on &= 0xFFFFFF00u; break; case 1: on = 1u; break; case 2: on = 0u; break; default: on |= 1u; break; }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, on); },
                  [&] { return h2::impl::ZHM2Camera1stp_NightvisionGoggles(self, k, on); });
    }
}
