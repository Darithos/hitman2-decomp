// Differential test: ZGATE_vf111 (0x0043A7B0) against the original code. Lab v2: the call 0x0043C870 (__thiscall, 1 stack arg) is mocked; it returns a random full EAX, which
// is the function's EAX. The string op: `rep movsd` x12 from src+0x19 to this+0x19. Cases: separate buffers, src == this, src overlapping this at every small distance in both
// directions (forward rep movsd smears the source when dst > src), unaligned buffers. The post-state compares the whole arena byte for byte.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_vf111.cpp"

LAB_TEST(0x0043A7B0, 32, ZGATE_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                   // RET 4
    const Fn original = (Fn)0x0043A7B0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x0043A7B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t arena[0x300];
    alignas(16) static uint8_t other[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(other, sizeof other);
    static const int deltas[] = {0, 1, 2, 3, 4, 5, 7, 8, 12, 16, 20, 24, 40, 44, 47, 48, 49, 0x19, 0x30, 0x50, 0x80};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, other, sizeof other);
        uint8_t* const self = arena + 0x100 + (c.rng.u32() & 3);                        // unaligned this as well
        uint8_t* src;
        switch (c.rng.u32() % 4) {
        case 0: src = other + (c.rng.u32() & 7); break;                                 // separate buffer
        case 1: src = self; break;                                                      // aliasing: src == this
        default: {
            int d = deltas[c.rng.u32() % (sizeof deltas / sizeof deltas[0])];
            if (c.rng.coin()) d = -d;
            src = self + d;                                                             // overlapping, either direction
            break;
        }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZGATE_vf111(self, nullptr, src); });
    }
}
