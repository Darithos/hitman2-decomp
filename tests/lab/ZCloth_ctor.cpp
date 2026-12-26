// Differential test: ZCloth_ctor (0x00435CC0) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, RET 12 = 3 stack dwords) is mocked;
// it logs `this`, the three arguments (order and values) and the vtable dword as it is at the call, then scribbles over the vtable dword (the real base constructor
// writes its own vtable there), so the log shows that no store comes BEFORE the call and the post-state that the store comes AFTER it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCloth_ctor.cpp"

namespace {
uint32_t __fastcall ZCloth_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0));                            // the vtable dword as it is AT the call (no store before it)
    lab::put32(self, 0, lab::ret32());                                        // the real base constructor writes its own vtable
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();                                                      // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x00435CC0, 37, ZCloth_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x00435CC0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&ZCloth_ctor_BaseMock);
    cm.sites({0x00435CD4});                                                   // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                         // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZCloth_ctor(self, nullptr, a1, a2, a3); });
    }
}
