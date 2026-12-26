// Differential test: FUN_00412af0 (0x00412AF0) against the original: scalar deleting destructor (__thiscall, one argument, RET 4): call 0x00412B10 (thiscall, no stack argument; mocked at
// its call site 0x00412AF3, logs ECX), then when flags & 1 call the game's free 0x004029D0 (__cdecl, one argument, caller cleans up; mocked at 0x00412B00), EAX = this always.
// `flags` is random (bit 0 and the upper bits vary), so a wrong bit test or a wrong receiver shows in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00412af0.cpp"

namespace {
uint32_t __cdecl FreeMock(void* p) { lab::rec(0x004029D0u, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x00412AF0, 30, FUN_00412af0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00412AF0;
    lab::CallMocks cm;
    cm.mock(0x00412B10, (void*)&lab::MockU32<0x00412B10>::fn);
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.sites({0x00412AF3, 0x00412B00});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00412af0(self, nullptr, flags); });
    }
}
