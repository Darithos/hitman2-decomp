// Differential test: FUN_0049ece0 (0x0049ECE0, __thiscall, plain RET) against the original code. The list embedded at this+0x122 has a mock vtable: slot 5 (no stack arg; zero about a third of
// the time: ends the outer loop), 18 / 17 / 20 (one stack arg each, RET 4; custom mocks that fill the stack RefRun the argument points at, no stack address is logged; slot 20 ends the walk at
// random). Direct callees (mocked): 0x00424330 (RET 4, site 0x0049ED2E, a geom block or null) and 0x0049E8E0 (RET 4, site 0x0049ED6A). The geom's slot 115 (1 stack arg) answers true / false in AL.
// EAX is 0 on every exit (compared in full). g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049ece0.cpp"

namespace {
void* g_syd_ece0_geom = nullptr;
uint32_t __fastcall syd_ece0_L5(void* self, void*) { lab::rec(5, self); const uint32_t r = lab::ret32(); return (r % 3u == 0u) ? 0u : (r | 1u); }
uint32_t __fastcall syd_ece0_L17(void* self, void*, uint32_t*) { lab::rec(17, self); return lab::ret32(); }
uint32_t __fastcall syd_ece0_L18(void* self, void*, uint32_t* p) { lab::rec(18, self); p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall syd_ece0_L20(void* self, void*, uint32_t* p) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    p[0] = (r % 4u == 0u) ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
void* __fastcall syd_ece0_D4330(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return (lab::ret32() % 3u == 0u) ? nullptr : g_syd_ece0_geom; }
uint32_t __fastcall syd_ece0_G115(void* self, void*, uint32_t a) { lab::rec(115, self, a); const uint32_t r = lab::ret32(); return (r & 1u) ? (r | 2u) : (r & 0xFFFFFF00u); }
} // namespace

LAB_TEST(0x0049ECE0, 160, FUN_0049ece0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049ECE0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&syd_ece0_D4330);
    cm.mock(0x0049E8E0, (void*)&lab::MockU32<0x0049E8E0, uint32_t>::fn);
    cm.sites({0x0049ED2E, 0x0049ED6A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT lvt, gvt;
    lvt.set(5, (void*)&syd_ece0_L5);
    lvt.set(17, (void*)&syd_ece0_L17);
    lvt.set(18, (void*)&syd_ece0_L18);
    lvt.set(20, (void*)&syd_ece0_L20);
    gvt.set(115, (void*)&syd_ece0_G115);
    g_syd_ece0_geom = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(self, 0x122, lvt.slot);
        lab::putp(geom, 0, gvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049ece0(self, nullptr); });
    }
}
