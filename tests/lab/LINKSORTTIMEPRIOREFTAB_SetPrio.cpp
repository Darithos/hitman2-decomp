// Differential test: LINKSORTTIMEPRIOREFTAB_SetPrio (0x005AFB80): `t = [pRef + [this+0x18]*4 - 0x10]; return this->vf34(pRef, t, prio)`. Slot 34 (0x88) is mocked with the THREE stack arguments the
// real target (0x005AFB10) pops (RET 0xC): the log shows ECX (= this), pRef, t and prio, so the argument order and the element dword that is read (-0x10, not -0xC) are compared; the random
// full EAX result is compared. Slot 34 is a NAKED EAX pass-through that logs its ENTRY EAX (= pRef, the original's EAX at the call: callee-EAX rule) and half the time returns it unchanged or
// with only AL replaced (a subclass slot that writes no EAX): the source's preload thunk is proven by the log and the full-EAX compare. The element size is driven over 3..16 dwords inside a test block.
#include "lab.h"
#include "../../src/engine/LINKSORTTIMEPRIOREFTAB_SetPrio.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H34(void* self, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(34, self, a, b, c);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M34() {                  // __thiscall, three stack arguments, RET 0xC: NAKED EAX pass-through (logs its entry EAX = pRef)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H34
        add  esp, 20
        ret  0xC
    }
}
} // namespace

LAB_TEST(0x005AFB80, 31, LINKSORTTIMEPRIOREFTAB_SetPrio) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005AFB80;
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t elem[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(elem, sizeof elem);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, elem, sizeof elem);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x18, 3 + c.rng.below(14));
        const uint32_t ref = (uint32_t)(uintptr_t)(elem + 0x10 + 4 * c.rng.below(4));
        const uint32_t prio = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, prio); }, [&] { return h2::impl::LINKSORTTIMEPRIOREFTAB_SetPrio(self, nullptr, ref, prio); });
    }
}
