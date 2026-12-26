// Differential test: FUN_00615250 (0x00615250) against the original code: `0x00615150(this, arg)` (__thiscall, RET 4, EAX at the call = arg), `0x006167E0(this)` (__thiscall, RET 0, EAX at the
// call = the first call's result), then `[this+0x2E] = 0`; EAX = the second call's result. Both callees are mocked by NAKED EAX pass-throughs that log ECX, their stack argument and their entry
// EAX and often return that EAX unchanged (the real callees may return without writing EAX), so a missing preload shows in the compare. The second mock also writes a random dword into
// this+0x2E, so the final clear must come after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00615250.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t ecx, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x00615150, (void*)ecx, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M1() {       // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H2(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(0x006167E0, (void*)ecx, eaxIn);
    const uint32_t junk = lab::ret32();
    memcpy((uint8_t*)ecx + 0x2E, &junk, 4);
    return Leak(eaxIn);
}
__declspec(naked) void M2() {       // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H2
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00615250, 31, FUN_00615250) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00615250;
    lab::CallMocks cm;
    cm.mock(0x00615150, (void*)&M1);
    cm.mock(0x006167E0, (void*)&M2);
    cm.sites({0x00615258, 0x0061525F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00615250(self, nullptr, arg); });
    }
}
