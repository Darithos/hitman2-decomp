// Differential test: FUN_005b8e00 (0x005B8E00, __thiscall, two arguments, RET 8) against the original code. A singly linked list (link at +8, values at +0xC / +0x10) of 0..6 nodes hangs off
// this+0x18; n runs from -2 to 8 (skip loop not entered, partly or fully run, ending early on a null link). Every remaining node calls a1.vf7(valueC, value10): a NAKED EAX pass-through
// mock (call [vtable+0x1C], two arguments, RET 8) that logs ECX, both arguments and its entry EAX (= the vtable pointer) and returns it unchanged / with only AL replaced / random.
// EAX is compared in full (loop counter on the early exits, else the last call's result).
#include "lab.h"
#include "../../src/engine/FUN_005b8e00.cpp"

namespace {
uint32_t __cdecl M7_H(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(7, self, a, b);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M7() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call M7_H
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005B8E00, 64, FUN_005b8e00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, int32_t);
    const Fn original = (Fn)0x005B8E00;
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x20];
    alignas(16) uint8_t nodes[6][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        int len = (int)c.rng.below(7);
        const int n = (int)c.rng.below(11) - 2;
        if (len == 0 && n > 0) len = 1;                         // a null head with n > 0 crashes in the original (unchecked dereference)
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::putp(nodes[k], 8, (k + 1 < len) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(self, 0x18, len ? (const void*)nodes[0] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, n); }, [&] { return h2::impl::FUN_005b8e00(self, nullptr, obj, n); });
    }
}
