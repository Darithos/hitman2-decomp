// Differential test: FUN_005e6920 (0x005E6920, __thiscall(arg), RET 4). Two __stdcall-like 0x005E68B0 calls (sites 0x005E692E, 0x005E693A, two stack arguments, ECX not read), vf15(arg) on every
// element object of the pointer array at +0x42 (mock vtable, one argument), then 0x005E8970 (site 0x005E6979, __thiscall, two arguments, RET 8) whose result is the function's EAX: the mock is
// a NAKED pass-through that returns its entry EAX / AL-patched / random, so a missing EAX preload (the last loaded count) fails. The null-handler path is dead (see the source header).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6920.cpp"

namespace {
uint32_t __stdcall T5E6920Walk(uint32_t arr, uint32_t arg) {
    lab::rec(0x005E68B0, nullptr, arr, arg);
    return lab::ret32();
}
uint32_t __cdecl T5E6920H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0x005E8970, self, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T5E6920M() { __asm { push dword ptr [esp + 8]
                                            push dword ptr [esp + 8]
                                            push ecx
                                            push eax
                                            call T5E6920H
                                            add  esp, 16
                                            ret  8 } }
} // namespace

LAB_TEST(0x005E6920, 100, FUN_005e6920) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E6920;
    lab::CallMocks cm;
    cm.mock(0x005E68B0, (void*)&T5E6920Walk);
    cm.mock(0x005E8970, (void*)&T5E6920M);
    cm.sites({0x005E692E, 0x005E693A, 0x005E6979});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(15, (void*)&lab::MockU32<15, uint32_t>::fn);
    alignas(16) uint8_t self[0x98];
    alignas(16) uint8_t ptrs[5][4];
    alignas(16) uint8_t objs[4][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ptrs, sizeof ptrs);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ptrs, sizeof ptrs);
        lab::fill(c.rng, objs, sizeof objs);
        for (int k = 0; k < 4; ++k) lab::putp(objs[k], 0, vt.slot);
        for (int k = 0; k < 5; ++k) lab::putp(ptrs[k], 0, objs[c.rng.below(4)]);
        h2::wr<uint32_t>(self, 0x42, (uint32_t)(uintptr_t)ptrs);
        h2::wr<uint32_t>(self, 0x4a, c.rng.below(6));
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005e6920(self, nullptr, a); });
    }
}
