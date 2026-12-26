// Differential test: FUN_0041ac70 (0x0041AC70) against the original code.
//   slot 50 of `this` (target 0x0041AC40 in both classes, __thiscall RET 4, 1 stack argument = the block pointer): mocked, scripted random result -> stored at [p-4].
//   0x0041ACA0 is a __stdcall function (RET 4, no ECX: its first instruction loads ECX from the stack): mocked at its call site with a __stdcall mock that logs the pointer.
//   EAX = p (the argument) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041ac70.cpp"

namespace {
uint32_t __stdcall M41ACA0(void* p) {
    lab::rec(0x0041ACA0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041AC70, 35, FUN_0041ac70) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041AC70;
    lab::CallMocks cm;
    cm.mock(0x0041ACA0, (void*)&M41ACA0);
    cm.sites({0x0041AC87});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(50, (void*)&lab::MockU32<50, void*>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t payload[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(payload, sizeof payload);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, payload, sizeof payload);
        lab::putp(self, 0, vt.slot);
        void* const p = payload + 0x20 + (c.rng.below(0x40) & ~3u);
        void* ro = nullptr; void* rm = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { ro = original(self, p); return (uint32_t)(uintptr_t)ro; }, [&] { rm = h2::impl::FUN_0041ac70(self, nullptr, p); return (uint32_t)(uintptr_t)rm; });
    }
}
