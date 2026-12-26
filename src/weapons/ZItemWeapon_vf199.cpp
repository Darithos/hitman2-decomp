// ZItemWeapon vtable slot 199 -- 0x00475BD0 -- a float obtained from the object that slot 203 returns, plus the float at this->+0x82.
//
//   float __thiscall ZItemWeapon_vf199(ZItemWeapon* this);                   // RET, result in ST0; EAX at the RET is described below
//
// p = vcall(this, slot 203);  f = vcall<float>(p, slot 204);  return f + (float at this->+0x82)   (the sum is done at x87 precision).
//
// EAX AT THE RET (review fix, eax audit; HOOKED in the played set): the result is the float in ST0, but the original also leaves a definite EAX, and the real callees leak it:
//   * `MOV EAX,[ESI] ; CALL [EAX+0x32C]`  -- EAX = the vtable pointer at the slot-203 call (the real method, 0x00475C10, is `mov eax,[ecx] ; jmp [eax+0x2C4]`);
//   * `MOV EDX,[EAX] ; MOV ECX,EAX ; CALL [EDX+0x330]` -- EAX = ECX = p at the slot-204 call. p is the weapon TEMPLATE (slot 203 -> slot 177 = 0x004742F0 resolves it), whose slot 204 is
//     0x004759C0 (ZItemTemplateWeapon / ZHM2ItemTemplateWeapon: `fld [ecx+0xC8] ; ret`): it never writes EAX, so the ORIGINAL leaves EAX = p at its RET (`FADD [ESI+0x82]` and `POP ESI` do
//     not touch EAX). Other slot-204 methods (0x00475C20 `mov al,[ecx+0xEE]`, the bare `ret` 0x00403FE0 ...) would leave p with AL replaced / p as well.
// Callers of a float getter read ST0, but a C++ call returns whatever EAX the compiler held, so both calls go through naked thunks that preload ECX and EAX like the original
// (ZItemWeapon_vf199_CallEax0 for the slot-203 call, ZItemWeapon_vf199_CallAdd for the slot-204 call). CallAdd also contains the `FADD dword ptr [this+0x82]` and the RET so that the
// callee's EAX reaches the end of this function untouched (a C++ epilogue could clobber it) and so that the sum is the original's x87 instruction (no float spill in between).
//
// Verified in the function lab (tests/lab/ZItemWeapon_vf199.cpp): ST0 compared as before, and the full EAX at the RET compared through a capture wrapper; the slot mocks are naked EAX
// pass-through stubs.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall method without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf199_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
// mov ecx, p ; mov eax, p ; call fn ; fadd dword ptr [self + 0x82] ; ret   -- the slot-204 getter (float in ST0, no stack arguments). The callee's EAX is left untouched.
// `self` is re-read from the stack AFTER the call (like the original's FADD [ESI+0x82], the field is read after the call); the callee pops nothing but its return address.
__declspec(naked) float __stdcall ZItemWeapon_vf199_CallAdd(uintptr_t fn, uint32_t p, uint32_t self) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // p
        mov  eax, ecx                   // EAX = p
        call edx
        mov  edx, [esp + 12]            // self
        fadd dword ptr [edx + 0x82]
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// The method pointer in slot `slot` of the vtable at address `vt`.
inline uintptr_t slotOf(uint32_t vt, unsigned slot) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

float __fastcall ZItemWeapon_vf199(void* self, void* /*edx*/) {
    const uint32_t vt = rd<uint32_t>(self, 0);                                           // MOV EAX,[ESI]: also the EAX at the slot-203 call
    const uint32_t p = ZItemWeapon_vf199_CallEax0(slotOf(vt, 203), u32(self), vt);       // the object slot 203 returns, EAX = full result
    const uint32_t pvt = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);   // MOV EDX,[EAX]
    return ZItemWeapon_vf199_CallAdd(slotOf(pvt, 204), p, u32(self));
}

} // namespace h2::impl
