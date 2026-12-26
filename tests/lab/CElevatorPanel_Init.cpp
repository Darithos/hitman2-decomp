// Differential test: CElevatorPanel_Init (0x004D31A0) against the original code. __thiscall, RET 8 (arg1 unused, arg2 = the stream); EAX = the last 0x005C1430 result.
// Mocked callees (Lab v2): 0x005C1430 read-dword (sites 004D31AA, 004D31C5, 004D31E0), 0x005C1530 read-word (site 004D31D2), both __thiscall(stream) RET 0 returning a random
// EAX (the word reader's result is stored as AX only); 0x00424330 __thiscall(engine, VALUE) RET 4 (site 004D31BB). The mocks log the receiver and arguments. Global
// g_pSysInterface (0x006A8C64) is the lab::SysIf pointer fixture; the engine object read from [sys+0x98] is the receiver of 0x00424330.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CElevatorPanel_Init.cpp"

namespace {
uint32_t __fastcall MockR32(void* self, void*) { lab::rec(0x005C1430, self); return lab::ret32(); }
uint32_t __fastcall MockR16(void* self, void*) { lab::rec(0x005C1530, self); return lab::ret32(); }
uint32_t __fastcall MockLk(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004D31A0, 77, CElevatorPanel_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D31A0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&MockR32);
    cm.mock(0x005C1530, (void*)&MockR16);
    cm.mock(0x00424330, (void*)&MockLk);
    cm.sites({0x004D31AA, 0x004D31BB, 0x004D31C5, 0x004D31D2, 0x004D31E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t strm[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, strm); },
                  [&] { return h2::impl::CElevatorPanel_Init(self, nullptr, a1, strm); });
    }
}
