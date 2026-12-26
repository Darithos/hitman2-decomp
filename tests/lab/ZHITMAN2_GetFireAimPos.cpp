// Differential test: ZHITMAN2_GetFireAimPos (0x0051CC40, __thiscall, one stack argument = the out pointer, RET 4) against the original code.
// The out block (3 floats and room behind) receives the default (0, 120.0f, 0) before the callees run; the callees are mocked and write nothing, so the post-state shows the default stores. 0x00596BB0
// (__thiscall, no stack argument) returns 0 or non-zero; 0x005205B0 (RET 4, one argument = out) is a normal mock (the real callee writes EAX fully); 0x0051D9A0 (RET 8, arguments t and out) is a NAKED
// EAX pass-through that logs ECX, both arguments and the ENTRY EAX (= t) and returns that EAX / only AL replaced / random. The bytes this[+0x1090], this[+0x1091] are driven to 0 / non-zero. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_GetFireAimPos.cpp"

namespace {
uint32_t __cdecl H51D9A0(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M51D9A0() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push eax
                                           push ecx
                                           push 0x51D9A0
                                           call H51D9A0
                                           add  esp, 20
                                           ret  8 } }
} // namespace

LAB_TEST(0x0051CC40, 90, ZHITMAN2_GetFireAimPos) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0051CC40;
    lab::CallMocks cm;
    cm.mock(0x00596BB0, (void*)&lab::MockZ<0x00596BB0>::fn);
    cm.mock(0x005205B0, (void*)&lab::MockU32<0x005205B0, uint32_t>::fn);
    cm.mock(0x0051D9A0, (void*)&M51D9A0);
    cm.sites({0x0051CC76, 0x0051CC82, 0x0051CC90});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1200];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        if (c.rng.below(4) == 0) self[0x1090] = 0;
        else if (self[0x1090] == 0) self[0x1090] = 5;
        if (c.rng.below(3) == 0) self[0x1091] = 0;
        else if (self[0x1091] == 0) self[0x1091] = 3;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::ZHITMAN2_GetFireAimPos(self, nullptr, out); });
    }
}
