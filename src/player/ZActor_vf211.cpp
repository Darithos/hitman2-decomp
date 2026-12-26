// ZActor::vf211 -- 0x004653B0 -- call vf32(a1, src); unless vf182 is true, copy the three dwords at `src` to this+0x57C / +0x580 / +0x584.
//
//   uint32_t __thiscall ZActor_vf211(ZActor* this, uint32_t a1, const void* src);                      // RET 8; RETURNS what the original leaves in EAX (callers use it)
//
// this.vf32(a1, src);  if (this.vf182() & 0xFF) return;  this->0x57C = src[0];  this->0x580 = src[1];  this->0x584 = src[2];       // interleaved read / write
// EAX: early return = the FULL EAX of the vf182 call (AL tested, upper bytes kept); otherwise src[0] as read BEFORE the stores (the original keeps it in EAX; ECX/EDX
// carry src[1] / src[2]), so it is not re-read if the stores overlap `src`.
//
// EAX AT THE TWO VIRTUAL CALLS (callee-leak fix): a virtual method can return after writing only AL (0x0047F510, the slot-182 target of ZActor-family classes, is
// `mov al,[ecx+0x70] ; ret`) or without writing EAX at all, which hands the CALLER's EAX back. The original reaches the calls with
//   vf32(a1, src):  EAX = the vtable pointer (`mov eax,[esi]`, used to address the call),
//   vf182():        EAX = the result of the vf32 call (nothing writes EAX between the two calls: `mov edx,[esi] ; mov ecx,esi`),
// and the function returns the vf182 EAX straight away when AL != 0. A plain C++ vcall returns whatever EAX the compiler happened to hold, so both calls go through naked
// thunks (ZActor_vf211_CallEax2 / ZActor_vf211_CallEax0) that load ECX, EAX and the stack arguments like the original; the vf32 result is fed to the vf182 thunk as its EAX.
//
// Verified in the function lab (tests/lab/ZActor_vf211.cpp), full EAX compared; both slot mocks are naked EAX pass-throughs that sometimes return without writing EAX,
// sometimes write only AL, sometimes write all of EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall method without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZActor_vf211_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZActor_vf211_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t vslot(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
} // namespace

uint32_t __fastcall ZActor_vf211(void* self, void* /*edx*/, uint32_t a1, const void* src) {
    const uint32_t vt = rd<uint32_t>(self, 0);                                                             // mov eax,[esi]: also the EAX at the vf32 call
    const uint32_t r32 = ZActor_vf211_CallEax2(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 32u * 4u), u32(self), vt, a1, u32(src));
    const uint32_t r = ZActor_vf211_CallEax0(vslot(self, 182), u32(self), r32);                            // EAX at the vf182 call = the vf32 result
    if (r & 0xFFu) return r;
    const uint32_t v0 = rd<uint32_t>(src, 0x0);
    wr<uint32_t>(self, 0x57C, v0);
    wr<uint32_t>(self, 0x580, rd<uint32_t>(src, 0x4));
    wr<uint32_t>(self, 0x584, rd<uint32_t>(src, 0x8));
    return v0;
}

} // namespace h2::impl
