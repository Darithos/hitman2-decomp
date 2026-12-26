// Differential test: ZParticleController_ctor (0x00446730), a MSVC EH-framed constructor (the frame is not observable; only the logic is compared).
//   * g_pSysInterface = SysIf fixture (engine object at sys+0x98); the three callees are mocked and logged:
//       0x00455100 (site 0x00446760, __thiscall RET 12: base ctor; it also DIRTIES the object so the stores after the call are proven by the post-state),
//       0x004206E0 (site 0x004467A2, __thiscall RET 16, 4 args: the two .data string addresses are logged by value, a random full EAX comes back: only AX may be stored),
//       0x004DFA10 (site 0x004467CE, __cdecl RET, 1 arg: the allocator returns the test table block or NULL (about 1/3), the original never dereferences a null result);
//   * the object block is 0x28440 bytes (every written offset up to 0x28425 plus margin); it is filled with a non-zero pattern byte (so a missed store of the 0x1000-entry array shows)
//     plus random dwords at the written scalars; the allocation block is 0x1C640 bytes with the same treatment (the 65-entry table + the 0x40 store). To stay inside the
//     watchdog the original is traced only for the first iterations (the 0x1000-entry loop is ~30k instructions): coverage needs just one run of each path.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleController_ctor.cpp"

namespace {
alignas(16) uint8_t g_self[0x28440];
alignas(16) uint8_t g_tab[0x1C640];
bool g_nullAlloc = false;

uint32_t __fastcall BaseCtorMock(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455100u, self, a, b, c);
    uint8_t* p = static_cast<uint8_t*>(self);
    static const unsigned offs[] = {0x00, 0x1C, 0x20, 0x24, 0x44, 0x48, 0x2801C, 0x28018, 0x2841C, 0x28420, 0x28422, 0x28424};
    memset(p + 0x1C, (int)(lab::ret32() | 1), 0x28440 - 0x1C);
    for (unsigned o : offs) lab::put32(p, o, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    (void)r;
    return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_tab;
}
} // namespace

LAB_TEST(0x00446730, 264, ZParticleController_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00446730;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&BaseCtorMock);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.sites({0x00446760, 0x004467A2, 0x004467CE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_tab, sizeof g_tab);
    sys.declare(sc);
    c.traced = 3000 - 6;                                                     // trace only 6 original runs (see the header): 2 of them take the allocator-null path
    for (int i = 0; i < 1500; ++i) {
        memset(g_self, (int)(c.rng.u32() | 1), sizeof g_self);
        lab::fill(c.rng, g_self, 0x100);
        lab::fill(c.rng, g_self + 0x27FF0, 0x450);
        memset(g_tab, (int)(c.rng.u32() | 1), sizeof g_tab);
        lab::fill(c.rng, g_tab, 0x40);
        lab::fill(c.rng, g_tab + 0x1C4F0, 0x150);
        sys.fill(c.rng);
        g_nullAlloc = (i % 3 == 1);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a, b, d); }, [&] { return h2::impl::ZParticleController_ctor(g_self, nullptr, a, b, d); });
    }
}
