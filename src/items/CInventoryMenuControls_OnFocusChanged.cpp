// CInventoryMenuControls_OnFocusChanged -- 0x00547E80 -- inventorymenu.cpp (PS2: CInventoryMenuControls::OnFocusChanged(unsigned int, unsigned int)): focus change in the inventory
// menu. g = GeomRefToPtr(b) (the newly focused control); when it exists and g->vf115(0x80100032) (IsA ZCONTROL) answers AL != 0: id = g->vf188() (the control id). id 1..3: the help text
// 0x00692304 (string id 0x80) is sent to the window [this+0x6E] (slot 71) and the base handler 0x0054CC60(this, a, b) runs; id 5..11: text 0x0069232C (0x86) + 0x0054C9D0(this,
// GeomRefToPtr(a), 0) (ShowSelectButton); id 12..18: text 0x00692318 (0x8D) + 0x0054C9D0(this, GeomRefToPtr(a), 0). Then for id 5..10 (value id-5) / id 12..16 (value id-12): the
// text 0x006922F0 (0x95) / 0x006922DC (0x9D) is sent with the ADDRESS of the value (kept in the function's own argument slot b) and 0x0054C9D0(this, GeomRefToPtr(a), 0) again.
//
//   uint32_t __thiscall CInventoryMenuControls_OnFocusChanged(void* this, uint32_t a, uint32_t b);   // RET 8 (ECX read first); writes own arg slot (b's slot holds id-5 / id-12)
//   EAX AT THE RET: `xor al,al` on the EAX of the last call: 0 when g == 0 (EAX = g); else (r & 0xFFFFFF00) with r the result of vf115 (AL == 0), of vf188 (id outside every
//   range), of 0x0054CC60 or of the last 0x0054C9D0. Callee-EAX: every one of these calls goes through a naked preload thunk that enters it with the original's EAX at the call
//   (vf115: g; vf188: g's vtable pointer; 0x0054C9D0: the GeomRefToPtr result just pushed; 0x0054CC60: b).
//
// Slot 188 (+0x2F0) is a candidate mixed-pop site (ZBUTTON pops 0 / ZWINDOWS pops 1): the receiver has just passed vf115(0x80100032) = IsA(ZCONTROL, type id 0x80100032), and every
// class of the ZCONTROL family (ZCONTROL, ZBUTTON, ZScrollbar, ZScrollArea, ZSlider, CHM2Button, CHM2ButtonCustom, CHM2Slider) has 0x004BFBD0 there (`mov eax,[ecx+0x68] ; ret`,
// pops 0, writes EAX); the two pushes before it (EBX, EBP) are register saves. Written normally (no mixed-pop stretch).
// Calls: 0x00424330 GeomRefToPtr (__thiscall on [g_pSysInterface+0x98], RET 4); 0x004206E0 (__thiscall on [sys+0x98], four arguments, RET 16); the window [this+0x6E] slot 71
// (+0x11C): THREE arguments, the first push before 0x004206E0 (0, or the address of the value) is its third argument (a nested call), pops 3 by the original's stack balance
// (receiver unknown slot 71); the window's vtable is read BEFORE 0x004206E0 and the window pointer re-read after it, as in the original. 0x0054C9D0 / 0x0054CC60 (__thiscall RET 8).
// Globals: g_pSysInterface 0x006A8C64 (pointer, re-read before every use like the original, unchecked).
// Verified in the function lab (tests/lab/CInventoryMenuControls_OnFocusChanged.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = eaxIn, two stack arguments, call target (lab-resolvable direct callee)
__declspec(naked) uint32_t __stdcall COFC_CallEax2(uintptr_t /*target*/, void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [esp + 12]
        ret  20
    }
}
// g->vf115(0x80100032) with EAX = g
__declspec(naked) uint32_t __stdcall COFC_Vf115(void* /*g*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push 0x80100032
        call dword ptr [edx + 0x1CC]
        ret  4
    }
}
// g->vf188() with EAX = g's vtable pointer
__declspec(naked) uint32_t __stdcall COFC_Vf188(void* /*g*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x2F0]
        ret  4
    }
}
void* COFC_Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// text message to the window: vtable read before 0x004206E0, window re-read after it
void COFC_Send(void* self, uint32_t name, uint32_t id, uint32_t third) {
    void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, COFC_Eng(), name, 0u, 0x006922A0u, id);
    const uint32_t v = h2::rd<uint32_t>(self, 0x9C);
    void* const win = h2::rdp(self, 0x6E);
    h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, v, r, third);
}
uint32_t COFC_Show(void* self, uint32_t a) {
    const uint32_t x = h2::callThis<uint32_t>(0x00424330, COFC_Eng(), a);
    return COFC_CallEax2(h2::resolveCall(0x0054C9D0), self, x, x, 0u);
}
} // namespace

uint32_t __fastcall CInventoryMenuControls_OnFocusChanged(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    void* const g = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, COFC_Eng(), b);
    if (g == nullptr) return 0u;
    const uint32_t t = COFC_Vf115(g);
    if ((uint8_t)t == 0) return t & 0xFFFFFF00u;
    const uint32_t id = COFC_Vf188(g);
    uint32_t eax = id;
    if (id == 1 || id == 2 || id == 3) {
        COFC_Send(self, 0x00692304u, 0x80u, 0u);
        eax = COFC_CallEax2(h2::resolveCall(0x0054CC60), self, b, a, b);
    } else if ((int32_t)id >= 5 && (int32_t)id <= 11) {
        COFC_Send(self, 0x0069232Cu, 0x86u, 0u);
        eax = COFC_Show(self, a);
    } else if ((int32_t)id >= 12 && (int32_t)id <= 18) {
        COFC_Send(self, 0x00692318u, 0x8Du, 0u);
        eax = COFC_Show(self, a);
    }
    uint32_t cell;   // the original keeps this value in b's argument slot
    if ((int32_t)id >= 5 && (int32_t)id <= 10) {
        cell = id - 5;
        COFC_Send(self, 0x006922F0u, 0x95u, (uint32_t)(uintptr_t)&cell);
        eax = COFC_Show(self, a);
    } else if ((int32_t)id >= 12 && (int32_t)id <= 16) {
        cell = id - 12;
        COFC_Send(self, 0x006922DCu, 0x9Du, (uint32_t)(uintptr_t)&cell);
        eax = COFC_Show(self, a);
    }
    return eax & 0xFFFFFF00u;
}

} // namespace h2::impl
