// Differential test: ZCharacterSound_Init (0x004A9620). __thiscall, TWO stack arguments (RET 8; the first is never read, the second is the reader whose address is ECX of every callee). Calls
// 0x005C1330 (int reader: ECX = reader, no stack argument, plain RET; sites 0x004A962A, 0x004A9634, 0x004A9655) and 0x005C1240 (float reader: same convention, the value comes back in ST0; sites
// 0x004A963E, 0x004A9648; the mock returns a random float in ST0, the original stores it with FSTP). Global g_pSysInterface (0x006A8C64) is read once after the calls: EAX = &sys[0x38], and
// [sys+0x38] is copied to this+0x7E unless this+0x7E == sys+0x38 (alias: driven with an arena block where self+0x7E == sys+0x38). The x87 tag word is compared by Both.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCharacterSound_Init.cpp"

LAB_TEST(0x004A9620, 88, ZCharacterSound_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004A9620;
    lab::CallMocks cm;
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.sites({0x004A962A, 0x004A9634, 0x004A963E, 0x004A9648, 0x004A9655});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t reader[0x40];
    alignas(16) uint8_t arena[0x2400];                         // alias case: g_pSysInterface := arena+0x100, this := arena+0x100+0x38-0x7E
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    sc.add(arena, sizeof arena);
    sys.declare(sc);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        lab::fill(c.rng, arena, sizeof arena);
        sys.fill(c.rng);
        const uint32_t unusedArg = c.rng.u32();
        uint8_t* me = self;
        if (i % 5 == 0) {                                      // alias: this+0x7E == sys+0x38
            sc.globalPtr(0x006A8C64, arena + 0x100, 0);
            me = arena + 0x100 + 0x38 - 0x7E;
        } else {
            sc.globalPtr(0x006A8C64, sys.blk, 0);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(me, unusedArg, reader); },
                  [&] { return h2::impl::ZCharacterSound_Init(me, nullptr, unusedArg, reader); });
    }
}
