// Differential test: FUN_004127b0 (0x004127B0) against the original: scalar deleting destructor (__thiscall, one argument, RET 4): call 0x004127D0 (thiscall, no stack argument; mocked at
// its call site 0x004127B3, logs ECX), then when flags & 1 call the game's free 0x004029D0 (__cdecl, one argument, caller cleans up; mocked at 0x004127C0), EAX = this always.
// `flags` is random (bit 0 and the upper bits vary), so a wrong bit test or a wrong receiver shows in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004127b0.cpp"

namespace {
uint32_t __cdecl FreeMock(void* p) { lab::rec(0x004029D0u, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x004127B0, 30, FUN_004127b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004127B0;
    lab::CallMocks cm;
    cm.mock(0x004127D0, (void*)&lab::MockU32<0x004127D0>::fn);
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.sites({0x004127B3, 0x004127C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_004127b0(self, nullptr, flags); });
    }
}
