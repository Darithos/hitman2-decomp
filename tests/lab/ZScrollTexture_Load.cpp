// Differential test: ZScrollTexture_Load (0x004AD570, RET 4) against the original code. vf9 (no stack argument) and the direct callee 0x004AD460 (GetValues, __thiscall, one stack argument,
// RET 4) are NAKED mocks that, like real callees, sometimes return WITHOUT writing EAX, sometimes only AL, sometimes all of EAX; their entry EAX is logged (a missing preload in the
// reimplementation shows up in the call log: the vtable pointer for vf9, the vf9 result for GetValues). EAX = (GetValues result & 0xFFFFFF00) | 1 is compared in full; the post-state
// shows the cleared flag bit and the zeroed field at +0x96.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZScrollTexture_Load.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return PartialEax(eaxIn);
}
uint32_t __cdecl HGV(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(slot, self, a1, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      push 9
                                      call H9
                                      add  esp, 12
                                      ret } }
__declspec(naked) void MGV() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 0x004AD460
                                       call HGV
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x004AD570, 41, ZScrollTexture_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004AD570;
    lab::CallMocks cm;
    cm.mock(0x004AD460, (void*)&MGV);
    cm.sites({0x004AD58E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (i % 3 == 0) lab::put32(self, 8, lab::get32(self, 8) | 0x40u);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZScrollTexture_Load(self, nullptr, a1); });
    }
}
