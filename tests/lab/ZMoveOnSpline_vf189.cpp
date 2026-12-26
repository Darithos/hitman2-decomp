// Differential test: ZMoveOnSpline_vf189 (0x005931E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object = the ECX of 0x00424330 / 0x00424310).
// Direct calls mocked: 0x00424330 (returns the object `a`), 0x00424310 (1 arg, full random result; it sometimes flips the vtable of r). The object a has a mock vtable whose slot 170 is a NAKED mock
// that returns either its entry EAX unchanged (= a: the original then continues with r == a, so the reimplementation must preload EAX like the original) or a pointer to a second object block r;
// both a and r use the same vtable family (slots 12, 179 (3 args), 48 (1 arg), 170). `this` has slot 155 (3 args; it flips the vtables of a and r sometimes). The flip switches to a second table
// whose methods log other ids (+1000): the original reads r's vtable (EBP) after vf155 and keeps it across 0x00424310 for the 179 call, but reads r->0 afresh for vf48, and `this`' vtable at its call.
// owner (the stack argument) is zero in a third of the cases (then `this` is passed on).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf189.cpp"

namespace {
uint8_t* g_a = nullptr;
uint8_t* g_r = nullptr;
lab::MockVT* g_vtB = nullptr;
void flipAR() {
    lab::putp(g_a, 0, g_vtB->slot);
    lab::putp(g_r, 0, g_vtB->slot);
}
uint32_t __cdecl H170(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(170, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX: r == a
    return (uint32_t)(uintptr_t)g_r;
}
__declspec(naked) void M170() {                                    // __thiscall(ecx, 1 stack arg), RET 4: H170(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H170
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M155(void* self, void*, const void* r, uint32_t a, uint32_t b) {
    lab::rec(155, self, r, a, b);
    const uint32_t x = lab::ret32();
    if (x & 4) flipAR();
    return lab::ret32();
}
uint32_t __fastcall M424310(void* self, void*, const void* arg) {
    lab::rec(0x00424310, self, arg);
    const uint32_t x = lab::ret32();
    if (x & 4) flipAR();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005931E0, 140, ZMoveOnSpline_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005931E0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objR[0x40];
    g_a = objA; g_r = objR;
    lab::g_retPtrs.assign({(void*)objA});
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x005931F7, 0x0059323A, 0x00593260});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, vtA, vtB;
    selfVt.set(155, (void*)&M155);
    vtA.set(170, (void*)&M170);
    vtA.set(12, (void*)&lab::MockU32<12>::fn);
    vtA.set(179, (void*)&lab::MockU32<179, uint32_t, const void*, uint32_t>::fn);
    vtA.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtB.set(170, (void*)&M170);
    vtB.set(12, (void*)&lab::MockU32<1012>::fn);
    vtB.set(179, (void*)&lab::MockU32<1179, uint32_t, const void*, uint32_t>::fn);
    vtB.set(48, (void*)&lab::MockU32<1048, uint32_t>::fn);
    g_vtB = &vtB;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objR, sizeof objR);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objR, sizeof objR);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objR, 0, vtA.slot);
        const uint32_t ref = c.rng.u32();
        void* const owner = c.rng.below(3) == 0 ? nullptr : (void*)(uintptr_t)(c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, owner); }, [&] { return h2::impl::ZMoveOnSpline_vf189(self, nullptr, ref, owner); });
    }
    lab::g_retPtrs.clear();
    g_a = g_r = nullptr;
}
