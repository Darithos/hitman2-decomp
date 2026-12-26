// Differential test: FUN_0040d8c0 (0x0040D8C0) against the original code. thiscall + one stack argument (RET 4); EAX = this. Lab v2: both direct calls are mocked at their call sites:
//   0x0040D8E0 (__thiscall, no stack arguments, plain RET: mock = MockU32<..> which logs ECX) and 0x004029D0 (__cdecl, one stack argument, caller pops: a __cdecl mock that logs the pointer).
// The flags argument is random, so bit 0 (free or not) is driven both ways; the log shows whether the free call happened and with which pointer.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040d8c0.cpp"

namespace {
static uint32_t __cdecl M4029D0(void* p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x0040D8C0, 30, FUN_0040d8c0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040D8C0;
    lab::CallMocks cm;
    cm.mock(0x0040D8E0, (void*)&lab::MockU32<0x0040D8E0>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0040D8C3, 0x0040D8D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, flags); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0040d8c0(self, nullptr, flags); });
    }
}
