// Differential test: ZAllocMany_vf174 (0x00422490) against the original code, with a mock vtable on the stream object. The FULL EAX is compared.
//
// The original ends in `mov al,1`, so bits 8..31 of its result are what the last stream.vf4(this+0x5E, 4) call left in EAX. Slot 4 (RET 8) is a naked EAX pass-through mock: like the
// real stream methods it sometimes returns WITHOUT writing EAX (the caller's EAX comes back: for the 12th call that is the 11th call's result, for the 11th call this+0x28), sometimes
// writes only AL, sometimes a full EAX. The result is only right when the reimplementation preloads EAX like the original (naked thunk ZAllocMany_vf174_CallThisEax2).
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf174.cpp"

namespace {
uint32_t __cdecl H4(void* self, uint32_t eaxIn, const void* p, uint32_t n) {
    lab::rec(4, self, p, n);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M4() {               // __thiscall (ptr, count), RET 8: calls H4(ecx, eax, ptr, count) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H4
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00422490, 171, ZAllocMany_vf174) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00422490;
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x80], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZAllocMany_vf174(self, nullptr, stream); });
    }
}
