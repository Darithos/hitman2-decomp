// Differential test: FUN_004f4530 (0x004F4530, __thiscall, no stack argument, plain RET) against the original code. Slot 33 of the object's own vtable (stored vtable 0x00654B50; mock, __thiscall
// with ONE stack argument, RET 4: this+0x72) is a naked EAX pass-through: it logs ECX, the argument and its entry EAX (= the vtable pointer, `mov eax,[ecx]`), and returns the entry EAX unchanged
// / with only AL replaced / a full random EAX. The full EAX is compared, so a missing preload fails.
#include "lab.h"
#include "../../src/engine/FUN_004f4530.cpp"

namespace {
uint32_t __cdecl H33(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(33, self, a[0], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M33() {              // __thiscall, one stack argument (RET 4)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H33
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F4530, 13, FUN_004f4530) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F4530;
    lab::MockVT vt;
    vt.set(33, (void*)&M33);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004f4530(self, nullptr); });
    }
}
