// Differential test: ZBoxPrimitive_vf134 (0x0044C110) against the original code. Lab v2: the direct call 0x0043BC30 is mocked; vtable slot 128 is a vtable mock.
//   The mock of 0x0043BC30 returns AL = 0 about half of the time with random upper EAX bits (the real callee always returns AL = 1), so the
//   `test al,al ; setnz al` step is checked on its own and the upper 24 bits of EAX must come through untouched.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf134.cpp"

namespace {
uint32_t __fastcall ZBoxPrimitive_vf134_Read(void* self, void*, uint32_t stream) {   // __thiscall, 1 stack arg (RET 4)
    lab::rec(0x0043BC30, self, stream);
    const uint32_t r = lab::ret32();
    uint32_t low = 0;                                                                  // AL == 0 half of the time
    if (!(r & 0x100u)) { low = (r >> 16) & 0xFFu; if (low == 0) low = 0x40u; }         // else any non-zero AL (even values, 0x80, ...)
    return (r & 0xFFFFFF00u) | low;
}
}

LAB_TEST(0x0044C110, 32, ZBoxPrimitive_vf134) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4
    const Fn original = (Fn)0x0044C110;
    lab::MockVT vt;
    vt.set(128, (void*)&lab::MockU32<128>::fn);                        // call [vtable+0x200], no stack args; result ignored by the caller (random full EAX)
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&ZBoxPrimitive_vf134_Read);
    cm.sites({0x0044C122});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];                                 // two different `this` objects
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::putp(self[0], 0, vt.slot);
        lab::putp(self[1], 0, vt.slot);
        void* const obj = self[c.rng.u32() & 1];
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); },
                  [&] { return h2::impl::ZBoxPrimitive_vf134(obj, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
