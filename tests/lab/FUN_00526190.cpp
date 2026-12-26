// Differential test: FUN_00526190 (0x00526190, __thiscall, no stack argument, plain RET) against the original code. 0x005261D0 (ECX = this) and 0x0051BB40 (ECX = this+0xC) are mocked direct callees
// (both plain RET; ECX logged); the virtual slot 375 of the object at this+0x10 (`call [eax+0x5DC]`, one argument 1, RET 4) is a NAKED EAX pass-through mock that logs ECX, the argument and the entry EAX
// (the vtable pointer) and sometimes returns without writing EAX / only AL. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00526190.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) { lab::rec(id, self, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M375() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 375
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
} // namespace

LAB_TEST(0x00526190, 31, FUN_00526190) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00526190;
    lab::CallMocks cm;
    cm.mock(0x005261D0, (void*)&lab::MockU32<0x005261D0>::fn);
    cm.mock(0x0051BB40, (void*)&lab::MockU32<0x0051BB40>::fn);
    cm.sites({0x00526193, 0x0052619B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(375, (void*)&M375);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(hm, 0, vt.slot);
        lab::putp(self, 0x10, hm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00526190(self, nullptr); });
    }
}
