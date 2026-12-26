// Differential test: FUN_0051cbe0 (0x0051CBE0, __thiscall, no stack argument, plain RET) against the original code.
// The 12-byte local V is the output of 0x0051CC40 (direct, __thiscall, one stack argument = &V, RET 4: the mock logs ECX and writes three scripted dwords through the pointer) and the argument of slot 36
// (`call [edx+0x90]`, one stack argument = &V, RET 4) and of slot 290 (`call [ebx+0x488]`, SIX stack arguments: &V, 0.1f, 0, 0, 0, -1; RET 0x18): both mocks log the three dwords BEHIND the pointer (the stack
// address differs between the runs), the other arguments and (slot 290, a NAKED EAX pass-through) the entry EAX, which the original sets to 0. Slot 290's result is the function's EAX, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0051cbe0.cpp"

namespace {
uint32_t __fastcall M51CC40(void* self, void*, uint32_t* out) {
    lab::rec(0x0051CC40, self);
    out[0] = lab::ret32();
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H36(void* self, uint32_t* v) {
    lab::rec(36, self, v[0], v[1], v[2]);
    return lab::ret32();
}
__declspec(naked) void M36() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       call H36
                                       add  esp, 8
                                       ret  4 } }
uint32_t __cdecl H290(void* self, uint32_t eaxIn, uint32_t* v, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    lab::rec(290, self, v[0], v[1], v[2], a2, a3, a4, a5, a6, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M290() { __asm { push dword ptr [esp + 24]
                                        push dword ptr [esp + 24]
                                        push dword ptr [esp + 24]
                                        push dword ptr [esp + 24]
                                        push dword ptr [esp + 24]
                                        push dword ptr [esp + 24]
                                        push eax
                                        push ecx
                                        call H290
                                        add  esp, 32
                                        ret  24 } }
} // namespace

LAB_TEST(0x0051CBE0, 88, FUN_0051cbe0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051CBE0;
    lab::MockVT vt;
    vt.set(36, (void*)&M36);
    vt.set(290, (void*)&M290);
    lab::CallMocks cm;
    cm.mock(0x0051CC40, (void*)&M51CC40);
    cm.sites({0x0051CBEE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051cbe0(self, nullptr); });
    }
}
