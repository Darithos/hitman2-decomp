// Differential test: ZSoundAnimation_Save (0x004A7470). __thiscall, one stack argument (the stream), RET 4. Calls operator<<(word) 0x0042BD80 (site 0x004A7485) and operator<<(dword) 0x0042BDC0
// (sites 0x004A7490, 0x004A749B, 0x004A74A9): ECX = stream, one stack argument each, RET 4. Mocks return random 32-bit values; EAX = (result of the last call & ~0xFF) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundAnimation_Save.cpp"

LAB_TEST(0x004A7470, 69, ZSoundAnimation_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A7470;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004A7485, 0x004A7490, 0x004A749B, 0x004A74A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::ZSoundAnimation_Save(self, nullptr, stream); });
    }
}
