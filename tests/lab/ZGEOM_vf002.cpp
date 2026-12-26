// Differential test: ZGEOM_vf002 (0x0043C0E0) against the original code. Lab v2 + global fixture (g_pSysMem 0x006A8C58, a pointer global) + a PINNED STACK.
//   this->0x10 = P (three blocks: two with a list object at +0x14, one with +0x14 == 0 for the early exit); the mocks sometimes re-point this->0x10 to the other non-empty P (the original
//   re-reads the whole chain this->0x10->0x14 before every call). The list object Q: vf18(&cookie) fills the whole 12-byte cookie (the original's local); vf21(&cookie) is a NAKED
//   pass-through mock that logs the cookie BY VALUE, rewrites it and returns an element (a block with +0x10 / +0x14 fields), 0 once a scripted number of calls is used up, or - a third of
//   the time - its ENTRY EAX unchanged. In the original that EAX is the ADDRESS OF THE COOKIE (entry ESP - 12): the element is then "the stack"; both sides run through PinnedCall0, which
//   switches ESP to the same fixed top, so the entry ESP is identical, the two words the walk reads at that fake element (ESP-12+0x10 / +0x14 = the two dwords just above the frame) are
//   set by the test (to a reference and to a destructible object or 0), and the full results compare bit for bit (the reimplementation derives the address from _AddressOfReturnAddress()).
//   direct call 0x004029D0 (__cdecl, 1 stack arg): logs the argument; may churn the chain. g_pSysMem -> a block whose vtable has slot 46 (vf46(ptr), AL decides, upper bytes junk) and
//   the destructible objects have slot 0 (scalar deleting destructor, argument 1). EAX of the function = this->0x10 as read last: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf002.cpp"

namespace {
struct World {
    uint8_t* self = nullptr;
    uint8_t* P[2] = {};
    uint8_t* E[3] = {};
    uint8_t* D[2] = {};
    uintptr_t top = 0;
    int remaining = 0;
} g_w;

void Churn() {
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_w.self, 0x10, g_w.P[(r >> 2) & 1]);   // only to a P that still has a list object (the original does not re-test it)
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
uint32_t __cdecl M4029D0(uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    Churn();
    return lab::ret32();
}
uint32_t __fastcall SmVf46(void* sm, void*, uint32_t held) {         // vf46(ptr): AL decides, upper bytes junk; may churn the chain
    lab::rec(46, sm, held);
    Churn();
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t __fastcall Dtor(void* obj, void*, uint32_t flag) {          // scalar deleting destructor (vf0, argument 1); may churn the chain
    lab::rec(1000, obj, flag);
    Churn();
    return lab::ret32();
}
uint32_t __fastcall S18(void* q, void*, uint32_t* ck) {
    lab::rec(18, q);                                                 // the cookie is not initialised yet: not logged
    for (int k = 0; k < 3; ++k) ck[k] = lab::ret32();
    Churn();
    return lab::ret32();
}
uint32_t __cdecl H21(void* q, uint32_t eaxIn, uint32_t* ck) {
    lab::rec(21, q, ck[0], ck[1], ck[2]);                            // the cookie as the previous call left it
    ck[0] = NonZero();
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    Churn();
    if (g_w.remaining <= 0) return 0u;
    --g_w.remaining;
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) {
        // EAX unchanged: the "element" is the stack address; the two words it reads are the dwords above the entry frame: a reference and an object / 0
        lab::put32(reinterpret_cast<void*>(g_w.top), 0, lab::ret32());
        lab::put32(reinterpret_cast<void*>(g_w.top), 4, (r & 4) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.D[(r >> 4) & 1])));
        return eaxIn;
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.E[(r >> 4) % 3]));
}
__declspec(naked) void S21() {                                       // __thiscall, 1 stack arg, RET 4; H21(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
// ESP is switched to `top` for the call, so both sides are entered with the same ESP; ECX = ecxv, no stack arguments.
__declspec(naked) uint32_t __stdcall PinnedCall0(uintptr_t fn, uintptr_t top, uint32_t ecxv) {
    __asm {
        push esi
        push edi
        mov  esi, esp
        mov  edi, [esi + 12]            // fn
        mov  ecx, [esi + 20]            // ecxv
        mov  eax, [esi + 16]            // top
        mov  esp, eax
        call edi
        mov  esp, esi
        pop  edi
        pop  esi
        ret  12
    }
}
}

LAB_TEST(0x0043C0E0, 179, ZGEOM_vf002) {
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0043C119});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT qvt, smvt, dvt;
    qvt.set(0, (void*)&Dtor);          // the list object itself is destroyed at the end (vf0(1))
    qvt.set(18, (void*)&S18);
    qvt.set(21, (void*)&S21);
    smvt.set(46, (void*)&SmVf46);
    dvt.set(0, (void*)&Dtor);
    uint8_t* const stk = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x20000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!stk) c.fail("VirtualAlloc failed");
    const uintptr_t top = reinterpret_cast<uintptr_t>(stk) + 0x18000;
    g_w.top = top;
    alignas(16) uint8_t self[0x40], P[3][0x20], Q[2][0x20], E[3][0x20], D[2][0x10], sm[0x80];
    g_w.self = self;
    for (int k = 0; k < 2; ++k) g_w.P[k] = P[k];
    for (int k = 0; k < 3; ++k) g_w.E[k] = E[k];
    for (int k = 0; k < 2; ++k) g_w.D[k] = D[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& p : P) sc.add(p, sizeof p);
    for (auto& q : Q) sc.add(q, sizeof q);
    for (auto& e : E) sc.add(e, sizeof e);
    for (auto& d : D) sc.add(d, sizeof d);
    sc.globalPtr(0x006A8C58, sm, sizeof sm);                         // g_pSysMem: pointer global read unchecked
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& p : P) lab::fill(c.rng, p, sizeof p);
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, Q[k], sizeof Q[k]); lab::putp(Q[k], 0, qvt.slot); lab::putp(P[k], 0x14, Q[k]); }
        lab::put32(P[2], 0x14, 0);                                   // P[2]: no list object
        for (auto& d : D) { lab::fill(c.rng, d, sizeof d); lab::putp(d, 0, dvt.slot); }
        for (auto& e : E) {
            lab::fill(c.rng, e, sizeof e);
            lab::putp(e, 0x14, (c.rng.below(4) == 0) ? nullptr : static_cast<void*>(D[c.rng.u32() & 1]));
        }
        lab::fill(c.rng, sm, sizeof sm);
        lab::putp(sm, 0, smvt.slot);
        lab::putp(self, 0x10, (c.rng.below(8) == 0) ? static_cast<void*>(P[2]) : static_cast<void*>(P[c.rng.u32() & 1]));
        const int remaining = static_cast<int>(c.rng.below(6));      // 0..5 elements
        auto run = [&](auto&& f) {
            g_w.remaining = remaining;
            lab::put32(reinterpret_cast<void*>(top), 0, 0);          // the two words above the entry frame (read when an "element" is the stack address): reset per run
            lab::put32(reinterpret_cast<void*>(top), 4, 0);
            return f();
        };
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return run([&] { return PinnedCall0(0x0043C0E0, top, lab::u32Of(static_cast<void*>(self))); }); },
                  [&] { return run([&] { return PinnedCall0(reinterpret_cast<uintptr_t>(&h2::impl::ZGEOM_vf002), top, lab::u32Of(static_cast<void*>(self))); }); });
    }
    VirtualFree(stk, 0, MEM_RELEASE);
}
