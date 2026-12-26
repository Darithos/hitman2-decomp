// Differential test: CLevelControl63_LoadInit (0x00501520, __thiscall, plain RET) against the original code. Global g_pSysInterface (lab::SysIf). self has slot 47 (+0xBC, 1 arg); direct callees
// 0x004206E0 (thiscall RET 16, four arguments; random full EAX, the low word is stored), 0x00422270 (thiscall RET 0; returns the names object N), 0x00424330 (thiscall RET 4; random full EAX,
// returned and stored) are mocked and log ECX. N has slot 34 (2 args: logs the content of the out local, writes a random id into it). The 0x004206E0 mock sometimes replaces the engine pointer
// [sys+0x98] by a second engine block, so the per-call re-read of g_pSysInterface->+0x98 is checked. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl63_LoadInit.cpp"

namespace {
lab::SysIf* gLc_sys = nullptr;
uint8_t *gLc_n = nullptr, *gLc_e2 = nullptr;
uint32_t __fastcall lc_M06E0(void* s, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, s, a, b, d, e);
    if ((lab::ret32() & 7u) == 0) lab::putp(gLc_sys->blk, 0x98, gLc_e2);
    return lab::ret32();
}
void* __fastcall lc_M2270(void* s, void*) { lab::rec(0x00422270, s); return gLc_n; }
uint32_t __fastcall lc_N34(void* s, void*, uint32_t a, uint32_t* out) { lab::rec(34, s, a, *out); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x00501520, 437, CLevelControl63_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00501520;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lc_M06E0);
    cm.mock(0x00422270, (void*)&lc_M2270);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00501551, 0x00501577, 0x0050159C, 0x005015C2, 0x005015E8, 0x0050160D, 0x00501633, 0x00501659, 0x0050167E, 0x00501696, 0x005016C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vtS, vtN;
    vtS.set(47, (void*)&lab::MockU32<47, uint32_t>::fn);
    vtN.set(34, (void*)&lc_N34);
    alignas(16) static uint8_t self[0x2A0], n[0x20], e2[0x100];
    gLc_n = n; gLc_e2 = e2;
    static lab::SysIf sys;
    gLc_sys = &sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(n, sizeof n); sc.add(e2, sizeof e2);
    sys.declare(sc);
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, n, sizeof n); lab::fill(c.rng, e2, sizeof e2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot); lab::putp(n, 0, vtN.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl63_LoadInit(self, nullptr); });
    }
}
