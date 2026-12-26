// Differential test: FUN_004cf740 (0x004CF740, __thiscall, arg, RET 4) against the original code. Direct callees 0x004CF2F0 (check, RET 4) and 0x004CF0D0 (plain RET) are naked
// pass-through mocks that log the entry EAX and sometimes return without writing EAX / only AL / all of EAX; the this-vtable slot 10 (returns a pointer to a mock object) and the
// object's slot 18 are naked pass-throughs too (entry EAX logged), so every preload thunk is checked. The state dword at this+0x53 is driven to 0, 2, 4 and other values. EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cf740.cpp"

namespace {
alignas(16) uint8_t g_obj[0x40];
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    switch (x % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu);
        case 2: return x & 0xFFFFFF00u;
        default: return x;
    }
}
uint32_t __cdecl H2F0(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(0x4CF2F0, self, a, eaxIn); return Partial(eaxIn); }
uint32_t __cdecl H0D0(uint32_t eaxIn, void* self) { lab::rec(0x4CF0D0, self, eaxIn); return Partial(eaxIn); }
uint32_t __cdecl H10(uint32_t eaxIn, void* self) { lab::rec(10, self, eaxIn); return (uint32_t)(uintptr_t)g_obj; }
uint32_t __cdecl H18(uint32_t eaxIn, void* self) { lab::rec(18, self, eaxIn); return lab::ret32(); }
__declspec(naked) void M2F0() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        call H2F0
                                        add  esp, 12
                                        ret  4 } }
__declspec(naked) void M0D0() { __asm { push ecx
                                        push eax
                                        call H0D0
                                        add  esp, 8
                                        ret } }
__declspec(naked) void M10() { __asm { push ecx
                                       push eax
                                       call H10
                                       add  esp, 8
                                       ret } }
__declspec(naked) void M18() { __asm { push ecx
                                       push eax
                                       call H18
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x004CF740, 72, FUN_004cf740) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CF740;
    lab::CallMocks cm;
    cm.mock(0x004CF2F0, (void*)&M2F0);
    cm.mock(0x004CF0D0, (void*)&M0D0);
    cm.sites({0x004CF748, 0x004CF77D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, ovt;
    vt.set(10, (void*)&M10);
    ovt.set(18, (void*)&M18);
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_obj, sizeof g_obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::putp(self, 0, vt.slot);
        lab::putp(g_obj, 0, ovt.slot);
        static const uint32_t states[] = {0, 2, 4, 1, 3, 5, 0xFFFFFFFFu, 0x100};
        lab::put32(self, 0x53, c.rng.below(3) == 0 ? c.rng.u32() : states[c.rng.below(8)]);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004cf740(self, nullptr, a); });
    }
}
