// Differential test: FUN_005ecc50 (0x005ECC50): r = 0x005D4FD0(a1); [this+0x8031] = r; return [[0x00664420]].vf23(a2, r, a1, 0, 0).
//  * 0x005D4FD0 (__cdecl, one stack argument, plain RET: `push edi ; call ; add esp,4`) is mocked at its call site 0x005ECC59: it logs the argument and returns a random full EAX;
//  * 0x00664420 is an .rdata cell holding 0x006A8C60, the global that holds the object pointer: fixture `sc.globalPtr(0x006A8C60, obj, ...)`; the object's slot 23 (the real target
//    0x0040F3C0 pops five stack arguments, RET 0x14) is a NAKED pass-through mock with RET 0x14 that logs ECX, the entry EAX (the original enters with EAX = a2) and the five arguments,
//    and returns its ENTRY EAX unchanged a third of the time (a callee that writes no EAX), a partial EAX otherwise or a random one: the full EAX of the function is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ecc50.cpp"

namespace {
uint32_t __cdecl H23(void* ecxv, uint32_t eaxIn, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5) {
    lab::rec(23, ecxv, eaxIn, p1, p2, p3, p4, p5);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M23() {                  // __thiscall, five stack arguments popped by the callee (RET 0x14)
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H23
        add  esp, 28
        ret  20
    }
}
uint32_t __cdecl MAlloc(uint32_t a) {
    lab::rec(0x005D4FD0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005ECC50, 52, FUN_005ecc50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005ECC50;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&MAlloc);
    cm.sites({0x005ECC59});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(23, (void*)&M23);
    static uint8_t self[0x8100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C60, obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, 0x100);
        lab::fill(c.rng, self + 0x8000, 0x100);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005ecc50(self, nullptr, a1, a2); });
    }
}
