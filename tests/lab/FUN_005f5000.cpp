// Differential test: FUN_005f5000 (0x005F5000, __thiscall, no stack argument, plain RET) against the original code. Five pointer fields (this+0x11F9 / 0x11FD / 0x1201 / 0x1205 / 0x4,
// unaligned dwords) are each null or non-null; every non-null one is freed through 0x005F4400 (__cdecl, one argument, 27 bytes; mocked at the five call sites 0x005F5011 .. 0x005F505A by a NAKED
// cdecl pass-through that logs the pointer and returns its entry EAX / entry EAX with only AL replaced / a random value: the last call's result is the function's EAX, so a missing EAX
// preload fails the test). EAX = 0 when this+4 is null, else that result. Post-state: the ten dwords and the byte at this+0x1209 are zeroed, the rest of the object is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f5000.cpp"

namespace {
uint32_t __cdecl k5000_H(uint32_t eaxIn, uint32_t a) {
    lab::rec(0x005F4400, nullptr, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void k5000_M() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          call k5000_H
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x005F5000, 161, FUN_005f5000) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005F5000;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&k5000_M);
    cm.sites({0x005F5011, 0x005F5024, 0x005F5037, 0x005F504A, 0x005F505A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t offs[5] = {0x11F9, 0x11FD, 0x1201, 0x1205, 0x4};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t mask = c.rng.below(32);                          // which of the five pointers are non-null (all 32 combinations)
        for (int k = 0; k < 5; ++k) {
            if (((mask >> k) & 1) == 0) lab::put32(self, offs[k], 0);
            else if (lab::get32(self, offs[k]) == 0) lab::put32(self, offs[k], 0x1000u + k);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_005f5000(self, nullptr); });
    }
}
