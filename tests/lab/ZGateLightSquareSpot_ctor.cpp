// Differential test: ZGateLightSquareSpot_ctor (0x00443F20) against the original code. Lab v2: the base constructor 0x00443260 (__thiscall, RET 12 = 3 stack dwords) is mocked; it logs
// `this`, the three arguments (order and values) and the dword at +0 as it is AT the call (so a store BEFORE the call shows), then scribbles over +0 (and over bytes around it) like
// the real base constructor does, so the post-state shows that the vtable store comes AFTER the call, is exactly 4 bytes wide at +0, and nothing else is written. The mock returns a
// random EAX: the original ignores it and returns `this` (two different `this` objects, full 32-bit EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightSquareSpot_ctor.cpp"

namespace {
uint32_t __fastcall ZGateLightSquareSpot_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00443260, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x00));                  // the dword at +0 as it is AT the call (no store before it)
    lab::put32(self, 0x00, lab::ret32());                              // the real base constructor writes its own vtable pointer and fields
    lab::put32(self, 0x04, lab::ret32());
    lab::put32(self, 0x1C, lab::ret32());
    return lab::ret32();                                               // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x00443F20, 37, ZGateLightSquareSpot_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x00443F20;
    lab::CallMocks cm;
    cm.mock(0x00443260, (void*)&ZGateLightSquareSpot_ctor_BaseMock);
    cm.sites({0x00443F34});                                            // the `call 0x00443260` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZGateLightSquareSpot_ctor(self, nullptr, a1, a2, a3); });
    }
}
