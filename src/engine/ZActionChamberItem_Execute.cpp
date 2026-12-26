// ZActionChamberItem_Execute -- 0x00485F40 -- starts the chamber action: restarts the action's timer deadline (this+0x2C) and stores the chamber animation id of the weapon template (this+0x28).   (x87)
//
//   uint32_t __thiscall Execute(void* this);      // plain RET, no stack argument; EAX = (result of GetChamberAnim & 0xFFFFFF00) | 1  (`mov al,1` after the store of that result)
//
//   item = this[0x0C]->vf4();                                         // call [[this+0xC]+0x10] (slot 4, no stack arg); EAX at the call = the vtable pointer [this+0xC]; result -> EBX
//   if (&this->m_2C != &<the slot of the `push ecx` at entry>) {      // `cmp edi,ecx ; jz`: compares with the function's OWN stack slot: never equal for a heap object (not driven)
//       k = ftol(float[0x0064B360] * [0x0063BC1C]);                  // fld dword [0x0064B360] ; fmul dword [0x0063BC1C] ; call 0x005A145C (__ftol, RET 0, no ECX)
//       this[0x2C] = g_pSysInterface[0x38] - k;                       // the global is read AFTER the call
//   }
//   tmpl = item->vf203();                                             // call [[EBX]+0x32C], ECX = EBX, no stack arg; EAX at the call = k (the ftol result)
//   this[0x28] = r = 0x00485E50(this, tmpl);                          // ZActionChamberItem_GetChamberAnim: thiscall, ONE stack arg, RET 4, writes the full EAX on every path
//   return (r & 0xFFFFFF00) | 1;
// Callee-EAX (strict rule): both virtual calls go through naked preload thunks that enter the slot with the original's EAX (the vtable pointer / the ftol result k). The slot results are used as a
// pointer (EBX) and as the argument of GetChamberAnim, never returned. Slot arities come from the call sites (nothing is pushed before either call: RET 0; the receiver's class is a loaded pointer).
// `this` is parked in a volatile local across the __ftol call (it clobbers ECX/EDX). Global: 0x006A8C64 (g_pSysInterface, pointer). Verified in tests/lab/ZActionChamberItem_Execute.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; call [eax+0x10]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZActionChamberItem_Execute_Call4(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 10h]
        ret  4
    }
}
// mov ecx,[esp+4](ebx) ; mov eax,[esp+8](k) ; mov edx,[ecx] ; call [edx+0x32C]      (EAX = k at the call)
__declspec(naked) uint32_t __stdcall ZActionChamberItem_Execute_Call203(void* /*obj*/, uint32_t /*k*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 32Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZActionChamberItem_Execute(void* self, void* /*edx*/) {
    volatile uintptr_t vself = reinterpret_cast<uintptr_t>(self);
    void* const ebx = reinterpret_cast<void*>(static_cast<uintptr_t>(ZActionChamberItem_Execute_Call4(h2::rdp(self, 0x0C))));
    const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
    int32_t k;
    __asm {
        fld   dword ptr ds:[64B360h]
        fmul  dword ptr ds:[63BC1Ch]
        call  ftolAddr
        mov   k, eax
    }
    void* const sys = h2::gp(0x006A8C64);
    const int32_t base = h2::rd<int32_t>(sys, 0x38);
    h2::wr<int32_t>(reinterpret_cast<void*>(vself), 0x2C, base - k);
    const uint32_t tmpl = ZActionChamberItem_Execute_Call203(ebx, static_cast<uint32_t>(k));
    const uint32_t r = h2::callThis<uint32_t>(0x00485E50, reinterpret_cast<void*>(vself), tmpl);
    h2::wr<uint32_t>(reinterpret_cast<void*>(vself), 0x28, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
