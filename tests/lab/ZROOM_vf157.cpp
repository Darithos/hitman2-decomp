// Differential test: ZROOM_vf157 (0x0044EFE0) against the original code. Global fixture: g_pSysInterface (sysif.h; only +0x98, the engine object, is read: it is ECX of the mocked 0x00424300).
// obj (arg 1) -> +0x54 = P (or null) -> +0xC = Q -> +0x23 (unaligned dword) is 0x200015 or not. Mocked: 0x00440290 (RET 8; it may rewrite obj+0x54 and this's vtable pointer: both are read
// AFTER the call, the vtable pointer even before the next call (EBX)), 0x00424300 (RET 4; it may change this's vtable pointer: the original keeps the one read before) and this's slot
// 0x338 = index 206 (RET 4; a naked mock that sometimes returns its entry EAX unchanged / only AL: the original's EAX there is the 0x00424300 result, so the full-EAX compare proves the
// preload). Two vtables (A/B) whose slot 206 logs different ids detect a vtable pointer re-read.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZROOM_vf157.cpp"

namespace {
struct Chaos {
    uint8_t* self = nullptr;
    uint8_t* obj = nullptr;
    lab::MockVT* vtA = nullptr;
    lab::MockVT* vtB = nullptr;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtA->slot) ? (void*)vtB->slot : (void*)vtA->slot);
        if (r & 2) lab::put32(obj, 0x54, 0);
    }
} g_ch;

uint32_t __fastcall M440290(void* self, void*, void* a, uint32_t b) {
    lab::rec(0x440290, self, a, b);
    const uint32_t r = lab::ret32();
    g_ch.apply(r & (r >> 4));
    return lab::ret32();
}
uint32_t __fastcall M424300(void* self, void*, void* a) {
    lab::rec(0x424300, self, a);
    g_ch.apply(lab::ret32() & lab::ret32() & 1u);                                // only the vtable swap
    return lab::ret32();
}
uint32_t __cdecl H206(void* self, uint32_t eaxIn, uint32_t arg, uint32_t id) {
    lab::rec(id, self, arg, eaxIn);                                              // eaxIn = the 0x00424300 result in the original
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                    // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);           // only AL written
        default: return lab::ret32();
    }
}
uint32_t __cdecl H206A(void* self, uint32_t eaxIn, uint32_t arg) { return H206(self, eaxIn, arg, 206); }
uint32_t __cdecl H206B(void* self, uint32_t eaxIn, uint32_t arg) { return H206(self, eaxIn, arg, 0x206); }
__declspec(naked) void M206A() {                                                 // __thiscall(ecx), 1 stack arg, RET 4: H206A(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H206A
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M206B() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H206B
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0044EFE0, 74, ZROOM_vf157) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);                  // EAX = 0 / obj->+0x54 / the slot-206 result
    const Fn original = (Fn)0x0044EFE0;
    lab::CallMocks cm;
    cm.mock(0x00440290, (void*)&M440290);
    cm.mock(0x00424300, (void*)&M424300);
    cm.sites({0x0044EFEE, 0x0044F016});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(0x338 / 4, (void*)&M206A);
    vtB.set(0x338 / 4, (void*)&M206B);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x80];
    alignas(16) uint8_t P[0x40];
    alignas(16) uint8_t Q[0x60];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    sys.declare(sc);
    g_ch.self = self; g_ch.obj = obj; g_ch.vtA = &vtA; g_ch.vtB = &vtB;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        sys.fill(c.rng);
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtA.slot : (void*)vtB.slot);
        lab::putp(obj, 0x54, (c.rng.below(5) == 0) ? nullptr : (void*)P);
        lab::putp(P, 0x0C, Q);
        if (c.rng.below(3) != 0) lab::put32(Q, 0x23, 0x00200015u);               // the type id (unaligned dword); else random
        else if (c.rng.below(2) == 0) lab::put32(Q, 0x23, 0x00200014u);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, arg); }, [&] { return h2::impl::ZROOM_vf157(self, nullptr, obj, arg); });
    }
}
