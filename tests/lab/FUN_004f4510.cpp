// Differential test: FUN_004f4510 (0x004F4510, __thiscall with one stack argument, RET 4) against the original code. The argument object's slot 6 (mock, __thiscall with TWO stack arguments,
// RET 8: (this+0x72, 0x18)) is a naked EAX pass-through: it logs ECX, both arguments and its entry EAX (= this+0x72), and returns the entry EAX unchanged / with only AL replaced / a full random
// EAX. The full EAX is compared, so a missing preload (or a missing `mov al,1` merge) fails. The dword at this+8 (bit 0x40 cleared) is compared with the rest of the block.
#include "lab.h"
#include "../../src/engine/FUN_004f4510.cpp"

namespace {
uint32_t __cdecl H6(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(6, self, a[0], a[1], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M6() {               // __thiscall, two stack arguments (RET 8)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H6
        add  esp, 12
        ret  8
    }
}
} // namespace

LAB_TEST(0x004F4510, 26, FUN_004f4510) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F4510;
    lab::MockVT vt;
    vt.set(6, (void*)&M6);
    alignas(16) uint8_t self[0x100], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_004f4510(self, nullptr, obj); });
    }
}
