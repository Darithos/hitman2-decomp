// Differential test: ZTreeGroup_vf193 (0x00456CD0) against the original code. Lab v2.
//   path 1: a1->0x64 == 0                -> EAX = 0, no call at all.
//   path 2: virtual call [vtable+0x2F8] (slot 190, mocked: scripted result, and it sometimes rewrites a1->0x64 so a missing re-read shows up), then the tail call
//           `jmp 0x005C7FB0` (E9 site 0x00456CEE; mocked __thiscall callee with 1 stack arg): ECX = the slot-190 result, argument = a1->0x64 AS RE-READ after the call.
//   The jump target's result is the function's result (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf193.cpp"

namespace {
uint8_t* g_arg = nullptr;
uint32_t __fastcall Slot190(void* self, void*) {
    lab::rec(190, self);
    const uint32_t r = lab::ret32();
    if (r & 2) lab::put32(g_arg, 0x64, lab::ret32());   // the virtual method changes the field the original re-reads afterwards
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00456CD0, 39, ZTreeGroup_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00456CD0;
    lab::MockVT vt;
    vt.set(190, (void*)&Slot190);
    lab::CallMocks cm;
    cm.mock(0x005C7FB0, (void*)&lab::MockU32<0x005C7FB0, uint32_t>::fn);
    cm.sites({0x00456CEE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t arg[0x80];
    g_arg = arg;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 0, vt.slot);
        if (c.rng.u32() & 1) lab::put32(arg, 0x64, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZTreeGroup_vf193(self, nullptr, arg); });
    }
}
