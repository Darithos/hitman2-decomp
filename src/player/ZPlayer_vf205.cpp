// ZPlayer vtable slot 205 -- 0x0045C390 -- run the base handler 0x00483EE0, then call virtual slot 8 of every non-null entry of the "hands" array, last entry first.
//
//   uint32_t __thiscall ZPlayer_vf205(ZPlayer* this);                          // RET; EAX = the result of the LAST slot-8 call that was made, else the entry count (see below)
//
// callThis(0x00483EE0, this);                                                 // __thiscall, RET 0 (ZLNKWHANDS' own handler); its result is overwritten
// n = this->dword[0x9B5];                                                     // read ONCE (the loop does not re-read it)
// for (i = n; i != 0; --i) { o = this->dword[0x9B9 + 4*i]; if (o) o.vf8(); }  // byte offset 0x9B9+4*i: this+0x9B9+4n first, this+0x9BD last (vf083 visits the same entries in ascending order); the pointer is read right before each call
//
// EAX AT THE RET: `mov eax,[esi+0x9b5]` loads the count, then every call is `mov eax,[ecx] ; call [eax+0x20]` -- the callee's result stays in EAX, and when an entry is null
// EAX is left alone. So EAX = the last slot-8 result, or the count when no call was made (count 0 returns 0). A callee that writes no EAX would hand back the vtable pointer
// (EAX at the call), so the call goes through a small inline-asm helper that loads EAX = [obj] exactly like the original (CallSlot8Eax).
// Verified in the function lab (tests/lab/ZPlayer_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; call [eax + 0x20] -- virtual slot 8, no stack arguments, EAX = the vtable pointer at the call; returns the callee's EAX as it is.
__declspec(noinline) uint32_t CallSlot8Eax(void* obj) {
    uint32_t r;
    __asm {
        mov  ecx, obj
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x20]
        mov  r, eax
    }
    return r;
}
} // namespace

uint32_t __fastcall ZPlayer_vf205(void* self, void* /*edx*/) {
    h2::callThis<void>(0x00483EE0, self);
    const uint32_t count = rd<uint32_t>(self, 0x9B5);
    uint32_t eax = count;
    if (count == 0) return eax;
    uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + count * 4u + 0x9B9u;
    for (uint32_t n = count; n != 0; --n, p -= 4u) {
        void* const o = rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
        if (o != nullptr) eax = CallSlot8Eax(o);
    }
    return eax;
}

} // namespace h2::impl
