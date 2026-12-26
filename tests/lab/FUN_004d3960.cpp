// Differential test: FUN_004d3960 (0x004D3960, __thiscall, RET 8: a 16-bit id and an out pointer) against the original code. When the id equals the word at this+0x76 it reads
// [[g_pSysInterface+0x98]+0xAE0] (a mock object), calls slot 0 of that object with (0x006A537C, [this+0x72]) and stores the result through the out pointer; EAX = 0 on every path.
// Slot 0 is a NAKED pass-through mock (RET 8) that logs ECX, both arguments and the entry EAX and sometimes returns without writing EAX, sometimes only AL, sometimes all of EAX:
// the stored dword is compared, so a missing EAX preload in the reimplementation shows up. g_pSysInterface comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d3960.cpp"

namespace {
uint32_t __cdecl H0(uint32_t eaxIn, void* self, uint32_t a0, uint32_t a1) {
    lab::rec(0, self, a0, a1, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0() {             // __thiscall (a0, a1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H0
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004D3960, 55, FUN_004d3960) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t*);
    const Fn original = (Fn)0x004D3960;
    lab::SysIf sys;
    lab::MockVT ivt;
    ivt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x80], inner[0x40], outblk[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    sc.add(outblk, sizeof outblk);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::fill(c.rng, outblk, sizeof outblk);
        sys.fill(c.rng);
        lab::putp(inner, 0, ivt.slot);
        lab::putp(sys.engine, 0xAE0, inner);
        uint32_t id = c.rng.u32();
        if (c.rng.below(3) != 0) {                            // equal word (the compare is on the low 16 bits only: the high word is random)
            uint16_t w;
            memcpy(&w, self + 0x76, 2);
            id = (id & 0xFFFF0000u) | w;
        } else if (c.rng.below(2) == 0) {                     // differs in one bit of the low word
            uint16_t w;
            memcpy(&w, self + 0x76, 2);
            id = (id & 0xFFFF0000u) | (uint16_t)(w ^ (1u << c.rng.below(16)));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, (uint32_t*)outblk); }, [&] { return h2::impl::FUN_004d3960(self, nullptr, id, (uint32_t*)outblk); });
    }
}
