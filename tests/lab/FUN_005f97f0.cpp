// Differential test: FUN_005f97f0 (0x005F97F0, scalar deleting destructor) against the original code (__thiscall, one stack argument, RET 4; EAX = this in full). The body 0x005F9820
// (__thiscall, no stack argument, plain RET; it tail-jumps into 0x005F97B0 in the game) and the delete 0x005F4400 (__cdecl, one argument) are mocked; bit 0 of the flag is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f97f0.cpp"

namespace {
uint32_t __cdecl MDelete(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F97F0, 30, FUN_005f97f0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F97F0;
    lab::CallMocks cm;
    cm.mock(0x005F9820, (void*)&lab::MockU32<0x005F9820>::fn);          // __thiscall, plain RET
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005F97F3, 0x005F9800});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005f97f0(self, nullptr, flags); });
    }
}
