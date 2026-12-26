// Differential test: FUN_004d7310 (0x004D7310, __thiscall, RET 8; the first stack argument is never read, the second is the stream). Mocked: 0x005C1430 (sites 4D731A, 4D732F; zero a third of the
// time so both values of the `this[0x77] != 0` branch are driven), 0x005C1530 (4D7324), 0x005C1330 (4D7339; zero half of the time: setnz), all __thiscall on the stream without stack argument; and
// 0x004206E0 (site 4D7374, RET 0x10, four stack arguments) with a full-32-bit random result (low word stored at +0x7B, EAX = the result).
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d7310.cpp"

namespace {
uint32_t __fastcall stf_7310_M1430(void* self, void*) {
    lab::rec(0x005C1430, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x004D7310, 114, FUN_004d7310) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D7310;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&stf_7310_M1430);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D731A, 0x004D7324, 0x004D732F, 0x004D7339, 0x004D7374});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::FUN_004d7310(self, nullptr, a1, stream); });
    }
}
