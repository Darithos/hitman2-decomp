// Differential test: CDisableFrmUpdBox_Init (0x00503090, thiscall, RET 8) against the original code. The setup 0x00503240 (thiscall, one stack argument, RET 4) is a NAKED mock at its call site
// 0x00503098 that, like the real callee, may return with EAX untouched / only AL written / all of EAX written: it logs ECX, its argument and the EAX it was entered with (which must be the
// second argument). EAX (the callee's result) and the byte this+0x7F are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CDisableFrmUpdBox_Init.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    switch (x & 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H3240(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0x00503240, self, a, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M3240() {                                              // __thiscall, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H3240
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00503090, 21, CDisableFrmUpdBox_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00503090;
    lab::CallMocks cm;
    cm.mock(0x00503240, (void*)&M3240);
    cm.sites({0x00503098});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t first = c.rng.u32();
        const uint32_t second = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, first, second); }, [&] { return h2::impl::CDisableFrmUpdBox_Init(self, nullptr, first, second); });
    }
}
