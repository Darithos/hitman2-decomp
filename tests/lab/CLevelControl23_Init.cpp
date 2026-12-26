// Differential test: CLevelControl23_Init (0x004FB7A0, thiscall, RET 8). 0x00506220 (site 0x004FB7AE, two stack arguments, RET 8) and the six reads 0x005C1430 (sites 0x004FB7B5, 0x004FB7C2,
// 0x004FB7CF, 0x004FB7DC, 0x004FB7E9, 0x004FB7F6; __thiscall on the reader, no stack argument) are mocked and return random values; each read value is stored at its own field (post-state compare
// of the whole object) and the sixth is returned in EAX (compared in full). The byte this+0x27D is cleared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl23_Init.cpp"

LAB_TEST(0x004FB7A0, 109, CLevelControl23_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004FB7A0;
    lab::CallMocks cm;
    cm.mock(0x00506220, (void*)&lab::MockU32<0x00506220, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004FB7AE, 0x004FB7B5, 0x004FB7C2, 0x004FB7CF, 0x004FB7DC, 0x004FB7E9, 0x004FB7F6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t reader[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::CLevelControl23_Init(self, nullptr, a1, reader); });
    }
}
