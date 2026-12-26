// ZSysInterfacePS2_NormalMainLoop -- 0x00417F10 -- sysinterfacewintel.cpp: one pass of the system interface's normal main loop (Wintel build; the
// name comes from the PS2 twin). Called from 0x00417EDF (FUN_00417eb0) and passed by address from the constructor FUN_00416540.
//
//   uint32_t __thiscall ZSysInterfacePS2_NormalMainLoop(void* this, uint32_t arg);   // RET 4
//
//   if (!byte [this+0x1898] && ![this+0x1940]) {                                           // idle: pump the Win32 queue
//       MSG msg; if ((r = PeekMessageA(&msg, 0, 0, 0, 0))) return r; return WaitMessage();   // IAT 0x0063B25C / 0x0063B200, __stdcall
//   }
//   g_pSysInterface->vf75(0x00684194, 0x641);                                              // slot 75 (+0x12C) = 0x00419A30 for vtable 0x0063BEC0, RET 8
//   this->vf55();                                                                          // +0xDC = 0x004180C0, RET 0
//   if ((int)[this+0x38] < 0) {                                                            // e = [this+0x98], re-read before every call
//       0x0041CD00(e); v = 0x0041D090(e); 0x0041CC70(e, v); 0x00423560(e);                  // thiscall; RET 0 / 0 / 4 / 0
//   } else {
//       if ((p = [0x006A8C68])) p->vf9();                                                  // +0x24, pops 0 (class unknown)
//       0x0041A1F0(g_pSysInterface, 0x00684194, 0x64C);                                    // thiscall, RET 8
//       if ((o = [this+0x1704])) o->vf19();                                                // +0x4C, pops 0 (class unknown)
//       if (!byte [g_pSysInterface+0x62] && (w = [g_pSysInterface+0x170C])) {
//           POINT pt; GetCursorPos(&pt); ScreenToClient([[g_pSysInterface+0x170C]+0x128], &pt);   // IAT 0x0063B1FC / 0x0063B1F8
//           [g_pSysInterface+0x170C]->vf185(0, pt.x, pt.y);                                // +0x2E4, pops 3 (class unknown)
//       }
//       0x00424130([this+0x98], arg);                                                      // thiscall, RET 4
//   }
//   this->vf29();                                                                          // +0x74 = 0x00417E20, RET 0
//   return g_pSysInterface->vf75(0x00684194, 0x65C);
//
// EAX: the API result on the idle path; else the result of the last g_pSysInterface->vf75 call (callee-EAX rule: called through the naked preload thunk
// below, which enters it with EAX = the vtable pointer like the original's `mov eax,[ecx] ; call [eax+0x12C]`).
// Slots of this / g_pSysInterface read from the stored vtable 0x0063BEC0 (constructor store at 0x004166AF): 55, 29, 75.
// Globals: 0x006A8C64 (pointer, read 7 times on the longest path), 0x006A8C68 (pointer, tested for null). 0x00684194 is a .rdata string (the source file
// name), passed by address. The stack buffers: MSG (28 bytes) and POINT (8 bytes), the original's 0x24-byte frame holds both.
// Verified in the function lab (tests/lab/ZSysInterfacePS2_NormalMainLoop.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// g_pSysInterface->vf75(a, b) entered with EAX = the vtable pointer (the original's EAX at that call).
__declspec(naked) uint32_t __fastcall ZSysInterfacePS2_NormalMainLoop_Vf75(void* /*sys*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call dword ptr [eax + 12Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSysInterfacePS2_NormalMainLoop(void* self, void* /*edx*/, uint32_t arg) {
    typedef uint32_t(__stdcall * PeekFn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * WaitFn)();
    typedef uint32_t(__stdcall * CursorFn)(int32_t*);
    typedef uint32_t(__stdcall * ToClientFn)(uint32_t, int32_t*);
    uint8_t* s = static_cast<uint8_t*>(self);
    if (h2::rd<uint8_t>(s, 0x1898) == 0 && h2::rd<uint32_t>(s, 0x1940) == 0) {
        uint32_t msg[7];
        const uint32_t r = reinterpret_cast<PeekFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B25C)))(msg, 0u, 0u, 0u, 0u);
        if (r) return r;
        return reinterpret_cast<WaitFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B200)))();
    }
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 75, 0x00684194u, 0x641u);
    h2::vcall<uint32_t>(self, 55);
    if (h2::rd<int32_t>(s, 0x38) < 0) {
        h2::callThis<uint32_t>(0x0041CD00, h2::rdp(s, 0x98));
        const uint32_t v = h2::callThis<uint32_t>(0x0041D090, h2::rdp(s, 0x98));
        h2::callThis<uint32_t>(0x0041CC70, h2::rdp(s, 0x98), v);
        h2::callThis<uint32_t>(0x00423560, h2::rdp(s, 0x98));
    } else {
        void* p = h2::gp(0x006A8C68);
        if (p) h2::vcall<uint32_t>(p, 9);
        h2::callThis<uint32_t>(0x0041A1F0, h2::gp(0x006A8C64), 0x00684194u, 0x64Cu);
        void* o = h2::rdp(s, 0x1704);
        if (o) h2::vcall<uint32_t>(o, 19);
        uint8_t* sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
        if (h2::rd<uint8_t>(sys, 0x62) == 0 && h2::rd<uint32_t>(sys, 0x170C) != 0) {
            int32_t pt[2];
            reinterpret_cast<CursorFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1FC)))(pt);
            void* w = h2::rdp(h2::gp(0x006A8C64), 0x170C);
            reinterpret_cast<ToClientFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1F8)))(h2::rd<uint32_t>(w, 0x128), pt);
            w = h2::rdp(h2::gp(0x006A8C64), 0x170C);
            h2::vcall<uint32_t>(w, 185, 0u, (uint32_t)pt[0], (uint32_t)pt[1]);
        }
        h2::callThis<uint32_t>(0x00424130, h2::rdp(s, 0x98), arg);
    }
    h2::vcall<uint32_t>(self, 29);
    return ZSysInterfacePS2_NormalMainLoop_Vf75(h2::gp(0x006A8C64), nullptr, 0x00684194u, 0x65Cu);
}

} // namespace h2::impl
