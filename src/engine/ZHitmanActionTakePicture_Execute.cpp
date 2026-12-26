// ZHitmanActionTakePicture_Execute -- 0x005264D0 -- Execute of ZHitmanActionTakePicture (zhitman2actions.cpp): ask the object at this+0xC (virtual 133, +0x214) for an object, passing the hitman
// this+8 and the int difference hm[+0x64] - hm[+0x60] converted to float, then call 0x0047B880 on the result with 15.0f, 0x00528210 and 0. Returns "done" in AL.
//
//   uint32_t __thiscall ZHitmanActionTakePicture_Execute(void* this);   // plain RET, no stack argument; EAX = (r & 0xFFFFFF00) | 1  (`mov al,1`: bits 8..31 = what 0x0047B880 left)
//
//   owner = this[+0xC];  hm = this[+8];
//   r0  = owner->vf133(hm, 1, 0, (float)(int)(hm[+0x64] - hm[+0x60]), 1.0f);          // call [vt+0x214]: pushes 1.0f (0x3F800000), the float (FILD+FSTP: round to float), 0, 1, hm; RET 0x14;
//                                                                                      // EAX at the call = hm (`mov eax,[eax+0x8]`); the result becomes ECX; the vtable is read before the pushes
//   r   = 0x0047B880(r0, 15.0f (0x41700000), 0x00528210, 0);                          // __thiscall (ECX = r0), three stack arguments (RET 0xC), SEH frame inside (mocked in the lab)
//   return (r & 0xFFFFFF00) | 1;
//
// x87: the original loads the int difference with FILD and stores it with FSTP float; the same conversion is a correctly rounded int -> float (the store rounds to 24 bits whatever the precision
// control says). Same shape as ZHitmanActionTriggerRemoteBomb_Execute. EAX: 0x0047B880 overwrites EAX first and ends in `sub eax,4` (full EAX); the slot-133 result is only the next receiver (ECX)
// but goes through a naked preload thunk (EAX = hm at the call) like the original.
// Verified in the function lab (tests/lab/ZHitmanActionTakePicture_Execute.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,owner ; mov edx,[ecx] ; push 0x3F800000 ; push fbits ; push 0 ; push 1 ; push eax(=hm) ; call [edx+0x214]      (the callee pops its 20 bytes)
__declspec(naked) uint32_t __stdcall TakePicture_Call214(void* /*owner*/, void* /*hm*/, uint32_t /*fbits*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x3F800000
        push dword ptr [esp + 16]
        push 0
        push 1
        push eax
        call dword ptr [edx + 0x214]
        ret  12
    }
}
uint32_t TakePicture_IntToFloatBits(uint32_t v) {
    const float f = static_cast<float>(static_cast<int32_t>(v));
    uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}
} // namespace

uint32_t __fastcall ZHitmanActionTakePicture_Execute(void* self, void* /*edx*/) {
    void* const owner = h2::rdp(self, 0x0C);
    void* const hm = h2::rdp(self, 0x08);
    const uint32_t hi = h2::rd<uint32_t>(hm, 0x64);
    const uint32_t lo = h2::rd<uint32_t>(hm, 0x60);
    const uint32_t r0 = TakePicture_Call214(owner, hm, TakePicture_IntToFloatBits(hi - lo));
    const uint32_t r = h2::callThis<uint32_t>(0x0047B880, reinterpret_cast<void*>(static_cast<uintptr_t>(r0)), 0x41700000u, 0x00528210u, 0u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
