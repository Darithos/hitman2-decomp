// Differential test: ZWaypointBeacon_vf087 (0x0050FF70) against the original code. Lab v2.
//   cmp ax,[ecx+0x18] (LOW WORD of a1 only): equal -> call 0x0050FF90 (__thiscall, no args, mocked; site 0x0050FF7A) and EAX = 0;
//   different -> tail call `jmp 0x0043E7D0` (site 0x0050FF88; __stdcall, 2 args, mocked) whose result is the result (full EAX compared).
//   The equal case is also driven with differing HIGH words of a1 (they must not matter) and the different case with a1 differing only in a high word / only in one bit of the low word.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointBeacon_vf087.cpp"

namespace {
uint32_t __fastcall MockTail(void* s, void*, uint32_t a, uint32_t b) {      // __thiscall like the real ZGEOM_vf087: ECX = the caller's this, logged
    lab::rec(0x0043E7D0, s, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050FF70, 29, ZWaypointBeacon_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050FF70;
    lab::CallMocks cm;
    cm.mock(0x0050FF90, (void*)&lab::MockU32<0x0050FF90>::fn);
    cm.mock(0x0043E7D0, (void*)&MockTail);
    cm.sites({0x0050FF7A, 0x0050FF88});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t word = c.rng.u32() & 0xFFFFu;
        std::memcpy(self + 0x18, &word, 2);
        uint32_t a1 = c.rng.u32();
        switch (c.rng.u32() % 4) {
        case 0: a1 = (a1 & 0xFFFF0000u) | word; break;                  // equal low word, random high word
        case 1: a1 = word; break;                                       // exactly equal
        case 2: a1 = word ^ (1u << (c.rng.u32() & 15)); break;          // one bit of the low word differs
        default: break;                                                 // random
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZWaypointBeacon_vf087(self, nullptr, a1, a2); });
    }
}
