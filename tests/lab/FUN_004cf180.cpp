// Differential test: FUN_004cf180 (0x004CF180, __thiscall, no stack argument, plain RET). Mocked: 0x00592AF0 (sites 4CF18A, 4CF198; __stdcall, one argument, no ECX: own mock) and
// 0x004CF790 (sites 4CF1B4, 4CF1C8, 4CF1DE; __thiscall, one stack argument, RET 4, full-EAX result). The mode word at +0x1F7 is driven through 0, 1, 2 and random values (EAX = v-1 on the default path).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cf180.cpp"

namespace {
uint32_t __stdcall s_f180_M592AF0(uint32_t a) {
    lab::rec(0x00592AF0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004CF180, 107, FUN_004cf180) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CF180;
    lab::CallMocks cm;
    cm.mock(0x00592AF0, (void*)&s_f180_M592AF0);
    cm.mock(0x004CF790, (void*)&lab::MockU32<0x004CF790, uint32_t>::fn);
    cm.sites({0x004CF18A, 0x004CF198, 0x004CF1B4, 0x004CF1C8, 0x004CF1DE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32() % 4u;
        lab::put32(self, 0x1F7, k == 0 ? 0u : k == 1 ? 1u : k == 2 ? 2u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cf180(self, nullptr); });
    }
}
