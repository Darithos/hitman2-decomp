// Differential test: CInvDetails_ClearTexts (0x005470E0) against the original code. 14 object pointers in `this` (8 at +0x20.., 6 at +0x40..), each receiving a virtual call through slot 149
// (0x254) with the argument 0x006A537C. The slot is a NAKED mock that logs ECX, the argument and its entry EAX and returns that EAX unchanged / with only AL replaced / random, so a
// reimplementation that does not enter the callee with the original's EAX (vtable pointer, resp. the previous result) fails; the full EAX of the last call is compared.
#include "lab.h"
#include "../../src/engine/CInvDetails_ClearTexts.cpp"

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
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M149() {         // __thiscall, one stack argument popped by the callee
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 149
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005470E0, 55, CInvDetails_ClearTexts) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005470E0;
    lab::MockVT vt;
    vt.set(149, (void*)&M149);
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t objs[14][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objs, sizeof objs);
        for (auto& o : objs) lab::putp(o, 0, vt.slot);
        for (int k = 0; k < 8; ++k) lab::putp(self, 0x20 + 4 * k, objs[c.rng.below(14)]);
        for (int k = 0; k < 6; ++k) lab::putp(self, 0x40 + 4 * k, objs[c.rng.below(14)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CInvDetails_ClearTexts(self, nullptr); });
    }
}
