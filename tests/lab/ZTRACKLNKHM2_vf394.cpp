// Differential test: ZTRACKLNKHM2_vf394 (0x0050C430) against the original code. Lab v2:
//   * `this` has a mock vtable: slot 206 (+0x338, 1 arg: result e, sometimes with a zero low byte), slot 239 (+0x3BC, 1 arg: NAKED mock that, like the real 0x004709E0, sometimes
//     returns its ENTRY EAX unchanged - which is e in the original - and otherwise a full EAX whose AL is 0 / odd / random), slot 240 (+0x3C0, 1 arg, full random result)
//   * direct callees: 0x004DFA10 (cdecl allocator: zero about 1 time in 4) and 0x00526B20 (thiscall, 5 stack args, RET 20: random result)
// EAX (full) is compared. The slot-239 AL decides between "return it" and "create the record": both are driven for the leaky and the non-leaky return.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf394.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
lab::MockVT g_vt;

uint32_t __fastcall S206(void* self, void*, uint32_t a1) {
    lab::rec(206, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 4) ? (r & 0xFFFFFF00u) : r;
}
uint32_t __cdecl H239(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(239, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                              // returns without writing EAX (only AL of it is tested)
        case 1: return lab::ret32() & 0xFFFFFF00u;         // AL = 0
        case 2: return lab::ret32() | 1u;                  // AL != 0
        default: return lab::ret32();
    }
}
__declspec(naked) void M239() {                            // __thiscall, 1 stack arg, RET 4: H239(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H239
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 0x00010000u);
}
} // namespace

LAB_TEST(0x0050C430, 150, ZTRACKLNKHM2_vf394) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050C430;
    g_vt.set(206, (void*)&S206);
    g_vt.set(239, (void*)&M239);
    g_vt.set(240, (void*)&lab::MockU32<240, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00526B20, (void*)&lab::MockU32<0x00526B20, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050C46C, 0x0050C497});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::putp(g_self, 0, g_vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3); },
                  [&] { return h2::impl::ZTRACKLNKHM2_vf394(g_self, nullptr, a1, a2, a3); });
    }
}
