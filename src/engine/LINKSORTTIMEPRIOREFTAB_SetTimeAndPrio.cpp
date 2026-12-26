// LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio -- 0x005AFB10 -- reftab.cpp: add a record to a sorted (time / priority) link table: ask the table for a free slot for key rec[0] with the two extra values,
// copy the record's payload into it, then notify the table.
//
//   uint32_t __thiscall LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio(void* this, const uint32_t* rec, uint32_t time, uint32_t prio);   // RET 12; EAX = the result of the final virtual call
//
//   slot = this->vf32(rec[0], time, prio);                // `push ecx(prio) ; mov ecx,[ebp] ; push edx(time) ; push ecx(rec[0]) ; call [eax+0x80]` (EAX = vtable of this at the call)
//   n = [this+0x18] * 4 - 0x10;                           // payload bytes (32-bit; a stride < 4 would make it huge: the original would copy to the end of memory)
//   copy `rec` -> (slot - 4), n bytes                     // `sub eax,4 ; rep movsd (n >> 2) ; rep movsb (n & 3)`: forward; n is always a multiple of 4 so the byte tail is always empty
//   return this->vf8(rec);                                // `mov edx,[ebx] ; push ebp ; call [edx+0x20]` (EAX = n at the call; RET value = the callee's EAX)
//
// Callee-EAX rule: both virtual calls go through naked preload thunks. Slots 32 (0x80/4) and 8 (0x20/4) of the vtable stored in [this]; the class is LINKSORTTIMEPRIOREFTAB (a LINKSORTREFTAB
// subclass; slot = (address read - the stored vtable) / 4, the stored vtable address is not visible in this function: read from the object). Argument order in the asm: the three pushes
// are rec[0] (last pushed, first C argument), time (arg 2), prio (arg 3).
// Verified in the function lab (tests/lab/LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv, three stack arguments popped by the callee).
__declspec(naked) uint32_t __stdcall LSTP_Call3(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
// fn(ecx = ecxv, eax = eaxv, one stack argument popped by the callee).
__declspec(naked) uint32_t __stdcall LSTP_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t LSTP_Slot(uint32_t vt, uint32_t off) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), off); }
} // namespace

uint32_t __fastcall LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio(void* self, void* /*edx*/, const uint32_t* rec, uint32_t time, uint32_t prio) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t key = rec[0];
    const uint32_t slot = LSTP_Call3(LSTP_Slot(vt, 0x80), me, vt, key, time, prio);
    const uint32_t n = h2::rd<uint32_t>(self, 0x18) * 4u - 0x10u;
    uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(slot - 4u));
    const uint8_t* src = reinterpret_cast<const uint8_t*>(rec);
    for (uint32_t i = 0; i < (n >> 2); ++i) {
        h2::wr<uint32_t>(dst, i * 4u, h2::rd<uint32_t>(src, i * 4u));
    }
    for (uint32_t i = (n >> 2) * 4u; i < (n >> 2) * 4u + (n & 3u); ++i) dst[i] = src[i];
    vt = h2::rd<uint32_t>(self, 0);
    return LSTP_Call1(LSTP_Slot(vt, 0x20), me, n, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));   // EAX at this call = n (`mov eax,ecx` before the copy; the loads use EDX)
}

} // namespace h2::impl
