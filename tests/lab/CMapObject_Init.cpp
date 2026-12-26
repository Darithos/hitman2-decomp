// Differential test: CMapObject_Init (0x00542C60, RET 8; the first stack argument is never read, the second is the stream object used as ECX for two calls). Direct callees mocked: 0x005C1630 (site
// 0x00542C6A) and 0x005C1430 (site 0x00542C74), both __thiscall without stack argument, MockU32 (the second returns zero a third of the time so both values of the setnz byte are driven), and
// 0x004206E0 (site 0x00542C9B, RET 0x10: four stack arguments) with a full-32-bit random result whose low word is stored to the word global 0x006B01EC.
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h), word global 0x006B01EC (output).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CMapObject_Init.cpp"

namespace {
uint32_t __fastcall soi_2c60_M1430(void* self, void*) {
    lab::rec(0x005C1430, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x00542C60, 75, CMapObject_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00542C60;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&lab::MockU32<0x005C1630>::fn);
    cm.mock(0x005C1430, (void*)&soi_2c60_M1430);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00542C6A, 0x00542C74, 0x00542C9B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.global(0x006B01EC, 2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::CMapObject_Init(self, nullptr, a1, stream); });
    }
}
