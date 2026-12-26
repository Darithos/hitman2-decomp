// Differential test: ZEngineDataBase_SendPushPopCommand (0x00423420) against the original code. Lab v2 + global fixture (g_pSysInterface via lab::SysIf) + entry EAX + a PINNED STACK.
//   this->0x5C = list object L (two blocks, sometimes null). Its vtable pointer is re-read by the original before EVERY call, so the mocks sometimes flip it between two vtable
//   sets (A / B, logged with different ids). vf18(&cookie) fills the whole 12-byte cookie (the original's local); vf17(&cookie) logs it; vf20(&cookie) is a NAKED pass-through mock that
//   logs the cookie BY VALUE, rewrites it (cookie[0] = 0 ends the walk after a scripted number of calls, non-zero values of different shapes otherwise) and returns either a random EAX
//   or, about a third of the time, its ENTRY EAX unchanged. In the original that EAX is the ADDRESS OF THE COOKIE (entry ESP - 12): both sides are run through PinnedCall, which
//   switches ESP to the same fixed top, so the entry ESP is identical and the full EAX can be compared bit for bit (the reimplementation derives the address from
//   _AddressOfReturnAddress()). The entry EAX itself (EAX at the early exit L == 0) is random per case.
//   direct calls: 0x0040D7D0 (__thiscall, ECX = handle, plain RET: returns an element object or null), 0x00424330 (__thiscall, 1 arg: logs ECX = the helper object at
//   g_pSysInterface+0x98 and the reference; returns a "receiver" object or null).
//   element objects: field +0x48 (reference), +0x28 (zero / non-zero), vtable slot 20 (3 stack args: 0x40, the zero-extended byte, 0); receivers: vtable slot 88 (the full flag dword).
// The flag argument is a random dword (the low byte and the upper bytes are both observable: the original zero-extends BL for one call and pushes the whole EBX for the other).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_SendPushPopCommand.cpp"

namespace {
struct World {
    uint8_t* L[2] = {};
    uint8_t* E[3] = {};
    uint8_t* R[3] = {};
    void* vtA = nullptr;
    void* vtB = nullptr;
    int remaining = 0;
} g_w;

void Churn() {                                                       // flip the vtable of a list object (the original re-reads [edi] before every call)
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) {
        void* const vt = (r & 4) ? g_w.vtA : g_w.vtB;
        lab::putp(g_w.L[0], 0, vt);
        lab::putp(g_w.L[1], 0, vt);
    }
}
uint32_t NonZero() {
    const uint32_t v = lab::ret32();
    switch (v & 7) {
        case 0: return 0x00000100u;
        case 1: return 0x01000000u;
        case 2: return 0x00010000u;
        case 3: return 1u;
        default: return v | 0x80u;
    }
}
uint32_t __fastcall M40D7D0(void* handle, void*) {
    lab::rec(0x0040D7D0, handle);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.E[(r >> 4) % 3]));
}
uint32_t __fastcall M424330(void* helper, void*, uint32_t ref) {
    lab::rec(0x00424330, helper, ref);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.R[(r >> 4) % 3]));
}
template <unsigned ID> uint32_t __fastcall S18(void* l, void*, uint32_t* ck) {
    lab::rec(ID + 18, l);                                            // the cookie is not initialised yet: not logged
    for (int k = 0; k < 3; ++k) ck[k] = lab::ret32();
    Churn();
    return lab::ret32();
}
template <unsigned ID> uint32_t __fastcall S17(void* l, void*, uint32_t* ck) {
    lab::rec(ID + 17, l, ck[0], ck[1], ck[2]);
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    Churn();
    return lab::ret32();
}
template <unsigned ID> uint32_t __cdecl H20(void* l, uint32_t eaxIn, uint32_t* ck) {
    lab::rec(ID + 20, l, ck[0], ck[1], ck[2]);                       // the cookie as the previous call left it
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    ck[0] = (g_w.remaining > 0) ? NonZero() : 0u;
    if (g_w.remaining > 0) --g_w.remaining;
    Churn();
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();                      // a third of the time: EAX unchanged
}
uint32_t __cdecl H20A(void* l, uint32_t e, uint32_t* ck) { return H20<0>(l, e, ck); }
uint32_t __cdecl H20B(void* l, uint32_t e, uint32_t* ck) { return H20<100>(l, e, ck); }
__declspec(naked) void S20A() {                                      // __thiscall, 1 stack arg, RET 4; H20(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20A
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void S20B() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20B
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall S88(void* r, void*, uint32_t flag) {
    lab::rec(88, r, flag);
    Churn();
    return lab::ret32();
}
uint32_t __fastcall ES20(void* e, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(1020, e, a, b, d);
    Churn();
    return lab::ret32();
}
// ESP is switched to `top` for the call, so both sides are entered with the same ESP; ECX = ecxv, EDX = EAX = k (entry EAX for both conventions), one stack argument.
__declspec(naked) uint32_t __stdcall PinnedCall(uintptr_t fn, uintptr_t top, uint32_t ecxv, uint32_t k, uint32_t arg) {
    __asm {
        push esi
        push edi
        mov  esi, esp
        mov  edi, [esi + 12]            // fn
        mov  ecx, [esi + 20]            // ecxv
        mov  edx, [esi + 24]            // k
        mov  eax, [esi + 16]            // top
        mov  esp, eax
        push dword ptr [esi + 28]       // arg
        mov  eax, edx
        call edi
        mov  esp, esi
        pop  edi
        pop  esi
        ret  20
    }
}
}

LAB_TEST(0x00423420, 195, ZEngineDataBase_SendPushPopCommand) {
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00423462, 0x0042348B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, evt, rvt;
    vtA.set(17, (void*)&S17<0>);   vtA.set(18, (void*)&S18<0>);   vtA.set(20, (void*)&S20A);
    vtB.set(17, (void*)&S17<100>); vtB.set(18, (void*)&S18<100>); vtB.set(20, (void*)&S20B);
    evt.set(20, (void*)&ES20);
    rvt.set(88, (void*)&S88);
    g_w.vtA = vtA.slot;
    g_w.vtB = vtB.slot;
    uint8_t* const stk = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x20000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!stk) c.fail("VirtualAlloc failed");
    const uintptr_t top = reinterpret_cast<uintptr_t>(stk) + 0x18000;
    alignas(16) uint8_t self[0x80], L[2][0x20], E[3][0x60], R[3][0x20];
    for (int k = 0; k < 2; ++k) g_w.L[k] = L[k];
    for (int k = 0; k < 3; ++k) { g_w.E[k] = E[k]; g_w.R[k] = R[k]; }
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& l : L) sc.add(l, sizeof l);
    for (auto& e : E) sc.add(e, sizeof e);
    for (auto& r : R) sc.add(r, sizeof r);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& l : L) { lab::fill(c.rng, l, sizeof l); lab::putp(l, 0, vtA.slot); }
        for (auto& e : E) {
            lab::fill(c.rng, e, sizeof e);
            lab::putp(e, 0, evt.slot);
            if (c.rng.coin()) lab::put32(e, 0x28, 0);                // +0x28 == 0: the 3-argument slot-20 path; else the receiver's slot 88
        }
        for (auto& r : R) { lab::fill(c.rng, r, sizeof r); lab::putp(r, 0, rvt.slot); }
        sys.fill(c.rng);
        lab::putp(self, 0x5C, (c.rng.below(8) == 0) ? nullptr : static_cast<void*>(L[c.rng.u32() & 1]));
        const int remaining = static_cast<int>(c.rng.below(6));      // 0..5 elements
        const uint32_t k = c.rng.u32();
        const uint32_t flag = c.rng.u32();
        auto run = [&](auto&& f) { g_w.remaining = remaining; return f(); };
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return run([&] { return PinnedCall(0x00423420, top, lab::u32Of(static_cast<void*>(self)), k, flag); }); },
                  [&] { return run([&] { return PinnedCall(reinterpret_cast<uintptr_t>(&h2::impl::ZEngineDataBase_SendPushPopCommand), top, lab::u32Of(static_cast<void*>(self)), k, flag); }); });
    }
    VirtualFree(stk, 0, MEM_RELEASE);
}
