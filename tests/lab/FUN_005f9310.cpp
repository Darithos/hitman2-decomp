// Differential test: FUN_005f9310 (0x005F9310) against the original code (__thiscall, no argument, plain RET). Callees, all mocked at their sites: 0x005F4400 (operator_delete, __cdecl, one
// argument; only when [this+8] != 0), 0x005F9550 (__thiscall, no stack argument, plain RET; it writes a random dword into [this+8] after the original's store of 0, so a store done in the wrong
// order shows in the post-state) and the tail jump 0x005F9340 (__thiscall, no stack argument, plain RET; random full EAX). EAX = the tail callee's result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9310.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x005F4400, nullptr, p); }
uint32_t __fastcall M9550(void* self, void*) {
    lab::rec(0x005F9550, self);
    lab::put32(self, 8, lab::ret32() & 0xFFu);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F9310, 41, FUN_005f9310) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F9310;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);
    cm.mock(0x005F9550, (void*)&M9550);
    cm.mock(0x005F9340, (void*)&lab::MockU32<0x005F9340>::fn);
    cm.sites({0x005F931B, 0x005F932C, 0x005F9334});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9310(self, nullptr); });
    }
}
