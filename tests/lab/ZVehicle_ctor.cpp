// Differential test: ZVehicle_ctor (0x00595090) against the original code. g_pSysInterface (0x006A8C64) is driven between two sysif fixtures (A / B): the five-plus lookups of the original re-read the
// global and [g+0x98] each time, and the mocks of 0x004206E0 / 0x00591C40 / 0x00591E50 re-point both (so a cached engine object fails) AND write random dwords into the `this` block at the fields the
// constructor stores before and after the call (so the order of stores against calls is checked). Mocked: 0x00591E50 (base ctor, 3 args), 0x00591C40 x3 (ECX = sub-object address, 2 args),
// 0x004206E0 x9 (4 args, returns a random FULL EAX: only AX may be stored, as a word: the neighbours of every word field are random and compared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZVehicle_ctor.cpp"

namespace {
alignas(16) uint8_t g_self[0x340];
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
lab::Scene* g_sc = nullptr;
const uint32_t kOffs[] = {0x000, 0x1A3, 0x1A7, 0x1C0, 0x1F4, 0x240, 0x244, 0x248, 0x24A, 0x24C, 0x24E, 0x250, 0x252, 0x254, 0x256, 0x258, 0x25A, 0x25E, 0x262, 0x266, 0x26A, 0x32A, 0x2EE, 0x302, 0x316};

uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
void Perturb() {
    const uint32_t k = lab::ret32();
    if (k & 1) g_sc->setG<uint32_t>(0x006A8C64, B((k & 2) ? g_sysB->blk : g_sysA->blk));
    if (k & 4) { lab::putp(g_sysA->blk, 0x98, (k & 8) ? g_sysB->engine : g_sysA->engine); lab::putp(g_sysB->blk, 0x98, (k & 0x10) ? g_sysA->engine : g_sysB->engine); }
    const uint32_t n = (k >> 5) & 3;
    for (uint32_t i = 0; i < n; ++i) lab::put32(g_self, kOffs[lab::ret32() % (sizeof kOffs / sizeof kOffs[0])], lab::ret32());     // scribble over `this` fields
}
template <unsigned S, class... A> struct MP {
    static uint32_t __fastcall fn(void* self, void*, A... a) { lab::rec(S, self, a...); const uint32_t r = lab::ret32(); Perturb(); return r; }
};
} // namespace

LAB_TEST(0x00595090, 565, ZVehicle_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00595090;
    lab::SysIf sysA, sysB;
    g_sysA = &sysA; g_sysB = &sysB;
    lab::CallMocks cm;
    cm.mock(0x00591E50, (void*)&MP<0x00591E50, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00591C40, (void*)&MP<0x00591C40, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&MP<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005950BF, 0x005950D7, 0x005950EE, 0x00595105, 0x00595133, 0x00595158, 0x0059517D, 0x005951A1, 0x005951C6, 0x005951EB, 0x0059520F, 0x00595234, 0x00595270});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_sc = nullptr;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(g_self, sizeof g_self);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    sysA.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, B(sysA.blk));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3); }, [&] { return h2::impl::ZVehicle_ctor(g_self, nullptr, a1, a2, a3); });
    }
}
