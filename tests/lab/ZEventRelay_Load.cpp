// Differential test: ZEventRelay_Load (0x004D4F00, __thiscall, RET 4). Mocked: 0x0042BDA0 (sites 4D4F17, 4D4F22), 0x0042BDE0 (4D4F2D), 0x0042BE20 (4D4F38), all __thiscall on the stream with one
// stack argument (RET 4); 0x004206E0 (site 4D4F5A, RET 0x10, four stack arguments) with a full-32-bit random result whose low word is stored at this+0x76. EAX = (result & ~0xFF) | 1.
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZEventRelay_Load.cpp"

LAB_TEST(0x004D4F00, 106, ZEventRelay_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D4F00;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D4F17, 0x004D4F22, 0x004D4F2D, 0x004D4F38, 0x004D4F5A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZEventRelay_Load(self, nullptr, stream); });
    }
}
