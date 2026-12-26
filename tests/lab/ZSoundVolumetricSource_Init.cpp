// Differential test: ZSoundVolumetricSource_Init (0x004A4640, `mov eax,[esp+8] ; push eax ; call 0x004A4650 ; ret 8`) against the original code. The callee 0x004A4650 is a NAKED EAX pass-through
// mock (__thiscall, one stack argument, RET 4 as read from its asm): it logs ECX, its argument and its entry EAX and, like the real function (`mov al,1`), sometimes returns without writing EAX,
// sometimes writes only AL, sometimes all of EAX. The full EAX is compared (a missing EAX preload shows in the log and in EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSoundVolumetricSource_Init.cpp"

namespace {
uint32_t __cdecl H(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, ecxv, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M() {                      // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0x004A4650
        call H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004A4640, 13, ZSoundVolumetricSource_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A4640;
    lab::CallMocks cm;
    cm.mock(0x004A4650, (void*)&M);
    cm.sites({0x004A4645});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZSoundVolumetricSource_Init(self, nullptr, a, b); });
    }
}
