// CHM2Button vtable slot 212 -- 0x00533D90 -- follow a chain of three virtual calls from this and convert the geometry reference at +0xA0 of the last object with the helper object.
//
//   uint32_t __thiscall CHM2Button_vf212(CHM2Button* this);       // plain RET; EAX = the result of 0x00424330 (GeomRefToPtr)
//
// a = this.vf0();                                                 // call [vtable+0x00], no args, result = object
// b = a.vf170();                                                  // call [vtable+0x2A8], no args
// c = b.vf203();                                                  // call [vtable+0x32C], no args
// ref = [c + 0xA0];
// return 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, ref);          // g_pSysInterface read AFTER the three calls (global POINTER, unchecked)
// Callee-EAX: each virtual result is USED as the next object (`mov edx,[eax]`), and EAX at the call is the vtable pointer (first call) / the receiver (the others). A callee that returns
// without writing EAX hands that value on, so the three calls go through naked preload thunks (ECX = receiver, EAX = what the original had in EAX). The final result is 0x00424330,
// `mov ecx,[ecx+4]; jmp 0x00428470`: full EAX on both paths, so a plain call keeps it.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/CHM2Button_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall CHM2Button_vf212_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* asPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(asPtr(h2::rd<uint32_t>(obj, 0)), slot * 4));
}
} // namespace

uint32_t __fastcall CHM2Button_vf212(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0);                                              // mov eax,[ecx]: the vtable pointer
    eax = CHM2Button_vf212_CallEax0(slotFn(self, 0), ptrBits(self), eax);                  // call [eax]
    const void* a = asPtr(eax);
    eax = CHM2Button_vf212_CallEax0(slotFn(a, 170), ptrBits(a), eax);                      // mov edx,[eax]; mov ecx,eax; call [edx+0x2A8]
    const void* b = asPtr(eax);
    eax = CHM2Button_vf212_CallEax0(slotFn(b, 203), ptrBits(b), eax);                      // call [edx+0x32C]
    const uint32_t ref = h2::rd<uint32_t>(asPtr(eax), 0xA0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
