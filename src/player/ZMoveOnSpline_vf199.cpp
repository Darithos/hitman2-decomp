// ZMoveOnSpline vtable slot 199 -- 0x005934D0 -- pick a random index below the count of the object at this+0xE2 and hand it to that object (vtable slot 12).
//
//   uint32_t __thiscall ZMoveOnSpline_vf199(ZMoveOnSpline* this);            // plain RET; EAX = see below
//
// n = (int)this->0xE2.vf5();                                     // vtable +0x14, no stack args; signed
// if (n <= 0) return 0;                                          // `xor eax,eax`
// v = [0x006A8C64].vf72(&0x006963CC, 0x35F);                     // g_pSysInterface (global POINTER, used unchecked); receiver = the system object itself, vtable +0x120, 2 stack args
//                                                                //  (address of a .data global = a source-file name; 0x35F = a line number): a random number, signed
// rem = v % n;                                                   // cdq ; idiv edi: signed remainder (n > 0, so no overflow)
// return this->0xE2.vf12(rem);                                   // this->0xE2 is RE-READ after the call; vtable +0x30, 1 stack arg; EAX = the method's result
// Callee-EAX: the final virtual call's receiver is a loaded pointer (any class). The original has EAX = [ecx] (the receiver's vtable pointer) when it calls, so a slot-12 method that returns without
// writing EAX hands that vtable pointer back; the call therefore goes through a naked thunk that preloads ECX, EAX (and EDX = the argument) like the original, and the lab mock is a naked pass-through
// that sometimes returns its entry EAX unchanged. (The audit finds no leaky slot-12 target among the known classes.) The vf5 and vf72 results are consumed as full registers.
// Global read: 0x006A8C64 (pointer, read once). 0x006963CC is passed as an ADDRESS (h2::gaddr). Verified in the function lab (tests/lab/ZMoveOnSpline_vf199.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; mov edx, arg ; push arg ; call [eax+0x30]   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf199_CallVf12(void* obj, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        push edx
        call dword ptr [eax + 0x30]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf199(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0xE2);
    const int32_t n = static_cast<int32_t>(h2::vcall<uint32_t>(obj, 5));
    if (n <= 0) return 0u;
    void* const sys = h2::gp(0x006A8C64);
    const int32_t v = static_cast<int32_t>(h2::vcall<uint32_t>(sys, 72, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006963CC))), 0x35Fu));
    const uint32_t rem = static_cast<uint32_t>(v % n);
    void* const obj2 = h2::rdp(self, 0xE2);
    return ZMoveOnSpline_vf199_CallVf12(obj2, rem);
}

} // namespace h2::impl
