// Differential test: ZGEOM_vf106 (0x0043C930) against the original code. Lab v2 + global fixture (g_pSysInterface via lab::SysIf).
//   direct calls (lab::CallMocks): 0x00424310 (__thiscall, 1 arg: logs ECX = the helper object at g_pSysInterface+0x98 and the object pointer; random reference), 0x00424330 and
//   0x00424320 (same shape; each returns 0 a quarter of the time: the four zero tests), 0x005BBFA0 (__thiscall, RET 8: logs the object's field +8 and both arguments).
//   virtual calls through `this` are NAKED pass-through mocks that return a random value or, about a third of the time, their ENTRY EAX unchanged, so the full comparison fails when a
//   preload thunk loads the wrong EAX: slot 115 (1 arg; the original has the VTABLE POINTER in EAX there, and only AL is tested: one of the two vtables of `this` is 256-aligned so
//   that the pass-through gives AL == 0 and the other gives AL != 0), slot 105 (5 args; EAX = a1; the result is the new object, a full pointer: the pass-through returns a1, which is a
//   valid object, so the walk goes on with it). The mocks sometimes flip the vtable pointer of `this` between two vtables (different mock functions, different ids) because the original
//   re-reads it after slot 115.
//   object blocks O (vtable: slot 30 (2 args), 82, 83 (no args), 67 (4 args)): field +8 -> a block whose dword at +0x3C has bit 0x800000 set or clear. a2 / a3 are zero a quarter of the time each.
//   When a2 && a3 the original calls vf30 on the vf105 result BEFORE any null test, so slot 105 never returns null then (it would crash the original).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf106.cpp"

namespace {
struct World {
    uint8_t* self = nullptr;
    uint8_t* O[3] = {};
    void* vtA = nullptr;
    void* vtB = nullptr;
    bool needObj = false;                                             // a2 && a3: slot 105 must return an object
} g_w;

void Churn() {                                                        // flip the vtable of `this`
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_w.self, 0, (r & 4) ? g_w.vtA : g_w.vtB);
}
template <unsigned ID> uint32_t H115t(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(ID + 115, self, a1);
    Churn();
    const uint32_t r = lab::ret32();
    if (r % 4 == 0) return eaxIn;                                     // EAX unchanged
    return (r % 4 == 1) ? 0u : (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
template <unsigned ID> uint32_t H105t(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(ID + 105, self, a1, a2, a3, a4, a5);
    const uint32_t r = lab::ret32();
    bool valid = false;                                               // EAX unchanged is only offered when EAX is a valid object (the original's EAX = a1); a wrongly
    for (auto* o : g_w.O) valid |= (eaxIn == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)));   // preloaded EAX then yields another result instead of crashing
    if (r % 3 == 0 && valid) return eaxIn;                            // EAX unchanged (= a1 = a valid object)
    if (r % 8 == 1 && !g_w.needObj) return 0u;                        // no object
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.O[(r >> 4) % 3]));
}
uint32_t __cdecl H115A(void* s, uint32_t e, uint32_t a) { return H115t<0>(s, e, a); }
uint32_t __cdecl H115B(void* s, uint32_t e, uint32_t a) { return H115t<1000>(s, e, a); }
uint32_t __cdecl H105A(void* s, uint32_t e, uint32_t a, uint32_t b, uint32_t d, uint32_t f, uint32_t g) { return H105t<0>(s, e, a, b, d, f, g); }
uint32_t __cdecl H105B(void* s, uint32_t e, uint32_t a, uint32_t b, uint32_t d, uint32_t f, uint32_t g) { return H105t<1000>(s, e, a, b, d, f, g); }
__declspec(naked) void S115A() {                                      // __thiscall, 1 stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115A
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void S115B() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115B
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void S105A() {                                      // __thiscall, 5 stack args, RET 0x14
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
__declspec(naked) void S105B() {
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
template <uint32_t ADDR> uint32_t __fastcall MZ(void* helper, void*, uint32_t arg) {     // __thiscall, 1 arg: zero a quarter of the time
    lab::rec(ADDR, helper, arg);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 4u);
}
uint32_t __fastcall S30(void* o, void*, uint32_t a, uint32_t b) { lab::rec(30, o, a, b); return lab::ret32(); }
uint32_t __fastcall S82(void* o, void*) { lab::rec(82, o); return lab::ret32(); }
uint32_t __fastcall S83(void* o, void*) { lab::rec(83, o); return lab::ret32(); }
uint32_t __fastcall S67(void* o, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) { lab::rec(67, o, a, b, c2, d); return lab::ret32(); }
}

LAB_TEST(0x0043C930, 303, ZGEOM_vf106) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x1C
    const Fn original = (Fn)0x0043C930;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&MZ<0x00424330>);
    cm.mock(0x00424320, (void*)&MZ<0x00424320>);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043C993, 0x0043C9C8, 0x0043C9F3, 0x0043CA1A, 0x0043CA2D, 0x0043CA48});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(256) static lab::MockVT tvtA;                             // 256-aligned: the low byte of its address is 0
    static lab::MockVT tvtB;
    lab::MockVT ovt;
    tvtA.set(115, (void*)&S115A); tvtA.set(105, (void*)&S105A);
    tvtB.set(115, (void*)&S115B); tvtB.set(105, (void*)&S105B);
    if ((reinterpret_cast<uintptr_t>(tvtA.slot) & 0xFFu) != 0) c.fail("tvtA is not 256-aligned");
    if ((reinterpret_cast<uintptr_t>(tvtB.slot) & 0xFFu) == 0) c.fail("tvtB happens to be 256-aligned");
    ovt.set(30, (void*)&S30);
    ovt.set(82, (void*)&S82);
    ovt.set(83, (void*)&S83);
    ovt.set(67, (void*)&S67);
    alignas(16) uint8_t self[0x40], O[3][0x40], M[2][0x50];
    g_w.self = self;
    g_w.vtA = tvtA.slot;
    g_w.vtB = tvtB.slot;
    for (int k = 0; k < 3; ++k) g_w.O[k] = O[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : O) sc.add(o, sizeof o);
    for (auto& m : M) sc.add(m, sizeof m);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& m : M) {
            lab::fill(c.rng, m, sizeof m);
            lab::put32(m, 0x3C, c.rng.below(3) == 0 ? (lab::get32(m, 0x3C) | 0x00800000u) : (lab::get32(m, 0x3C) & ~0x00800000u));
        }
        for (auto& o : O) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, ovt.slot); lab::putp(o, 8, M[c.rng.u32() & 1]); }
        sys.fill(c.rng);
        lab::putp(self, 0, c.rng.coin() ? tvtA.slot : tvtB.slot);
        const uint32_t a1 = lab::u32Of(static_cast<void*>(O[c.rng.below(3)]));
        const uint32_t a2 = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        const uint32_t a3 = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        const uint32_t a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        g_w.needObj = (a2 != 0u && a3 != 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6, a7); },
                  [&] { return h2::impl::ZGEOM_vf106(self, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
}
