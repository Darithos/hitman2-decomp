// Differential test: ZGEOM_vf107 (0x0043CA60) against the original code. Lab v2 + global fixture (g_pSysInterface via lab::SysIf).
//   direct call 0x004246B0 (__thiscall on sys98, no args): logs ECX (the helper object at g_pSysInterface+0x98); returns r with AL = 0 / 1 (random) and JUNK in the upper bytes (the original
//   keeps the whole r in EAX at the vf9 call).
//   virtual calls (all mocks are NAKED pass-throughs that return either a random value or, about a third of the time, their ENTRY EAX unchanged, so the full-EAX comparison fails when a
//   preload thunk of the reimplementation loads the wrong EAX): `this` vtable slot 105 (5 args; EAX at the call = a3), slot 9 (no args; EAX = r), slot 104 (2 args; EAX = a3; only AL is
//   tested); the request object a1 (two blocks) vtable slot 159 (5 args; EAX = a2). Every argument is logged by value.
//   Two vtables for `this` (A / B: different mock functions, logged with different ids): M4246B0 and the vf9 / vf159 mocks sometimes flip this's vtable pointer, so a vtable read at the wrong
//   moment shows up (the original reads it AFTER 0x004246B0 for slots 105 / 9, and AGAIN after the vf159 call for slot 104).
//   this->0x4 (dword), this->0xC (pointer to a block whose unaligned dword at +0x23 is read). a4 is zero about half of the time; a3's low byte matters (AL of an untouched EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf107.cpp"

namespace {
uint8_t* g_self = nullptr;
void* g_vtA = nullptr;
void* g_vtB = nullptr;
void Churn() {                                                        // flip the vtable of `this` (the original reads it at specific moments)
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self, 0, (r & 4) ? g_vtA : g_vtB);
}
uint32_t __fastcall M4246B0(void* sys98, void*) {
    lab::rec(0x004246B0, sys98);
    Churn();
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t pick(uint32_t eaxIn) {                                       // a third of the time: EAX unchanged
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();
}
template <unsigned ID> uint32_t H9t(void* self, uint32_t eaxIn) {
    lab::rec(ID + 9, self);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return eaxIn;
    return (r % 3 == 1) ? 0u : lab::ret32();                          // zero / random
}
template <unsigned ID> uint32_t H104t(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(ID + 104, self, a1, a2);
    return pick(eaxIn);
}
template <unsigned ID> uint32_t H105t(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(ID + 105, self, a1, a2, a3, a4, a5);
    return pick(eaxIn);
}
uint32_t __cdecl H9A(void* s, uint32_t e) { return H9t<0>(s, e); }
uint32_t __cdecl H9B(void* s, uint32_t e) { return H9t<1000>(s, e); }
uint32_t __cdecl H104A(void* s, uint32_t e, uint32_t a, uint32_t b) { return H104t<0>(s, e, a, b); }
uint32_t __cdecl H104B(void* s, uint32_t e, uint32_t a, uint32_t b) { return H104t<1000>(s, e, a, b); }
uint32_t __cdecl H105A(void* s, uint32_t e, uint32_t a, uint32_t b, uint32_t d, uint32_t f, uint32_t g) { return H105t<0>(s, e, a, b, d, f, g); }
uint32_t __cdecl H105B(void* s, uint32_t e, uint32_t a, uint32_t b, uint32_t d, uint32_t f, uint32_t g) { return H105t<1000>(s, e, a, b, d, f, g); }
uint32_t __cdecl H159(void* req, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(159, req, a1, a2, a3, a4, a5);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 4 == 0) return 0u;                                        // no object: the early exit
    return (r % 4 == 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void S9() {                                        // __thiscall, no args
    __asm {
        push eax
        push ecx
        call H9A
        add  esp, 8
        ret
    }
}
__declspec(naked) void S9b() {                                        // __thiscall, no args
    __asm {
        push eax
        push ecx
        call H9B
        add  esp, 8
        ret
    }
}
__declspec(naked) void S104() {                                      // __thiscall, 2 stack args, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H104A
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void S104b() {                                      // __thiscall, 2 stack args, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H104B
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void S105() {                                      // __thiscall, 5 stack args, RET 0x14
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H105A
        add  esp, 28
        ret  20
    }
}
__declspec(naked) void S105b() {                                      // __thiscall, 5 stack args, RET 0x14
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H105B
        add  esp, 28
        ret  20
    }
}
__declspec(naked) void S159() {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H159
        add  esp, 28
        ret  20
    }
}
}

LAB_TEST(0x0043CA60, 155, ZGEOM_vf107) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x14
    const Fn original = (Fn)0x0043CA60;
    lab::CallMocks cm;
    cm.mock(0x004246B0, (void*)&M4246B0);
    cm.sites({0x0043CA6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT tvt, tvt2, avt;
    tvt.set(9, (void*)&S9);
    tvt.set(104, (void*)&S104);
    tvt.set(105, (void*)&S105);
    tvt2.set(9, (void*)&S9b);
    tvt2.set(104, (void*)&S104b);
    tvt2.set(105, (void*)&S105b);
    g_vtA = tvt.slot;
    g_vtB = tvt2.slot;
    avt.set(159, (void*)&S159);
    alignas(16) uint8_t self[0x40], B[0x40], A[2][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(B, sizeof B);
    for (auto& a : A) sc.add(a, sizeof a);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, B, sizeof B);
        for (auto& a : A) { lab::fill(c.rng, a, sizeof a); lab::putp(a, 0, avt.slot); }
        sys.fill(c.rng);
        g_self = self;
        lab::putp(self, 0, c.rng.coin() ? tvt.slot : tvt2.slot);
        lab::putp(self, 0xC, B);
        const uint32_t a1 = lab::u32Of(static_cast<void*>(A[c.rng.u32() & 1]));
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a5 = c.rng.u32();
        const uint32_t a4 = c.rng.coin() ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::ZGEOM_vf107(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
