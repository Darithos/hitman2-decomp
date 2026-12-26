// ZHitmanActionTriggerRemoteBomb_Execute -- 0x00526680 -- Execute of ZHitmanActionTriggerRemoteBomb (vtable slot, data xref 0x006593D0): ask the owner this+0xC (virtual 133, +0x214) for an object,
// passing the hitman this+0x10 and two of its int fields converted to float, then call 0x0047B880 on the result with 15.0f, 0x00528210 and 0. Returns "done" in AL.
//
//   uint32_t __thiscall ZHitmanActionTriggerRemoteBomb_Execute(void* this);   // plain RET, no stack argument; EAX = (r & 0xFFFFFF00) | 1  (`mov al,1`: bits 8..31 = what 0x0047B880 left)
//
//   hm  = this[+0x10];   owner = this[+0xC];
//   r0  = owner->vf133(hm, 1, (float)(int)hm[+0x60], (float)(int)hm[+0x64], 1.0f);      // call [vt+0x214]: pushes 1.0f (0x3F800000), the two floats (FILD+FSTP: round to float), 1, hm; RET 0x14;
//                                                                                        // EAX at the call = hm (`mov eax,[eax+0x10]`); the result becomes ECX
//   r   = 0x0047B880(r0, 15.0f (0x41700000), 0x00528210, 0);                            // __thiscall (ECX = r0), three stack arguments (RET 0xC), SEH frame inside (mocked in the lab)
//   return (r & 0xFFFFFF00) | 1;
//
// x87: the original loads each int with FILD and stores it with FSTP float, leaving the FPU stack empty; the same conversion is a correctly rounded int -> float (the store rounds to 24 bits whatever the
// precision control says). EAX: 0x0047B880 overwrites EAX first (`mov eax,fs:[0]`) and ends in `sub eax,4` (full EAX), so it never hands back the caller's EAX; the vcall result is only the next receiver (ECX)
// but still goes through a naked preload thunk (EAX = hm at the call) like the original.
// Verified in the function lab (tests/lab/ZHitmanActionTriggerRemoteBomb_Execute.cpp): naked EAX pass-through mock on slot 133 with 5 stack arguments, float bits compared. Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push 0x3F800000 ; push xbits ; push ybits ; push 1 ; push eax ; call [edx+0x214]      (ECX = owner, EAX = hm at the call; the callee pops its 20 bytes)
__declspec(naked) uint32_t __stdcall RemoteBomb_Call214(void* /*owner*/, void* /*hm*/, uint32_t /*ybits*/, uint32_t /*xbits*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x3F800000
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push 1
        push eax
        call dword ptr [edx + 0x214]
        ret  16
    }
}
uint32_t IntToFloatBits(uint32_t v) {
    const float f = static_cast<float>(static_cast<int32_t>(v));
    uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}
} // namespace

uint32_t __fastcall ZHitmanActionTriggerRemoteBomb_Execute(void* self, void* /*edx*/) {
    void* const owner = h2::rdp(self, 0x0C);
    void* const hm = h2::rdp(self, 0x10);
    const uint32_t xbits = IntToFloatBits(h2::rd<uint32_t>(hm, 0x64));
    const uint32_t ybits = IntToFloatBits(h2::rd<uint32_t>(hm, 0x60));
    const uint32_t r0 = RemoteBomb_Call214(owner, hm, ybits, xbits);
    const uint32_t r = h2::callThis<uint32_t>(0x0047B880, reinterpret_cast<void*>(static_cast<uintptr_t>(r0)), 0x41700000u, 0x00528210u, 0u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
