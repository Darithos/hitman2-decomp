// Differential test: CLevelControl63_Init (0x00501480, thiscall, RET 8) against the original code. The base Init 0x00506220 (thiscall, two stack arguments, RET 8) and the three reads of
// 0x005C1430 (thiscall on the reader, no stack argument, plain RET; sites 0x00501495 / 0x005014A2 / 0x005014AF) are mocked; each logs ECX and the arguments and returns a random full EAX. The
// three stored dwords (this+0x275 / 0x279 / 0x27D) and EAX (the third result) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl63_Init.cpp"

LAB_TEST(0x00501480, 63, CLevelControl63_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00501480;
    lab::CallMocks cm;
    cm.mock(0x00506220, (void*)&lab::MockU32<0x00506220, void*, void*>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x0050148E, 0x00501495, 0x005014A2, 0x005014AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t box[0x20];
    alignas(16) uint8_t reader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        lab::fill(c.rng, reader, sizeof reader);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, box, reader); }, [&] { return h2::impl::CLevelControl63_Init(self, nullptr, box, reader); });
    }
}
