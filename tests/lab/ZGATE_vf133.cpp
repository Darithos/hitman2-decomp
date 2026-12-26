// Differential test: ZGATE_vf133 (0x0043A9E0) against the original code. Lab v2 + global fixture + entry EAX (the original is called through lab::EaxThunk with a random EAX).
//   direct call 0x00424330 (__thiscall, 1 stack arg): logs ECX (the helper object at g_pSysInterface+0x98) and the reference; returns one of three element objects or null.
//   list object L = this->0x49 (unaligned dword; two list objects, sometimes null): vf18(&cookie) fills the whole 12-byte cookie (the original's local), vf20(&cookie) is a NAKED
//   pass-through mock that logs the cookie BY VALUE, rewrites it (cookie[0] = 0 ends the walk after a scripted number of calls, non-zero values of different shapes otherwise) and
//   returns either a random EAX or, about a third of the time, its ENTRY EAX unchanged (like a real callee that does not write EAX): the original has the vtable pointer in EAX there,
//   so the full EAX comparison fails if our code does not preload it the same way.
//   element objects: vf133(), no args; every mock may re-point this->0x49 to the other list object (the original re-reads it before every call).
// The byte at this+0x51 is 0 / non-zero (both early exits, whose EAX is (entry EAX & 0xFFFFFF00) | byte). The post-state compares the object (the bytes +0x51 and +0x18) and the helper blocks.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZGATE_vf133.cpp"

namespace {
struct World {
    uint8_t* self = nullptr;
    uint8_t* L[2] = {};
    uint8_t* R[3] = {};
    int remaining = 0;
} g_w;

void Churn() {
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_w.self, 0x49, g_w.L[(r >> 2) & 1]);              // only to a non-null list object (the original does not re-test it)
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
uint32_t __fastcall M424330(void* helper, void*, uint32_t ref) {
    lab::rec(0x00424330, helper, ref);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_w.R[(r >> 4) % 3]));
}
uint32_t __fastcall S18(void* l, void*, uint32_t* ck) {
    lab::rec(18, l);                                                 // the cookie is not initialised yet: not logged
    for (int k = 0; k < 3; ++k) ck[k] = lab::ret32();
    Churn();
    return lab::ret32();
}
uint32_t __cdecl H20(void* l, uint32_t eaxIn, uint32_t* ck) {
    lab::rec(20, l, ck[0], ck[1], ck[2]);                            // the cookie as the previous list call left it
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    ck[0] = (g_w.remaining > 0) ? NonZero() : 0u;
    if (g_w.remaining > 0) --g_w.remaining;
    Churn();
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();                      // a third of the time: EAX unchanged
}
__declspec(naked) void S20() {                                       // __thiscall, 1 stack arg, RET 4; H20(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall S133(void* obj, void*) {
    lab::rec(133, obj);
    Churn();
    return lab::ret32();
}
}

LAB_TEST(0x0043A9E0, 112, ZGATE_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // plain RET
    lab::EaxThunk th(0x0043A9E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0043AA23});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt, rvt;
    lvt.set(18, (void*)&S18);
    lvt.set(20, (void*)&S20);
    rvt.set(133, (void*)&S133);
    alignas(16) uint8_t self[0x80], L[2][0x20], R[3][0x20];
    g_w.self = self;
    for (int k = 0; k < 2; ++k) g_w.L[k] = L[k];
    for (int k = 0; k < 3; ++k) g_w.R[k] = R[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& l : L) sc.add(l, sizeof l);
    for (auto& r : R) sc.add(r, sizeof r);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& l : L) { lab::fill(c.rng, l, sizeof l); lab::putp(l, 0, lvt.slot); }
        for (auto& r : R) { lab::fill(c.rng, r, sizeof r); lab::putp(r, 0, rvt.slot); }
        sys.fill(c.rng);
        self[0x51] = (c.rng.below(10) < 7) ? 0u : static_cast<uint8_t>(c.rng.u32() | 1u);
        lab::putp(self, 0x49, (c.rng.below(7) == 0) ? nullptr : static_cast<void*>(L[c.rng.u32() & 1]));
        const int remaining = static_cast<int>(c.rng.below(5));      // 0..4 elements
        const uint32_t k = c.rng.u32();
        auto run = [&](auto&& f) { g_w.remaining = remaining; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { th.set(k); return original(self); }); },
                  [&] { return run([&] { return h2::impl::ZGATE_vf133(self, k); }); });
    }
}
