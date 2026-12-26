// Differential test: FUN_004cf1f0 (0x004CF1F0, __thiscall, no stack argument, plain RET, ends in `jmp 0x004CE610`). `this` has a mock vtable: slot 10 (no argument) returns a mock object, whose mock vtable has
// slot 23 (two stack arguments, RET 8). Direct mocks: 0x00592AF0 (sites 4CF223, 4CF231; __stdcall, one argument: own mock), 0x004CF790 (site 4CF23F; __thiscall, one stack argument, RET 4), and the
// tail jump 0x004CE610 (E9 site 4CF24D; __thiscall, no stack argument, plain RET; full-EAX result: EAX of the function = that result). The mode word at +0x1FB is driven through 0, 1, 2 and random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cf1f0.cpp"

namespace {
alignas(16) uint8_t g_obj[0x40];
uint32_t __fastcall stf_f1f0_S10(void* self, void*) {
    lab::rec(10, self);
    lab::ret32();
    return reinterpret_cast<uint32_t>(g_obj);
}
uint32_t __stdcall stf_f1f0_M592AF0(uint32_t a) {
    lab::rec(0x00592AF0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004CF1F0, 98, FUN_004cf1f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CF1F0;
    lab::CallMocks cm;
    cm.mock(0x00592AF0, (void*)&stf_f1f0_M592AF0);
    cm.mock(0x004CF790, (void*)&lab::MockU32<0x004CF790, uint32_t>::fn);
    cm.mock(0x004CE610, (void*)&lab::MockU32<0x004CE610>::fn);
    cm.sites({0x004CF223, 0x004CF231, 0x004CF23F, 0x004CF24D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    uint8_t* const obj = g_obj;
    lab::MockVT selfVt, objVt;
    selfVt.set(10, (void*)&stf_f1f0_S10);
    objVt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof g_obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof g_obj);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(obj, 0, objVt.slot);
        const uint32_t k = c.rng.u32() % 4u;
        lab::put32(self, 0x1FB, k == 0 ? 0u : k == 1 ? 1u : k == 2 ? 2u : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cf1f0(self, nullptr); });
    }
}
