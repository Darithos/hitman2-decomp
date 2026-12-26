// ZPlayer::vf199 -- 0x0045C2F0 -- when bit 0x1000 of the second argument is set, look an object up with vf386 and call its vf7.
//
//   uint32_t __thiscall ZPlayer_vf199(ZPlayer* this, uint32_t a, uint32_t flags);                     // RET 8 (the first argument is not used); EAX: see below, callers use it
//
// if (flags & 0x1000) { o = this.vf386(*(uint32_t*)(this + 0x9B1));  return o.vf7(); }                // EAX = the EAX after the vf7 call (see below)
// else return flags;                                                                                // EAX = arg2 unchanged (the original loads it into EAX for the test and never overwrites it)
//
// EAX AT THE vf7 CALL (HOOKED in the played set; fixed 2026-10-11): the original reaches `CALL [EDX+0x1C]` with EAX = o (the vf386 result: `MOV EDX,[EAX]` / `MOV ECX,EAX` do not touch it) and
// the call is the last instruction that writes EAX. vf7 is a virtual method of an object of unknown class and the common slot-7 method (0x0043BC70, shared by ~90 classes) has early exits
// (`je 0x43BC8F ; ret`) that never write EAX, which hands o back as the function's result. A plain C++ vcall returns whatever EAX the compiler had, so the call goes through a small naked thunk
// (ZPlayer_vf199_CallVf7) that loads ECX = EAX = o and reads the vtable from EAX into EDX, exactly like the original.
// (vf386 of ZPlayer / ZHITMAN2, 0x0045F5D0, writes EAX completely, so its result o is the same however it is called.)
// Verified in the function lab (tests/lab/ZPlayer_vf199.cpp), full EAX compared; the vf7 mock is a naked EAX pass-through that sometimes writes no / only the low byte of EAX.
// (MSVC 2022 /O2 happens to keep EAX = o across a plain `vcall` here -- it loads the vtable into EDX -- so the lab does not fail on a plain call by itself; the thunk makes the
// result independent of code generation. A deliberately wrong preload, e.g. EAX = the vtable pointer, does fail the lab.)
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, ecx ; mov edx, [eax] ; call [edx + 0x1C]   (vtable slot 7, __thiscall, no stack arguments, plain RET; this thunk pops its own dword)
__declspec(naked) uint32_t __stdcall ZPlayer_vf199_CallVf7(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x1C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf199(void* self, void* /*edx*/, uint32_t /*a*/, uint32_t flags) {
    if ((flags & 0x1000u) == 0) return flags;
    void* const obj = h2::vcall<void*>(self, 386, rd<uint32_t>(self, 0x9B1));
    return ZPlayer_vf199_CallVf7(obj);
}

} // namespace h2::impl
