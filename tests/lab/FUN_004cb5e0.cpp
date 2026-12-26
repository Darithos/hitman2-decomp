// Differential test: FUN_004cb5e0 (0x004CB5E0, __thiscall, RET 4). Stream writers mocked (all __thiscall on the stream, one stack argument, RET 4):
// 0x0042BDC0 (sites 4CB5F7, 4CB602, 4CB610, 4CB62C), 0x0042BF00 (site 4CB61E), 0x0042BD80 (site 4CB63A). EAX = (last result & ~0xFF) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cb5e0.cpp"

LAB_TEST(0x004CB5E0, 102, FUN_004cb5e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004CB5E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004CB5F7, 0x004CB602, 0x004CB610, 0x004CB61E, 0x004CB62C, 0x004CB63A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004cb5e0(self, nullptr, stream); });
    }
}
