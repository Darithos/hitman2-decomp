// Differential test: FUN_00418ff0 (0x00418FF0, window procedure __stdcall(hwnd, msg, wParam, lParam), RET 0x10, declared __fastcall with unread
// ECX / EDX) against the original. Full EAX compared.
// Globals: 0x006A8C5C -> o (or null, 1 in 8): MockVT slot 4 (+0x10, no stack argument) returns a scripted value equal to msg 1 in 5, slot 7 (+0x1C, 3 dwords)
// is a naked pass-through mock that returns its entry EAX 1 in 2 (callee-EAX rule) or a random value.
// 0x006A8C64 -> sys (0x1960 bytes): slot 59 (+0xEC, none), slot 173 (+0x2B4, 3 dwords, naked pass-through like o's slot 7); [0x170C] = an object whose
// vtable is sys's own MockVT, or 0; [0x189C] = an object (slot 52, +0xD0, 1 dword) or 0; byte [0x57] 0 / non-zero.
// 0x006A8C68 -> g (or null, 1 in 3): slots 6 / 7 (+0x18 / +0x1C, none).
// msg: 2, 6, 7, 8, 0x112, 0xBD0, 0, 1, 3, 4, 5, 9 or random; wParam for 6: low word 0 or not; for 0x112: 0x1000, 0xF120 or random.
// IAT (USER32, __stdcall): 0x0063B230 (7), 0x0063B22C (2), 0x0063B258 (1), 0x0063B278 (4), 0x0063B224 (4) patched with logging mocks for the test and
// restored afterwards (the real APIs never run).
#include "lab.h"
#include "../../src/engine/FUN_00418ff0.cpp"

namespace {
uint32_t t418ff0_r4 = 0;
uint32_t __fastcall t418ff0_V4(void* self, void*) { lab::rec(0x10u, self); return t418ff0_r4; }
uint32_t __cdecl t418ff0_H(uint32_t tag, void* self, uint32_t a, uint32_t b, uint32_t c2, uint32_t eaxIn) {
    lab::rec(tag, self, a, b, c2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // the callee left EAX untouched
    return lab::ret32();
}
__declspec(naked) void t418ff0_V7() {            // __thiscall, 3 stack dwords, RET 0xC
    __asm {
        push eax
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push ecx
        push 0x1C
        call t418ff0_H
        add  esp, 0x18
        ret  0xC
    }
}
__declspec(naked) void t418ff0_V173() {          // __thiscall, 3 stack dwords, RET 0xC
    __asm {
        push eax
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push ecx
        push 0x2B4
        call t418ff0_H
        add  esp, 0x18
        ret  0xC
    }
}
uint32_t __stdcall t418ff0_SetWindowPos(uint32_t a, uint32_t b, uint32_t c2, uint32_t d, uint32_t e, uint32_t f, uint32_t g) {
    lab::rec(0x0063B230u, nullptr, a, b, c2, d, e, f, g);
    return lab::ret32();
}
uint32_t __stdcall t418ff0_ShowWindow(uint32_t a, uint32_t b) { lab::rec(0x0063B22Cu, nullptr, a, b); return lab::ret32(); }
uint32_t __stdcall t418ff0_PostQuit(uint32_t a) { lab::rec(0x0063B258u, nullptr, a); return lab::ret32(); }
uint32_t __stdcall t418ff0_MsgBox(uint32_t a, uint32_t b, uint32_t c2, uint32_t d) { lab::rec(0x0063B278u, nullptr, a, b, c2, d); return lab::ret32(); }
uint32_t __stdcall t418ff0_DefProc(uint32_t a, uint32_t b, uint32_t c2, uint32_t d) { lab::rec(0x0063B224u, nullptr, a, b, c2, d); return lab::ret32(); }
struct t418ff0_Iat {
    uintptr_t slot; uint32_t old;
    t418ff0_Iat(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~t418ff0_Iat() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00418FF0, 513, FUN_00418ff0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00418FF0;
    t418ff0_Iat p1(0x0063B230, (void*)&t418ff0_SetWindowPos);
    t418ff0_Iat p2(0x0063B22C, (void*)&t418ff0_ShowWindow);
    t418ff0_Iat p3(0x0063B258, (void*)&t418ff0_PostQuit);
    t418ff0_Iat p4(0x0063B278, (void*)&t418ff0_MsgBox);
    t418ff0_Iat p5(0x0063B224, (void*)&t418ff0_DefProc);
    alignas(16) uint8_t o[0x10], g[0x10], q[0x10], w[0x10];
    alignas(16) static uint8_t sys[0x1960];
    lab::MockVT vto, vts, vtg, vtq;
    vto.set(4, (void*)&t418ff0_V4);
    vto.set(7, (void*)&t418ff0_V7);
    vts.set(59, (void*)&lab::MockU32<59>::fn);
    vts.set(173, (void*)&t418ff0_V173);
    vtg.set(6, (void*)&lab::MockU32<6>::fn);
    vtg.set(7, (void*)&lab::MockU32<7>::fn);
    vtq.set(52, (void*)&lab::MockU32<52, uint32_t>::fn);
    lab::Scene sc;
    sc.add(o, sizeof o);
    sc.add(g, sizeof g);
    sc.add(q, sizeof q);
    sc.add(w, sizeof w);
    sc.globalPtr(0x006A8C5C, o, 0);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    sc.globalPtr(0x006A8C68, g, 0);
    static const uint32_t msgs[12] = {2u, 6u, 7u, 8u, 0x112u, 0xBD0u, 0u, 1u, 3u, 4u, 5u, 9u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, g, sizeof g);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, w, sizeof w);
        lab::fill(c.rng, sys, sizeof sys);
        lab::putp(o, 0, vto.slot);
        lab::putp(g, 0, vtg.slot);
        lab::putp(q, 0, vtq.slot);
        lab::putp(w, 0, vts.slot);
        lab::putp(sys, 0, vts.slot);
        lab::putp(sys, 0x170C, c.rng.below(3) == 0 ? nullptr : (void*)w);
        lab::putp(sys, 0x189C, c.rng.below(3) == 0 ? nullptr : (void*)q);
        if (c.rng.below(2)) sys[0x57] = 0;
        sc.globalPtr(0x006A8C5C, c.rng.below(8) == 0 ? nullptr : (void*)o, 0);
        sc.globalPtr(0x006A8C68, c.rng.below(3) == 0 ? nullptr : (void*)g, 0);
        const uint32_t k = c.rng.below(14);
        const uint32_t msg = k < 12 ? msgs[k] : c.rng.u32();
        uint32_t wp = c.rng.u32();
        if (msg == 6u && c.rng.below(2)) wp &= 0xFFFF0000u;
        if (msg == 0x112u) {
            const uint32_t j = c.rng.below(3);
            if (j == 0) wp = 0x1000u; else if (j == 1) wp = 0xF120u;
        }
        t418ff0_r4 = c.rng.below(5) == 0 ? msg : c.rng.u32();
        const uint32_t hwnd = c.rng.u32(), lp = c.rng.u32();
        const uint32_t ecxv = c.rng.u32(), edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, edxv, hwnd, msg, wp, lp); },
                  [&] { return h2::impl::FUN_00418ff0(ecxv, edxv, hwnd, msg, wp, lp); });
    }
}
