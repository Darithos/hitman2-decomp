// Differential test: FUN_00563e70 (0x00563E70) against the original code. Mocks: the base call 0x0058A400 (__thiscall, one argument, RET 4; logs ECX and the argument), this's vtable
// entry +0x38 (index 14: a NAKED EAX pass-through, no stack argument, plain RET; logs ECX and its entry EAX = this's vtable pointer) and the stream's vtable entry 0 (a NAKED EAX
// pass-through with ONE stack argument popped by `ret 4`; logs ECX = the stream, the argument = the getter's result and its entry EAX = that same result). Both pass-throughs return
// their entry EAX unchanged / with only AL replaced / random, so a missing EAX preload in the reimplementation shows up in the full EAX or in the logged values.
// this and the stream are different blocks with different mock vtables.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00563e70.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H14(void* self, uint32_t eaxIn) {
    lab::rec(14, self);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M14() {                                    // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H14
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H0(void* self, uint32_t arg, uint32_t eaxIn) {
    lab::rec(0, self, arg);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M0() {                                     // __thiscall, one stack argument (RET 4)
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00563E70, 35, FUN_00563e70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00563E70;
    lab::CallMocks cm;
    cm.mock(0x0058A400, (void*)&lab::MockU32<0x0058A400, uint32_t>::fn);   // RET 4
    cm.sites({0x00563E7A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtThis, vtStream;
    vtThis.set(14, (void*)&M14);
    vtStream.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00563e70(self, nullptr, stream); });
    }
}
