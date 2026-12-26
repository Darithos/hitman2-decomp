// Differential test: ZHitmanActionRetrieveSniper_CallBack (0x00527050) against the original code. this[+0x1C] (signed counter) and this[+0x18] (mode) are driven through their boundary
// values (counter <0, 0, 1, INT_MAX; mode 0, 1, others). The two direct callees (0x00527090 / 0x00527150: __thiscall, no stack argument, plain RET) and virtual slot 7 are NAKED EAX
// pass-through mocks that log ECX and their entry EAX and sometimes return without writing EAX, sometimes only AL, sometimes all of EAX: the original's `mov al,1` / `xor al,al`
// leave bits 8..31 as the callee left them, so the full EAX is compared and a missing EAX preload in the reimplementation shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionRetrieveSniper_CallBack.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M090() { __asm { push eax
                                        push ecx
                                        push 0x00527090
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M150() { __asm { push eax
                                        push ecx
                                        push 0x00527150
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M7() { __asm { push eax
                                      push ecx
                                      push 7
                                      call H0
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x00527050, 50, ZHitmanActionRetrieveSniper_CallBack) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00527050;
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    lab::CallMocks cm;
    cm.mock(0x00527090, (void*)&M090);
    cm.mock(0x00527150, (void*)&M150);
    cm.sites({0x00527066, 0x00527072});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t counters[] = {0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0u, 1u, 2u, 0x7FFFFFFFu};
    static const uint32_t modes[] = {0u, 1u, 2u, 0xFFFFFFFFu, 0x80000000u};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x1C, counters[c.rng.below(7)]);
        if (c.rng.below(6) == 0) lab::put32(self, 0x1C, c.rng.u32());
        lab::put32(self, 0x18, modes[c.rng.below(5)]);
        if (c.rng.below(6) == 0) lab::put32(self, 0x18, c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionRetrieveSniper_CallBack(self, nullptr); });
    }
}
