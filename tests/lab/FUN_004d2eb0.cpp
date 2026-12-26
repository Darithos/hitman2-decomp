// Differential test: FUN_004d2eb0 (0x004D2EB0, __thiscall, RET 4). Stream readers mocked (__thiscall on the stream, one stack argument = the destination pointer, RET 4; the mocks log the pointer):
// 0x0042BDA0 (sites 4D2EC7, 4D2ED2, 4D2EDD), 0x0042BDE0 (4D2EE8, 4D2EF3, 4D2F01), 0x0042BFA0 (4D2F0F). EAX = (last result & ~0xFF) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d2eb0.cpp"

LAB_TEST(0x004D2EB0, 107, FUN_004d2eb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D2EB0;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BFA0, (void*)&lab::MockU32<0x0042BFA0, uint32_t>::fn);
    cm.sites({0x004D2EC7, 0x004D2ED2, 0x004D2EDD, 0x004D2EE8, 0x004D2EF3, 0x004D2F01, 0x004D2F0F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d2eb0(self, nullptr, stream); });
    }
}
