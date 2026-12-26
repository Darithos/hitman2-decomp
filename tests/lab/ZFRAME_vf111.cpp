// Differential test: ZFRAME_vf111 (0x004C0FC0) against the original code. Mocks: direct call 0x004B9680 (__thiscall, 1 stack arg; result ignored by the original), virtual slot 115
// of `other` (1 stack arg 0x200045; returns AL = 0 / 1 / 0x80 / 0xFF / random with random junk in bits 8..31: the function returns that FULL EAX on both paths). When AL != 0 the
// `rep movsd` x9 copies other+0x98 -> this+0x98 and the two dwords at +0xC0/+0xC4 follow. `other` is a separate block, the same object (this == other), or an object overlapping
// this at assorted distances (the copy then smears; the final two dwords are read after the block copy).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf111.cpp"

namespace {
uint32_t __fastcall Slot115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    static const uint8_t al[] = {0x00, 0x01, 0x80, 0xFF, 0x02};
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32() % 7;
    return (r & 0xFFFFFF00u) | (k < 5 ? al[k] : (r & 0xFF));
}
} // namespace

LAB_TEST(0x004C0FC0, 85, ZFRAME_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                    // RET 4
    const Fn original = (Fn)0x004C0FC0;
    lab::MockVT vt;
    vt.set(115, (void*)&Slot115);
    lab::CallMocks cm;
    cm.mock(0x004B9680, (void*)&lab::MockU32<0x004B9680, void*>::fn);
    cm.sites({0x004C0FC9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t arena[0x600];
    alignas(16) static uint8_t sep[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(sep, sizeof sep);
    static const int deltas[] = {4, 8, 0x10, 0x20, 0x30, 0x60, 0x90, 0x94, 0x98, 0x9C, 0xBC, 0xC0, 0xC4, 0xC8, 0xD0, 0x100};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, sep, sizeof sep);
        uint8_t* const self = arena + 0x180;
        uint8_t* other;
        switch (c.rng.u32() % 4) {
        case 0: other = sep; break;
        case 1: other = self; break;
        default: {
            int d = deltas[c.rng.u32() % (sizeof deltas / sizeof deltas[0])];
            if (c.rng.coin()) d = -d;
            if (c.rng.u32() % 5 == 0) d += 1 + (c.rng.u32() & 2);                       // unaligned overlap
            other = self + d;
            break;
        }
        }
        lab::putp(other, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZFRAME_vf111(self, nullptr, other); });
    }
}
