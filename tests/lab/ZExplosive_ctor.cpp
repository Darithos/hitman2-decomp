// Differential test: ZExplosive_ctor (0x00504220) against the original code. Direct calls mocked (callmock.h):
//  * 0x00455100 (base constructor, thiscall, 3 stack args): scribbles over the first 0x60 bytes of the object with scripted dwords (covers every field the constructor sets), so any
//    store that the original makes AFTER it (all of them) shows up as a post-state difference when it is moved before the call;
//  * 0x004206E0 (engine data base setting getter, thiscall, 4 stack args): returns a FULL random EAX: the constructor must store only AX, as a WORD (the objects are filled with random
//    bytes, so a dword store would clobber the neighbouring word fields); the log shows the 9 (name, 0, 0x68D954, id) argument tuples and the ECX = [[g]+0x98] of each call.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h); read nine times. The MSVC 6 exception frame of the original (fs:[0]) is
// not reproduced; the original's `address != &arg` guards are stack-address compares that are never equal.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZExplosive_ctor.cpp"

namespace {
uint32_t __fastcall M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    for (size_t k = 0; k < 0x60; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00504220, 483, ZExplosive_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00504220;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050424F, 0x005042BA, 0x005042DF, 0x00504303, 0x00504328, 0x0050434D, 0x00504371, 0x00504396, 0x005043BB, 0x005043DF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];                           // a second object is a guard (EAX must follow ECX)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZExplosive_ctor(self, nullptr, a1, a2, a3); });
    }
}
