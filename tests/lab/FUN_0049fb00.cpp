// Differential test: FUN_0049fb00 (0x0049FB00, __thiscall, one stack argument = an object with a virtual lookup, RET 4) against the original code. The argument object's slot 39 (2 stack args,
// RET 8; zero about half of the time), the direct __cdecl 0x00619070 (two stack args, caller cleans, sites 0x0049FB23; zero / non-zero) and 0x00424330 (RET 4, sites 0x0049FB3E / 0x0049FB72;
// the geom block or null) are mocked; the geom's slot 72 takes 3 stack args (RET 0xC). this+0x8A is zero in some cases. EAX is 1 on every path (compared in full). g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049fb00.cpp"

namespace {
void* g_syc_fb00_geom = nullptr;
uint32_t __cdecl syc_fb00_D619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? 0u : (r | 2u);
}
void* __fastcall syc_fb00_D4330(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return (lab::ret32() % 3u == 0u) ? nullptr : g_syc_fb00_geom; }
} // namespace

LAB_TEST(0x0049FB00, 183, FUN_0049fb00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049FB00;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&syc_fb00_D619070);
    cm.mock(0x00424330, (void*)&syc_fb00_D4330);
    cm.sites({0x0049FB23, 0x0049FB3E, 0x0049FB72});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t opt[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT ovt, gvt;
    ovt.set(39, (void*)&lab::MockZ<39, uint32_t, uint32_t>::fn);
    gvt.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    g_syc_fb00_geom = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(opt, sizeof opt);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, opt, sizeof opt);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(opt, 0, ovt.slot);
        lab::putp(geom, 0, gvt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x8A, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, opt); }, [&] { return h2::impl::FUN_0049fb00(self, nullptr, opt); });
    }
}
