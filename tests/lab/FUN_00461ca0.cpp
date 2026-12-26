// Differential test: FUN_00461ca0 (0x00461CA0, __thiscall, two stack arguments, RET 8) against the original code. Two callees are mocked: 0x00461CE0 (__thiscall, FOUR stack arguments,
// RET 0x10; result dead) and 0x00461D60 (__thiscall, THREE stack arguments, RET 0x0C; its result is returned). Both log ECX and every argument. The first mock overwrites this+0x24 and
// this+0x28 with random dwords (a real callee may), so a reimplementation that does not RE-READ them for the second call fails the call log. EAX = the second mock's full result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00461ca0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M461CE0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x00461CE0, self, a, b, c, d);
    lab::put32(g_self, 0x24, lab::ret32());
    lab::put32(g_self, 0x28, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00461CA0, 50, FUN_00461ca0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00461CA0;
    lab::CallMocks cm;
    cm.mock(0x00461CE0, (void*)&M461CE0);
    cm.mock(0x00461D60, (void*)&lab::MockU32<0x00461D60, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00461CB8, 0x00461CC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00461ca0(self, nullptr, a1, a2); });
    }
}
