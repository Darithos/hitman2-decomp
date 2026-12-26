// FUN_00418ff0 -- 0x00418FF0 -- sysinterfacewintel.cpp (module guess; census r1225, no Ghidra function): the game's window procedure
// (WNDPROC, __stdcall(hwnd, msg, wParam, lParam), RET 0x10; its address is stored at 0x00418D4C into the window class; no direct caller).
//   o = [0x006A8C5C]; if (!o) return 0;
//   if (msg == o->vf4()) return [0x006A8C5C]->vf7(msg, wParam, lParam);              // +0x10 pops 0; +0x1C pops 3 (EAX at the call = wParam)
//   sys = [0x006A8C64] (re-read at every use):
//   msg 2 (WM_DESTROY):   PostQuitMessage(0); return 0;
//   msg 6 (WM_ACTIVATE):  if (LOWORD(wParam)) { sys->vf59(); sys[0x1940] = 1; if (byte sys[0x57]) { SetWindowPos(hwnd, -1, 0, 0, 0, 0, 3);
//                                                ShowWindow(hwnd, 9); } }
//                         else { sys[0x1940] = 0; if (byte sys[0x57]) SetWindowPos(hwnd, 1, 0, 0, 0, 0, 3); p = sys[0x189C]; if (p) p->vf52(0); }
//   msg 7 (WM_SETFOCUS):  sys->vf59(); sys[0x1940] = 1; g = [0x006A8C68]; if (g) g->vf6();
//   msg 8 (WM_KILLFOCUS): sys[0x1940] = 0; g = [0x006A8C68]; if (g) g->vf7();
//   msg 0x112 (WM_SYSCOMMAND): wParam 0x1000: MessageBoxA(0, 0x0068441C, 0x006A537C, 0); wParam 0xF120: return 0;
//   msg 0xBD0: dword sys[0x195B] = sys (unaligned store of the pointer itself);
//   then: p = sys[0x170C]; return p ? p->vf173(msg, wParam, lParam) (EAX at the call = lParam) : DefWindowProcA(hwnd, msg, wParam, lParam);
//
//   uint32_t __stdcall FUN_00418ff0(HWND hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam);   // RET 0x10; ECX / EDX never read
//
// EAX: 0 (`xor eax,eax`) on the early exits, else the result of the last call (DefWindowProcA, or a virtual call). Callee-EAX rule: the two
// virtual calls whose result is returned (o->vf7 at 0x00419025, p->vf173 at 0x004190A0) go through the naked preload thunk FUN_00418ff0_VPre3, which
// enters the callee with the original's EAX (wParam / lParam).
// Pop counts by the frame (each site is followed by a path whose epilogue pops edi / esi / ebp and RETs 0x10, or by an ESP-relative read of lParam at
// [esp+0x1C]): vf4 / vf59 / vf6 / vf7 of [0x006A8C68] pop 0; vf52 pops 1; o->vf7 / p->vf173 pop 3 (balanced before `pop edi`). IAT (USER32, __stdcall):
// 0x0063B230 SetWindowPos 7, 0x0063B22C ShowWindow 2, 0x0063B258 PostQuitMessage 1, 0x0063B278 MessageBoxA 4, 0x0063B224 DefWindowProcA 4.
// Verified in tests/lab/FUN_00418ff0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call [[obj] + off](a, b, c) with ECX = obj and EAX = eaxv (the original's EAX at the call); the callee pops a, b, c
__declspec(naked) uint32_t __fastcall FUN_00418ff0_VPre3(void* /*obj*/, uint32_t /*off*/, uint32_t /*eaxv*/, uint32_t /*a*/, uint32_t /*b*/,
                                                         uint32_t /*c*/) {
    __asm {
        push dword ptr [esp + 0x10]   // c
        push dword ptr [esp + 0x10]   // b
        push dword ptr [esp + 0x10]   // a
        mov  eax, dword ptr [ecx]
        add  edx, eax
        mov  eax, dword ptr [esp + 0x10]   // eaxv
        call dword ptr [edx]
        ret  0x10
    }
}
template <class F> F FUN_00418ff0_Iat(uintptr_t slot) { return (F)(uintptr_t)(*(const uint32_t*)slot); }
} // namespace

uint32_t __fastcall FUN_00418ff0(uint32_t /*ecx*/, uint32_t /*edx*/, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam) {
    typedef uint32_t(__stdcall * SetWindowPosFn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * Std1)(uint32_t);
    typedef uint32_t(__stdcall * Std2)(uint32_t, uint32_t);
    typedef uint32_t(__stdcall * Std4)(uint32_t, uint32_t, uint32_t, uint32_t);
    void* const o = *(void* const*)0x006A8C5C;
    if (!o) return 0u;
    if (msg == h2::vcall<uint32_t>(o, 4)) {
        return FUN_00418ff0_VPre3(*(void* const*)0x006A8C5C, 0x1C, wParam, msg, wParam, lParam);
    }
    if (msg > 8) {
        if (msg == 0x112) {
            if (wParam == 0x1000) {
                FUN_00418ff0_Iat<Std4>(0x0063B278)(0, 0x0068441C, 0x006A537C, 0);
            } else if (wParam == 0xF120) {
                return 0u;
            }
        } else if (msg == 0xBD0) {
            uint8_t* const sys = *(uint8_t* const*)0x006A8C64;
            h2::wr<uint32_t>(sys, 0x195B, (uint32_t)(uintptr_t)sys);
        }
    } else if (msg == 8) {
        h2::wr<uint32_t>(*(void* const*)0x006A8C64, 0x1940, 0u);
        void* const g = *(void* const*)0x006A8C68;
        if (g) h2::vcall<void>(g, 7);
    } else if (msg == 2) {
        FUN_00418ff0_Iat<Std1>(0x0063B258)(0);
        return 0u;
    } else if (msg == 6) {
        if ((uint16_t)wParam != 0) {
            h2::vcall<void>(*(void* const*)0x006A8C64, 59);
            h2::wr<uint32_t>(*(void* const*)0x006A8C64, 0x1940, 1u);
            if (h2::rd<uint8_t>(*(void* const*)0x006A8C64, 0x57) != 0) {
                FUN_00418ff0_Iat<SetWindowPosFn>(0x0063B230)(hwnd, 0xFFFFFFFFu, 0, 0, 0, 0, 3);
                FUN_00418ff0_Iat<Std2>(0x0063B22C)(hwnd, 9);
            }
        } else {
            h2::wr<uint32_t>(*(void* const*)0x006A8C64, 0x1940, 0u);
            if (h2::rd<uint8_t>(*(void* const*)0x006A8C64, 0x57) != 0) {
                FUN_00418ff0_Iat<SetWindowPosFn>(0x0063B230)(hwnd, 1, 0, 0, 0, 0, 3);
            }
            void* const p = h2::rdp(*(void* const*)0x006A8C64, 0x189C);
            if (p) h2::vcall<void>(p, 52, 0u);
        }
    } else if (msg == 7) {
        h2::vcall<void>(*(void* const*)0x006A8C64, 59);
        h2::wr<uint32_t>(*(void* const*)0x006A8C64, 0x1940, 1u);
        void* const g = *(void* const*)0x006A8C68;
        if (g) h2::vcall<void>(g, 6);
    }
    void* const p = h2::rdp(*(void* const*)0x006A8C64, 0x170C);
    if (p) return FUN_00418ff0_VPre3(p, 0x2B4, lParam, msg, wParam, lParam);
    return FUN_00418ff0_Iat<Std4>(0x0063B224)(hwnd, msg, wParam, lParam);
}

} // namespace h2::impl
