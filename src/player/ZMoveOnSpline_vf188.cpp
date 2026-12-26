// ZMoveOnSpline vtable slot 188 -- 0x00593180 -- x87 update of this->+0x173 against g_pSysInterface+0x40; when the result is below the constant at 0x0063B7F0
// (0.0) the object at this->+0x16B gets a virtual call (slot 0x1FC, index 127, one argument 1), and this->+0x16B is cleared afterwards.
//
//   uint32_t __thiscall ZMoveOnSpline_vf188(ZMoveOnSpline* this);     // RET; EAX depends on the path, see below
//
// obj = [this+0x16B]; if (obj == 0) goto done;             // EAX = the caller's EAX (entry EAX)
// sys = [0x006A8C64];
// fld [this+0x173]; fsub [sys+0x40]; fst [this+0x173]; fcomp [0x0063B7F0]; mov eax,sys; fnstsw ax   (AX = x87 status word, EAX = (sys & 0xFFFF0000) | status)
// if (not C0 xor C2 in AH)  goto done;                       // test ah,5 ; jp: the compare was not "less", EAX = (sys & 0xFFFF0000) | status
// mov [this+0x173],0xBF800000;
// eax = obj->vt[0x1FC](1)  (ECX = obj, EAX = the x87 EAX above at the call)  ;  mov [this+0x16B],0 ;  EAX = the callee's result
//
// The compare is executed in an __asm block (FSUB, FST and FCOMP on the live FPU, precision as the game set it). The virtual callee's class is not known, so
// it is called through a naked thunk that preloads ECX and EAX (ZMoveOnSpline_vf188_Vt1). Verified in the function lab (tests/lab/ZMoveOnSpline_vf188.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;
using h2::wr;

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; push a1 ; call edx ; ret 16   -- __thiscall callee with one stack argument (RET 4), EAX preloaded.
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf188_Vt1(uintptr_t fn, const void* obj, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf188(void* self, uint32_t entryEax) {
    const void* const obj = rdp(self, 0x16B);
    if (obj == nullptr) return entryEax;                        // test ecx,ecx ; jz: EAX untouched
    void* const selfP = self;
    const void* const sysP = h2::gp(0x006A8C64);
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);
    uint32_t eaxAfter;                                          // EAX after fnstsw: (sys & 0xFFFF0000) | status word
    __asm {
        mov    ecx, selfP
        mov    edx, sysP
        fld    dword ptr [ecx + 0x173]
        fsub   dword ptr [edx + 0x40]
        fst    dword ptr [ecx + 0x173]
        fcomp  dword ptr [kv]
        mov    eax, sysP
        fnstsw ax
        mov    eaxAfter, eax
    }
    const uint32_t t = (eaxAfter >> 8) & 0x5u;                  // test ah,5 ; jp: continue only when exactly one of C0 / C2 is set (less than)
    if (t != 1u && t != 4u) return eaxAfter;
    wr<uint32_t>(self, 0x173, 0xBF800000u);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    const uint32_t r = ZMoveOnSpline_vf188_Vt1(reinterpret_cast<uintptr_t>(vt[0x1FC / 4]), obj, eaxAfter, 1u);
    wr<uint32_t>(self, 0x16B, 0u);
    return r;
}

} // namespace h2::impl
