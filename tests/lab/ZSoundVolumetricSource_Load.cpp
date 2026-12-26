// Differential test: ZSoundVolumetricSource_Load (0x004A5190) against the original code. Slot 9 (no stack argument, plain RET) and the direct callee 0x004A4650 (__thiscall, one stack argument,
// RET 4) are NAKED EAX pass-through mocks: they log ECX and their entry EAX and, like real callees, sometimes return without writing EAX, sometimes write only AL, sometimes all of EAX. The
// result is (r2 & 0xFFFFFF00) | 1 and compared in full; the flag word at this+8 (bit 0x40 cleared) is in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundVolumetricSource_Load.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* ecxv, uint32_t eaxIn) {
    lab::rec(id, ecxv, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H1(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, ecxv, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M9() {                     // slot 9: __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        push 9
        call H0
        add  esp, 12
        ret
    }
}
__declspec(naked) void MCallee() {                // 0x004A4650: __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0x004A4650
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004A5190, 31, ZSoundVolumetricSource_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004A5190;
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    lab::CallMocks cm;
    cm.mock(0x004A4650, (void*)&MCallee);
    cm.sites({0x004A51A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSoundVolumetricSource_Load(self, nullptr, a); });
    }
}
