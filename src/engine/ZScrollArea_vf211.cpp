// ZScrollArea::vf211 -- 0x004C23E0 -- call vf48 (flag 0 or 1) of the object at +0xA4, the flag chosen by comparing this.vf217() with __ftol(float at +0xB4) and the dword at +0xA8.
//
//   uint32_t __thiscall ZScrollArea_vf211(ZScrollArea* this);                         // plain RET, no stack arguments; EAX: see below (callers read it: vf156, vf207, vf213 ...)
//
//   sb = this[0xA4];  if (sb == 0) return 0;                                         // EAX = 0 (`mov eax,[esi+0xa4] ; test eax,eax ; jz`)
//   e = __ftol(this[0xB4]);   r = this.vf217() [slot 0x364/4 = 217, called with EAX = the vtable pointer]
//   if (r >= e (signed) && this[0xA8] != 0)  return this[0xA4]->vf48(0);              // slot 0xC0/4 = 48 of the object RE-READ from +0xA4; EAX at the call = the +0xA8 object pointer
//   return this[0xA4]->vf48(1);                                                       // EAX at the call = that object's vtable pointer (`mov eax,[ecx]`)
//   (the original re-reads +0xA4 before each of the two vf48 calls: after the vf217 call)
//
// EAX AT THE RET: the result of the vf48 call (the last instruction before POP ESI / RET is that call). The receiver is a pointer loaded from the object (normally a ZScrollbar: ZCONTROL_vf048 =
// 0x004BF610, which ends in a call chain and can return with EAX untouched), so any class is possible; both calls go through naked thunks that load ECX and EAX exactly like the original:
//   path 1 `mov eax,[esi+0xa8] ; test ; mov ecx,[esi+0xa4] ; mov edx,[ecx] ; push 0 ; call [edx+0xc0]`      -> EAX = this[0xA8]
//   path 2 `mov ecx,[esi+0xa4] ; mov eax,[ecx] ; push 1 ; call [eax+0xc0]`                                 -> EAX = vtable of the object
// `__ftol` (0x005A145C) takes its value in ST0: a helper does the FLD first. Verified in the function lab (tests/lab/ZScrollArea_vf211.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [obj] ; call [eax + slot*4]    (no stack arguments; EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf211_VCallVt0(void* obj, uint32_t slot) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + edx * 4]
        ret  8
    }
}
// mov ecx, obj ; mov eax, [obj] ; push a1 ; call [eax + slot*4]    (ONE stack argument; EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf211_VCallVt1(void* obj, uint32_t slot, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx * 4]
        ret  12
    }
}
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; push a1 ; call [edx + slot*4]    (ONE stack argument; EAX preloaded with eaxIn)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf211_VCallEax1(void* obj, uint32_t slot, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        mov  edx, [eax + edx * 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// fld dword [p] ; call fn (0x005A145C = __ftol: value in ST0, result in EAX)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf211_Ftol(uintptr_t fn, const void* p) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 4]
        fld  dword ptr [ecx]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf211(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0xA4) == 0) return 0u;
    const uint32_t e = ZScrollArea_vf211_Ftol(h2::resolveCall(0x005A145C), static_cast<const uint8_t*>(self) + 0xB4);
    const uint32_t r = ZScrollArea_vf211_VCallVt0(self, 217);
    if (static_cast<int32_t>(r) >= static_cast<int32_t>(e)) {
        const uint32_t o = rd<uint32_t>(self, 0xA8);
        if (o != 0) return ZScrollArea_vf211_VCallEax1(rdp(self, 0xA4), 48, o, 0u);
    }
    return ZScrollArea_vf211_VCallVt1(rdp(self, 0xA4), 48, 1u);
}

} // namespace h2::impl
