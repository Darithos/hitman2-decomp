// Differential test: ZPrimControlBase_AllocSprites (0x00614A60) against the original code. __thiscall, one stack argument (RET 4). The allocator call 0x005B07F0 (__thiscall,
// ECX = [this+8], two stack arguments, RET 8) is mocked at its site (0x00614A6D); it returns -1 about a third of the time, else a random offset.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPrimControlBase_AllocSprites.cpp"

namespace {
uint32_t __fastcall M5B07F0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B07F0, self, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : lab::ret32();
}
}

LAB_TEST(0x00614A60, 37, ZPrimControlBase_AllocSprites) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00614A60;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&M5B07F0);
    cm.sites({0x00614A6D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(self, 8, alloc);
        const uint32_t n = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::ZPrimControlBase_AllocSprites(self, nullptr, n); });
    }
}
