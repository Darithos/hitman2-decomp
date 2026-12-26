// Differential test: ZTARGET_SetMatPosGeom (0x0046FB50, __thiscall, three stack arguments, RET 0xC) against the original code. The helper 0x0046FB70 (__thiscall, TWO stack arguments, RET 8,
// reads ECX) is mocked by a NAKED pass-through that logs ECX, both arguments and its entry EAX (= the second argument, preloaded by the original: `mov eax,[esp+8]`), and sometimes returns
// WITHOUT writing EAX, sometimes only AL, sometimes all of EAX. The result is returned in EAX unchanged (full compare); [this+0x39] = a3 after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTARGET_SetMatPosGeom.cpp"

namespace {
uint32_t __cdecl H2(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0x0046FB70, self, a, b, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M46FB70() {              // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H2
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0046FB50, 31, ZTARGET_SetMatPosGeom) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046FB50;
    lab::CallMocks cm;
    cm.mock(0x0046FB70, (void*)&M46FB70);
    cm.sites({0x0046FB5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZTARGET_SetMatPosGeom(self, nullptr, a1, a2, a3); });
    }
}
