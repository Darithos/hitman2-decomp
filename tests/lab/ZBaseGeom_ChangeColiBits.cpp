// Differential test: ZBaseGeom_ChangeColiBits (0x005BBF50) against the original (__thiscall, two stack arguments, RET 8). The recursive call (site 0x005BBF85) is mocked
// (mock = __fastcall(self, edx, a, b), pops 8, returns a random full EAX); the child chain this -> [+0x50] -> [+0x50] ... is built from three blocks.
//   LIMIT: the recursive callee never runs for real (its own correctness is this very test).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBaseGeom_ChangeColiBits.cpp"

LAB_TEST(0x005BBF50, 70, ZBaseGeom_ChangeColiBits) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005BBF50;
    alignas(16) uint8_t self[0x80], c1[0x80], c2[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(c1, sizeof c1);
    sc.add(c2, sizeof c2);
    lab::CallMocks cm;
    cm.mock(0x005BBF50, (void*)&lab::MockU32<0x005BBF50, uint32_t, uint32_t>::fn);
    cm.sites({0x005BBF85});
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, c1, sizeof c1);
        lab::fill(c.rng, c2, sizeof c2);
        uint32_t r = c.rng.u32();
        h2::wr<void*>(self, 0x50, (r & 1) ? nullptr : (void*)c1);
        h2::wr<void*>(c1, 0x50, (r & 2) ? nullptr : (void*)c2);
        h2::wr<void*>(c2, 0x50, nullptr);
        uint32_t setBits = c.rng.u32(), clearBits = c.rng.u32();
        if ((r & 12) == 0) setBits &= ~0xFFu;                      // low byte 0: no recursion
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, setBits, clearBits); }, [&] { return h2::impl::ZBaseGeom_ChangeColiBits(self, nullptr, setBits, clearBits); });
    }
}
