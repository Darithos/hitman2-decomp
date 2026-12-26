// Differential test: FUN_005974a0 (0x005974A0, RET 8): `obj = [this+0x4F] ; return obj.vf129(0, a1, a2)` (`call [vt+0x204]`, three stack arguments popped by the callee).
// The slot is a NAKED mock that, like a real callee, sometimes returns WITHOUT writing EAX (its entry EAX is the object's vtable pointer: the original's `mov eax,[ecx]`), sometimes writes
// only AL, sometimes all of EAX; it logs ECX, the entry EAX and its three stack arguments and pops 12 bytes. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005974a0.cpp"

namespace {
uint32_t __cdecl H129_5974a0(void* ecxv, uint32_t eaxIn, uint32_t p0, uint32_t p1, uint32_t p2) {
    lab::rec(129, ecxv, p0, p1, p2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M129_5974a0() {          // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H129_5974a0
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x005974A0, 26, FUN_005974a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005974A0;
    lab::MockVT vt;
    vt.set(129, (void*)&M129_5974a0);
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vt.slot);
        lab::putp(obj[1], 0, vt.slot);
        lab::putp(self, 0x4F, obj[c.rng.u32() & 1]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005974a0(self, nullptr, a1, a2); });
    }
}
