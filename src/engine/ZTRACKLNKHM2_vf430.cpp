// ZTRACKLNKHM2 vtable slot 430 -- 0x0050CA90 -- test the result of a virtual call on the member object of g_pSysInterface+0x98 (+0xAD8): AL = (result != 0).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf430(ZTRACKLNKHM2* this);   // RET; `this` is not used
//
// sys = [0x006A8C64];                                       // g_pSysInterface (global POINTER, used unchecked); EAX = sys
// obj = sys->0x98->0xAD8;                                   // ECX (two pointer loads)
// r = obj.vf144(0x0068E298 /*address of a global*/, 0);     // call [edx+0x240]: __thiscall, 2 stack args (RET 8); EAX = the result
// return (r & 0xFFFFFF00) | (r != 0);                       // test eax,eax; setnz al: only AL is written, the callee's bits 8..31 stay
//
// Callee-EAX: the receiver's class is unknown (loaded through pointers) and a callee may return without writing EAX; then the result is the EAX the original
// had at the call (sys, the value of [0x6A8C64]). The call goes through the naked thunk TrkCallEax2, which preloads ECX and EAX like the original.
// The address of 0x0068E298 is passed as an ARGUMENT (not accessed), so it is not a declared fixture. Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx  -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall TrkCallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, dword ptr [esp + 12]
        mov  ecx, dword ptr [esp + 16]
        mov  eax, dword ptr [esp + 20]
        call edx
        ret  20
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    const void* const vt = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0)));
    return static_cast<uintptr_t>(h2::rd<uint32_t>(vt, slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf430(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);                                       // mov eax,[0x6A8C64]: EAX = sys until the call
    void* const obj = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);                       // mov ecx,[eax+0x98]; mov ecx,[ecx+0xad8]
    const uint32_t r = TrkCallEax2(slotFn(obj, 144), ptrBits(obj), ptrBits(sys),  // mov edx,[ecx]; call [edx+0x240]
                                   ptrBits(h2::gaddr(0x0068E298)), 0u);          // push 0x68E298 (address of a global); push 0
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);                             // setnz al
}

} // namespace h2::impl
