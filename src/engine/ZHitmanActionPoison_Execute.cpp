// ZHitmanActionPoison_Execute -- 0x00522470 -- Execute of ZHitmanActionPoison (zhitman2actions.cpp): when the hitman at this+8 answers its virtual slot 115 (+0x1CC) for the flag 0x2003E8 with
// a non-zero AL, set the byte hm[+0x115F] = 1; then ask the hitman (virtual 135, +0x21C) for an object with (this[+0xC], 1) and call 0x0047B880 on it twice (14.0f, then 80.0f), both with
// the callback address 0x00528210 and 0. Returns "done" in AL.
//
//   uint32_t __thiscall ZHitmanActionPoison_Execute(void* this);   // plain RET, no stack argument; EAX = (r2 & 0xFFFFFF00) | 1  (`mov al,1`: bits 8..31 = what the second 0x0047B880 left)
//
//   hm = this[+8];
//   if ((uint8_t) hm->vf115(0x2003E8)) hm = this[+8], hm[+0x115F] = 1;                // call [vt+0x1CC], ONE stack argument (RET 4), EAX = the vtable pointer at the call; only AL is tested
//   hm = this[+8];  id = this[+0xC];
//   o  = hm->vf135(id, 1);                                                             // call [vt+0x21C]: pushes 1, then id (C order: id, 1); RET 8; EAX = id at the call; the result is the receiver
//   0x0047B880(o /*ECX*/, 14.0f (0x41600000), 0x00528210, 0);                          // __thiscall, RET 0xC, writes all of EAX on its only path (result dead)
//   r2 = 0x0047B880(o /*ECX*/, 80.0f (0x42A00000), 0x00528210, 0);
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x0047B880 overwrites EAX first and ends in `sub eax,4` (full EAX): a plain call keeps it. The two virtual calls go through naked preload thunks (EAX = the vtable pointer / id at the
// call) because a slot target may leave EAX untouched (the result of slot 135 becomes the receiver ECX of the next calls; AL of slot 115 is tested).
// Verified in the function lab (tests/lab/ZHitmanActionPoison_Execute.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,hm ; mov eax,[ecx] ; push 0x2003E8 ; call [eax+0x1CC]       (EAX = the vtable pointer at the call; the callee pops 4 bytes)
__declspec(naked) uint32_t __stdcall Poison_Call1CC(void* /*hm*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x2003E8
        call dword ptr [eax + 0x1CC]
        ret  4
    }
}
// mov ecx,hm ; mov edx,[ecx] ; mov eax,id ; push 1 ; push eax ; call [edx+0x21C]       (EAX = id at the call; the callee pops 8 bytes)
__declspec(naked) uint32_t __stdcall Poison_Call21C(void* /*hm*/, uint32_t /*id*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 1
        push eax
        call dword ptr [edx + 0x21C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionPoison_Execute(void* self, void* /*edx*/) {
    void* hm = h2::rdp(self, 0x08);
    const uint32_t f = Poison_Call1CC(hm);
    if ((f & 0xFFu) != 0) {
        hm = h2::rdp(self, 0x08);
        h2::wr<uint8_t>(hm, 0x115F, 1);
    }
    hm = h2::rdp(self, 0x08);
    const uint32_t id = h2::rd<uint32_t>(self, 0x0C);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(Poison_Call21C(hm, id)));
    h2::callThis<uint32_t>(0x0047B880, o, 0x41600000u, 0x00528210u, 0u);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0047B880, o, 0x42A00000u, 0x00528210u, 0u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
