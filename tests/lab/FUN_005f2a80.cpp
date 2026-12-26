// Differential test: FUN_005f2a80 (0x005F2A80, __thiscall(out), RET 4). *out must be cleared; slot 23 (+0x5C, no stack argument, pops 0) of this is a naked EAX
// pass-through mock: it logs ECX and its ENTRY EAX (the original enters it with EAX = out) and returns the entry EAX, a partial (AL-only) write over it, 0 or a random
// dword; the full EAX (slot result bits 8..31 + setne AL) is compared.
#include "lab.h"
#include "../../src/engine/FUN_005f2a80.cpp"

namespace {
uint32_t g_out_5f2a80 = 0;
void __cdecl H23_5f2a80(void* ecxIn, uint32_t eaxIn) {
    lab::rec(23, ecxIn, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: g_out_5f2a80 = eaxIn; break;
        case 1: g_out_5f2a80 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_out_5f2a80 = (lab::ret32() & 1u) ? 0u : (lab::ret32() & 0xFFFFFF00u); break;   // 0, or bits only above AL (setne sees != 0)
        default: g_out_5f2a80 = lab::ret32(); break;
    }
}
__declspec(naked) void M23_5f2a80() {   // __thiscall, no stack argument, plain RET; EAX pass-through
    __asm {
        push eax
        push ecx
        call H23_5f2a80
        add  esp, 8
        mov  eax, dword ptr [g_out_5f2a80]
        ret
    }
}
} // namespace

LAB_TEST(0x005F2A80, 23, FUN_005f2a80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005F2A80;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t outb[0x10];
    lab::MockVT vt;
    vt.set(23, (void*)&M23_5f2a80);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        lab::putp(self, 0, vt.slot);
        uint32_t* out = (uint32_t*)(outb + 4 * c.rng.below(3));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_005f2a80(self, nullptr, out); });
    }
}
