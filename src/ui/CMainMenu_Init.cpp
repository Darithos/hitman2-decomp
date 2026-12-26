// CMainMenu_Init -- 0x0054D4B0 -- mainmenu.cpp: CMainMenu::Init(ZWINDOW*, DBREAD&). Base init, eight dwords read from the stream, the menu's window is registered
// with the window system (ZWINDOWS) and made its focus, the menu is activated and, when the system flag byte sys+0x60 is set, a sound/event is posted.
//
//   uint32_t __thiscall CMainMenu_Init(void* this, void* window, void* stream);     // RET 8
//
//   0x0054BD70(this, window, stream);                     // CMenuWindow::Init, __thiscall RET 8
//   [this+0x9C .. 0xB8] = 8 x 0x005C1430(stream);         // DBREAD::operator uint(), __thiscall RET 0, in field order
//   [this+0xC1] = 0;
//   sys = this->vf33();                                    // [vt+0x84] RET 0: CMainMenu vtable 0x0065BE68 (stored by 0x0054E3D0) slot 33 = 0x00530EB0
//                                                          // = [this+0x6E]->vf170 = ZWINGROUP::GetSystem 0x004B9180: returns the ZWINDOWS object
//   ref = GEOMREF(0) built by 0x004BE970 (__thiscall RET 4: [ecx] = arg, EAX = ecx) directly in the argument slot of the next call;
//   sys->vf204(0x100000, ref, [this+0x6E], 10.0f, 0);       // [vt+0x330] ZWINDOWS (vtable 0x0064FC00) slot 204 = 0x004BE1D0, RET 20 (5 dwords: the
//                                                          //  pushes 0 / 10.0f / [this+0x6E] / ref slot / 0x100000 are all popped by it)
//   this->vf33()->vf184([this+0x6E]);                      // ZWINDOWS slot 184 = 0x004BDEF0, RET 4
//   [this+0xBD] = -1; byte [this+0xC5] = 1;
//   this->vf22(0x10);                                       // [vt+0x58] CMainMenu slot 22 = 0x0042C2B0, RET 4
//   s = g_pSysInterface (0x006A8C64);
//   if (byte [s+0x60]) return [s+0x1704]->vf3(0x006B05BC, 0x00692980, 0);   // [vt+0xC] RET 12, receiver class unknown
//   return s;                                               // EAX = the g_pSysInterface pointer just loaded
//
// Rule (m): the census's ZBoid/ZPlayer disagreement at slot 204 cannot reach the site: the receiver is GetSystem's result, a ZWINDOWS (class id 0x100030,
// no subclass); ZWINDOWS slot 204 pops 5 = the five dwords pushed. The by-value GEOMREF is built here in a local and passed by value (004BE970 only
// stores its argument at [ecx]; the slot receives the same dword).
// Callee-EAX: the vf3 result is the function's EAX; vf3 may return without writing EAX, so it is called through a naked thunk that enters with
// EAX = the receiver's vtable pointer, as the original (`mov eax,[ecx] ; ... ; call [eax+0xC]`).
// Verified in the function lab (tests/lab/CMainMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = [obj] (its vtable), push c, b, a ; call [eax+0xC] -- entry EAX as in the original
__declspec(naked) uint32_t __stdcall CMainMenu_Init_VCall3(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0Ch]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CMainMenu_Init(void* self, void* /*edx*/, void* window, void* stream) {
    h2::callThis<uint32_t>(0x0054BD70, self, window, stream);
    for (uint32_t off = 0x9C; off <= 0xB8; off += 4)
        h2::wr<uint32_t>(self, off, h2::callThis<uint32_t>(0x005C1430, stream));
    h2::wr<uint32_t>(self, 0xC1, 0u);
    void* sys = h2::vcall<void*>(self, 33);
    const uint32_t win = h2::rd<uint32_t>(self, 0x6E);
    uint32_t ref;
    h2::callThis<uint32_t>(0x004BE970, &ref, 0u);
    h2::vcall<uint32_t>(sys, 204, 0x00100000u, ref, win, 0x41200000u, 0u);
    void* sys2 = h2::vcall<void*>(self, 33);
    h2::vcall<uint32_t>(sys2, 184, h2::rd<uint32_t>(self, 0x6E));
    h2::wr<uint32_t>(self, 0xBD, 0xFFFFFFFFu);
    h2::wr<uint8_t>(self, 0xC5, 1);
    h2::vcall<uint32_t>(self, 22, 0x10u);
    void* s = h2::gp(0x006A8C64);
    if (h2::rd<uint8_t>(s, 0x60) != 0)
        return CMainMenu_Init_VCall3(h2::rdp(s, 0x1704), 0x006B05BCu, 0x00692980u, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));
}

} // namespace h2::impl
