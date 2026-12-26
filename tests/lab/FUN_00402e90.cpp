// Differential test: FUN_00402e90 (0x00402E90) against the original code. TRUE REGISTER CONVENTION (ECX = this, EDX = print handler), no stack argument, plain RET. Writes the global print pointer
// 0x006A5850 (EDX, or 0x00402EE0 when EDX == 0), calls the print thunk 0x00402A40 (__cdecl, 1 argument at 0x00402EAC, 3 arguments at 0x00402ECB; the mock logs the format argument and, for the
// 3-argument format 0x00680B20, the two further arguments) and, for a non-null `this`, 0x00402C90 on [this] (__thiscall, no argument; mocked at 0x00402EBA). EAX = the last print result in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00402e90.cpp"

namespace {
uint32_t __cdecl k2e90_Print(uint32_t fmt, uint32_t a, uint32_t b) {
    if (fmt == 0x00680B20u) lab::rec(0x00402A40, nullptr, fmt, a, b);
    else lab::rec(0x00402A40, nullptr, fmt);
    return lab::ret32();
}
}

LAB_TEST(0x00402E90, 69, FUN_00402e90) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00402E90;
    lab::CallMocks cm;
    cm.mock(0x00402A40, (void*)&k2e90_Print);
    cm.mock(0x00402C90, (void*)&lab::MockU32<0x00402C90>::fn);
    cm.sites({0x00402EAC, 0x00402EBA, 0x00402ECB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.global(0x006A5850, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, obj);
        void* const th = (c.rng.below(4) == 0) ? nullptr : (void*)self;
        void* const handler = (c.rng.below(3) == 0) ? nullptr : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(th, handler); }, [&] { return h2::impl::FUN_00402e90(th, handler); });
    }
}
