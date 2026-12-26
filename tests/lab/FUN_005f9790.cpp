// Differential test: FUN_005f9790 (0x005F9790, scalar deleting destructor) against the original code (__thiscall, one stack argument, RET 4; EAX = this in full). The body 0x005F97B0
// (__thiscall, no stack argument, plain RET) and the delete 0x005F4400 (__cdecl, one argument) are mocked; bit 0 of the flag argument is driven both ways (the original tests the low byte).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9790.cpp"

namespace {
uint32_t __cdecl MDelete(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F9790, 30, FUN_005f9790) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9790;
    lab::CallMocks cm;
    cm.mock(0x005F97B0, (void*)&lab::MockU32<0x005F97B0>::fn);          // __thiscall, plain RET
    cm.mock(0x005F4400, (void*)&MDelete);                               // __cdecl
    cm.sites({0x005F9793, 0x005F97A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005f9790(self, nullptr, flags); });
    }
}
