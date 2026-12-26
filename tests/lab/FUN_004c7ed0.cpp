// Differential test: FUN_004c7ed0 (0x004C7ED0) against the original code. __thiscall, plain RET, result float in ST0 (two .rdata constants).
// Mocked: 0x00424330 __thiscall(engine, ref) RET 4 (sites 004C7EE7, 004C7F14): the first lookup always returns the geometry block, the second returns it or null (per iteration);
// vtable slot 70 (3 stack arguments, RET 12): logs the word, what the local holds on entry (the caller's ECX = this) and sometimes overwrites the local with a scripted reference;
// slot 115 (1 argument, RET 4, result tested through AL only), slot 257 (no argument, plain RET, full EAX tested). g_pSysInterface = the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004c7ed0.cpp"

namespace {
alignas(16) uint8_t g_geom[0x40];
bool g_second_null = false;
int g_lookups = 0;
void* __fastcall MockLookup(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    (void)lab::ret32();
    const int n = g_lookups++;
    return (n == 0 || !g_second_null) ? static_cast<void*>(g_geom) : nullptr;
}
uint32_t __fastcall MockV70(void* self, void*, uint32_t word, uint32_t pLocal, uint32_t zero) {
    uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(pLocal));
    lab::rec(70, self, word, *p, zero);                 // *p = the caller's ECX at entry (this): the same in both runs
    const uint32_t v = lab::ret32();
    if (v & 1u) *p = v;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C7ED0, 130, FUN_004c7ed0) {
    typedef float(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C7ED0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&MockLookup);
    cm.sites({0x004C7EE7, 0x004C7F14});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT gvt;
    gvt.set(70, (void*)&MockV70);
    gvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    gvt.set(257, (void*)&lab::MockZ<257>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_geom, sizeof g_geom);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_geom, sizeof g_geom);
        lab::putp(g_geom, 0, gvt.slot);
        sys.fill(c.rng);
        g_second_null = (i % 5) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_lookups = 0; return original(self); },
                  [&] { g_lookups = 0; return h2::impl::FUN_004c7ed0(self, nullptr); });
    }
}
