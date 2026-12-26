// Differential test: CLevelControl63_Command (0x005016E0, thiscall, two stack arguments, RET 8). The full EAX is compared (0 on every handled command, the 0x005063E0 result otherwise).
// 0x005063E0 is a NAKED mock that, like the real callee, sometimes returns its entry EAX (= a1) unchanged, sometimes writes only AX / AL. Direct mocks: 0x00501900 (no argument, plain RET), 0x00501AA0 (one argument).
// Objects: [this+0x293] (vtable slot 70, three arguments) and [this+0x6E] (slot 71, three arguments, the third is a pointer to a dword: the mock logs the pointed-to value, the original passes the
// address of its own argument slot). a2 points at a block (two dwords are read on the 0x28B command). Command ids: one of the six stored ids about 6 times in 7, else a random id.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CLevelControl63_Command.cpp"

namespace {
uint32_t g_eaxOut_5016e0 = 0;
void __cdecl H5063E0(void* ecxIn, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(0x005063E0, ecxIn, a1, a2, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: g_eaxOut_5016e0 = eaxIn; break;
        case 1: g_eaxOut_5016e0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_eaxOut_5016e0 = (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu); break;
        default: g_eaxOut_5016e0 = lab::ret32(); break;
    }
}
__declspec(naked) void M5063E0() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H5063E0
        add  esp, 16
        mov  eax, dword ptr [g_eaxOut_5016e0]
        ret  8
    }
}
uint32_t __fastcall M71(void* self, void*, uint32_t a, uint32_t b, const uint32_t* p) {
    lab::rec(71, self, a, b, *p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005016E0, 309, CLevelControl63_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005016E0;
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::MockVT avt, bvt;
    avt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    bvt.set(71, (void*)&M71);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(arg, sizeof arg);
    lab::CallMocks cm;
    cm.mock(0x00501900, (void*)&lab::MockU32<0x00501900>::fn);
    cm.mock(0x00501AA0, (void*)&lab::MockU32<0x00501AA0, uint32_t>::fn);
    cm.mock(0x005063E0, (void*)&M5063E0);
    cm.sites({0x0050170B, 0x00501723, 0x005017D3, 0x005017F9, 0x0050180C});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    static const uint32_t idOff[6] = {0x283, 0x285, 0x28B, 0x287, 0x291, 0x281};
    for (int i = 0; i < 14000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(objA, 0, avt.slot);
        lab::putp(objB, 0, bvt.slot);
        lab::putp(self, 0x293, objA);
        lab::putp(self, 0x6E, objB);
        // distinct ids (the original tests them in order: make the six words different so each branch is selected by its own id)
        for (int k = 0; k < 6; ++k) { self[idOff[k]] = (uint8_t)(0x10 + k * 3); self[idOff[k] + 1] = (uint8_t)(c.rng.u32() & 0x3F); }
        uint32_t a1 = c.rng.u32();
        const uint32_t pick = c.rng.below(7);
        if (pick < 6) {
            const uint16_t id = (uint16_t)(self[idOff[pick]] | (self[idOff[pick] + 1] << 8));
            a1 = (a1 & 0xFFFF0000u) | id;
        }
        if (c.rng.below(3) == 0) self[0x26F] = 0;
        void* const a2 = (c.rng.below(5) == 0) ? (void*)(uintptr_t)(c.rng.u32() | 1u) : (void*)arg;
        // a2 is only dereferenced on the 0x28B command: give those cases the block
        const uint16_t id28b = (uint16_t)(self[0x28B] | (self[0x28C] << 8));
        void* const a2use = ((uint16_t)a1 == id28b) ? (void*)arg : a2;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2use); }, [&] { return h2::impl::CLevelControl63_Command(self, nullptr, a1, a2use); });
    }
}
