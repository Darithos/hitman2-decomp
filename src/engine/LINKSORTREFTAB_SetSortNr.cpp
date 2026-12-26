// LINKSORTREFTAB_SetSortNr -- 0x005AF850 -- reftab.cpp: add a record to a sorted link table: ask the table for a free slot for key rec[0] (sort number arg2), copy the record's payload into it,
// then notify the table.
//
//   uint32_t __thiscall LINKSORTREFTAB_SetSortNr(void* this, const uint32_t* rec, uint32_t sortNr);   // RET 8; EAX = the result of the final virtual call
//
//   slot = this->vf32(rec[0], sortNr, 0);                // `push 0 ; push ecx(sortNr) ; push edx(rec[0]) ; call [eax+0x80]` (EAX = vtable of this at the call; the result is the slot pointer)
//   n = [this+0x18] * 4 - 0x10;                          // payload bytes: `lea ecx,[ecx*4-0x10]` (32-bit; a stride < 4 would make this huge: the original would copy to the end of memory)
//   copy `rec` -> (slot - 4), n bytes                    // `sub eax,4 ; rep movsd (n >> 2) ; rep movsb (n & 3)`: forward copy, n is always a multiple of 4 so the byte tail is always empty
//   return this->vf8(rec);                               // `mov eax,[ebx] ; push ebp ; call [eax+0x20]` (EAX = vtable of this at the call; RET value = the callee's EAX)
//
// Callee-EAX rule: both virtual calls go through naked preload thunks (the first call's result is a destination pointer; the second one's is returned).
// Slots 32 (0x80/4) and 8 (0x20/4) of the vtable stored in [this]; the class is LINKSORTREFTAB (constructor 0x005AF5A0 stores vtable 0x0065F098: slot = (address read - 0x0065F098) / 4).
// The queue size (77) includes nothing but code (ends at the RET); the `rep movs` pair is kept as C++ loops (a dword loop; the byte tail is dead as shown above).
// Verified in the function lab (tests/lab/LINKSORTREFTAB_SetSortNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv, three stack arguments popped by the callee).
__declspec(naked) uint32_t __stdcall LSRS_Call3(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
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
__declspec(naked) uint32_t __stdcall LSRS_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t LSRS_Slot(uint32_t vt, uint32_t off) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), off); }
} // namespace

uint32_t __fastcall LINKSORTREFTAB_SetSortNr(void* self, void* /*edx*/, const uint32_t* rec, uint32_t sortNr) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t key = rec[0];
    uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t slot = LSRS_Call3(LSRS_Slot(vt, 0x80), me, vt, key, sortNr, 0u);
    const uint32_t n = h2::rd<uint32_t>(self, 0x18) * 4u - 0x10u;
    uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(slot - 4u));
    const uint8_t* src = reinterpret_cast<const uint8_t*>(rec);
    for (uint32_t i = 0; i < (n >> 2); ++i) {
        h2::wr<uint32_t>(dst, i * 4u, h2::rd<uint32_t>(src, i * 4u));
    }
    for (uint32_t i = (n >> 2) * 4u; i < (n >> 2) * 4u + (n & 3u); ++i) dst[i] = src[i];
    vt = h2::rd<uint32_t>(self, 0);
    return LSRS_Call1(LSRS_Slot(vt, 0x20), me, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));
}

} // namespace h2::impl
