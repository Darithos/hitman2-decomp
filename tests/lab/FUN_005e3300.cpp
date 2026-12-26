// Differential test: FUN_005e3300 (0x005E3300, scalar deleting destructor, __thiscall (this, flags), RET 4). The destructor body 0x005E3320 (a `jmp 0x005E1160` thunk: __thiscall, no stack argument;
// the mock logs ECX) and 0x005F4400 (operator delete, __cdecl; logs the argument) are mocked at their call sites; the flag bit 0 is driven both ways. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e3300.cpp"

namespace {
uint32_t __cdecl M5F4400(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E3300, 30, FUN_005e3300) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E3300;
    lab::CallMocks cm;
    cm.mock(0x005E3320, (void*)&lab::MockU32<0x005E3320>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E3303, 0x005E3310});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e3300(self, nullptr, flags); });
    }
}
