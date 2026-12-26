// ZFollowGeom_Load -- 0x0049BC10 -- load (vtable slot at 0x0064CCF4): clear flag bit 6, register the value of virtual slot 9 via 0x0049BBF0, and read three floats (this->0x76) from the stream.
//
//   uint32_t __thiscall ZFollowGeom_Load(void* this, void* stream);   // RET 4; EAX = (result of 0x0042BEA0 & 0xFFFFFF00) | 1  (`mov al,1`: only AL is written)
//
//   dword[this + 8] &= 0xFFFFFFBF;
//   v = this->vf9();                           // [eax+0x24], ECX = this, no stack argument (RET 0); EAX = the vtable pointer at the call; its result is passed on
//   0x0049BBF0(this /*ECX*/, v);               // __thiscall, 1 stack argument, RET 4; result dead (it ends `mov al,1`)
//   r = 0x0042BEA0(stream /*ECX*/, this + 0x76);   // stream operator>> (float[3]): __thiscall, 1 stack argument, RET 4, ends `mov eax,esi` (= the stream): all of EAX
//   return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE VIRTUAL CALL (callee-EAX rule): vf9's result is the argument of the next call; the slot target may return without writing EAX, which hands back the EAX it was called with =
// this's VTABLE POINTER (`mov eax,[esi]` right before `call [eax+0x24]`). The call goes through a naked thunk that enters it with ECX = this and EAX = that pointer (read before the flag
// store, like the original); the slot is read from that vtable pointer. The final `mov al,1` leaves the upper 24 bits of 0x0042BEA0's result (a plain call: it writes all of EAX).
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `mov ecx,[esp+8]` = the stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZFollowGeom_Load.cpp): the slot-9 mock is a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method without stack arguments (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZFollowGeom_Load_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZFollowGeom_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t vptr = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vptr)), 0x24);
    const uint32_t v = ZFollowGeom_Load_CallThisEax0(fn, u32(self), vptr);
    h2::callThis<uint32_t>(0x0049BBF0, self, v);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BEA0, stream, u32(static_cast<uint8_t*>(self) + 0x76));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
