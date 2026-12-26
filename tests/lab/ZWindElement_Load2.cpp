// Differential test: ZWindElement_Load2 (0x004B1420) against the original code. Slot 58 of the object at this+0x72 (one stack argument = the address 0x00689E98, RET 4) is a NAKED EAX pass-through
// mock: it logs ECX, its entry EAX (= the vtable pointer) and the argument and sometimes returns without writing EAX / only AL / all of EAX. The full EAX is compared; the value stored at
// this+0x76 is in the post-state. The global at 0x00689E98 is only passed as an address (not declared).
#include "lab.h"
#include "../../src/game/ZWindElement_Load2.cpp"

namespace {
uint32_t __cdecl H1(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, ecxv, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M58() {                    // slot 58: __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 58
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B1420, 24, ZWindElement_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B1420;
    lab::MockVT vt;
    vt.set(58, (void*)&M58);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x72, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWindElement_Load2(self, 0u); });
    }
}
