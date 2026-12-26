// Differential test: ZWindElement_Command (0x004B1370) against the original code. The callee 0x004B1910 (__thiscall, one stack argument, RET 4) is a MockU32 that logs ECX (= [this+0x76]) and its
// argument (= [[this+0x6E]+8]); the command's low word is 0x401 about half of the time (also with a random high word). The result is a full 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZWindElement_Command.cpp"

LAB_TEST(0x004B1370, 29, ZWindElement_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004B1370;
    lab::CallMocks cm;
    cm.mock(0x004B1910, (void*)&lab::MockU32<0x004B1910, uint32_t>::fn);
    cm.sites({0x004B1383});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t owner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0x6E, owner);
        uint32_t cmd = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: cmd = (cmd & 0xFFFF0000u) | 0x401u; break;           // the matching word, random high word
            case 1: cmd = 0x401u; break;
            case 2: cmd = (cmd & 0xFFFF0000u) | 0x400u; break;           // near miss
            default: break;
        }
        const uint32_t data = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, (void*)(uintptr_t)data); }, [&] { return h2::impl::ZWindElement_Command(self, nullptr, cmd, (void*)(uintptr_t)data); });
    }
}
