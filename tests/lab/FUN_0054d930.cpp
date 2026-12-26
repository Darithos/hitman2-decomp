// Differential test: FUN_0054d930 (0x0054D930, __thiscall, one stack argument, RET 4) against the original code. this+0x6E -> object A, A+8 -> object B, B+0x3C = the flag dword (bit 0x800 driven
// both ways, the other bits random: EAX keeps them on that path). The key is 0x105 about a third of the time. The tail-jump target 0x0054C6C0 (`jmp` at 0x0054D952; __thiscall, RET 4, writes
// all of EAX) is mocked and logs ECX and the argument; its random result must come back as EAX unchanged. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054d930.cpp"

LAB_TEST(0x0054D930, 44, FUN_0054d930) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0054D930;
    lab::CallMocks cm;
    cm.mock(0x0054C6C0, (void*)&lab::MockU32<0x0054C6C0, uint32_t>::fn);
    cm.sites({0x0054D952});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0x6E, objA);
        lab::putp(objA, 8, objB);
        uint32_t f = lab::get32(objB, 0x3C);
        f = c.rng.coin() ? (f | 0x800u) : (f & ~0x800u);
        lab::put32(objB, 0x3C, f);
        const uint32_t r = c.rng.below(3);
        const uint32_t key = r == 0 ? 0x105u : r == 1 ? (0x100u + c.rng.below(8)) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_0054d930(self, nullptr, key); });
    }
}
