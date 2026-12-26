// Differential test: ZWindElement_Init (0x004B1350) against the original code. Slot 16 of the object at this+0x6E (one stack argument, RET 4) is a NAKED EAX pass-through mock: it logs ECX, its
// entry EAX (= the vtable pointer) and its argument and sometimes returns without writing EAX / only AL / all of EAX. The full EAX is compared; this+0x72 and this+0x76 (cleared) are in the post-state.
#include "lab.h"
#include "../../src/engine/ZWindElement_Init.cpp"

namespace {
uint32_t __cdecl H1(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, ecxv, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M16() {                    // slot 16: __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 16
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B1350, 21, ZWindElement_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B1350;
    lab::MockVT vt;
    vt.set(16, (void*)&M16);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t owner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(owner, 0, vt.slot);
        lab::putp(self, 0x6E, owner);
        const uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZWindElement_Init(self, nullptr, a, b); });
    }
}
