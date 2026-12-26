// Differential test: FUN_00429fa0 (0x00429FA0) against the original code (__thiscall, 1 stack argument, RET 4).
// Slot 4 of this (pops 1 dword) is a __fastcall mock that logs ECX and the argument and, on half of the calls, writes a new index into [obj+0x6C]
// (it receives obj, so the real method can; this shows that the index is read AFTER the call). The direct callee 0x005C1C00 (__thiscall, RET 4,
// reads ECX first) is mocked at its site 0x00429FBB: logs ECX (= [this+0x2D]) and the entry address, returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429fa0.cpp"

namespace {
void __fastcall t00429fa0_V4(void* self, void*, uint32_t obj) {
    lab::rec(0xB0000004u, self, obj);
    if (lab::ret32() & 1) lab::put32((void*)(uintptr_t)obj, 0x6C, lab::ret32());
}
} // namespace

LAB_TEST(0x00429FA0, 44, FUN_00429fa0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00429FA0;
    lab::CallMocks cm;
    cm.mock(0x005C1C00, (void*)&lab::MockU32<0x005C1C00, uint32_t>::fn);
    cm.sites({0x00429FBB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&t00429fa0_V4);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_00429fa0(self, nullptr, obj); });
    }
}
