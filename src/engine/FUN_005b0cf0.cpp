// FUN_005b0cf0 -- 0x005B0CF0 -- ccom.cpp: look up the record named `name` (virtual call), check that its type has flag 0x2 (else report through g_pSysCom), copy the record's payload out.
//
//   uint32_t __thiscall FUN_005b0cf0(CCom* this, const char* name, void* dst);    // RET 8
//
//   rec = this->vf44(name, 0);                      // slot 44 = call [vtable+0xB0]; vtable = whatever `this` holds (receiver class unknown, slot 44 pops 8 here: two pushes, no add esp)
//   if (rec == 0) return 0;                         // EAX = the callee's result = 0 (the `test ebx,ebx; jnz` leaves EAX == EBX == 0), so a plain 0 is exact
//   if (!(rec->type->flags & 0x02))                 // rec->+4 = type block, type +0x10 = flags byte
//       diag: obj = *(g_pSysCom via the .rdata constant 0x006643D0);  (*obj)->vf9_cdecl(obj, 0x00699938 (an address-of .data), name);   // `add esp,0xC`, result ignored
//   n = rec->+8; src = rec + rec->+0 + 0xC; copy n bytes src -> dst: `rep movsd` n/4 dwords, then `rep movsb` n&3 bytes (forward copy);
//   return rec->+8;                                 // re-read AFTER the copy (the copy may overwrite it)
//
// The diagnostic call leaves ECX = the object's vtable and EAX = the object; the callee takes (object, 0x00699938, name) on the stack and the caller pops 0xC (cdecl): a naked helper.
// Globals: 0x006643D0 is an .rdata constant (= 0x006A8C5C, the address of g_pSysCom), read with g<>; g_pSysCom itself is a pointer global (declared by the lab test); 0x00699938 only as an immediate.
// Verified in the function lab (tests/lab/FUN_005b0cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
// eax = obj ; ecx = [obj] ; push name ; push 0x699938 ; push eax ; call [ecx+0x24] ; add esp,0xC
__declspec(naked) void __stdcall FUN_005b0cf0_Diag(uint32_t /*obj*/, uint32_t /*name*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push dword ptr [esp + 8]
        push 0x00699938
        push eax
        call dword ptr [ecx + 24h]
        add  esp, 0Ch
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b0cf0(void* self, void* /*edx*/, uint32_t name, void* dst) {
    const uint32_t recAddr = h2::vcall<uint32_t>(self, 0xB0u / 4u, name, 0u);   // slot 44 (receiver class unknown)
    if (recAddr == 0u) return 0u;
    void* const rec = PP(recAddr);
    void* const type = h2::rdp(rec, 0x04);
    if ((h2::rd<uint8_t>(type, 0x10) & 0x02u) == 0u) {
        const uint32_t p = h2::g<uint32_t>(0x006643D0);
        FUN_005b0cf0_Diag(h2::rd<uint32_t>(PP(p), 0), name);
    }
    const uint32_t n = h2::rd<uint32_t>(rec, 0x08);
    const uint32_t off = h2::rd<uint32_t>(rec, 0x00);
    volatile const uint32_t* s32 = reinterpret_cast<volatile const uint32_t*>(static_cast<uint8_t*>(rec) + off + 0xCu);
    volatile uint32_t* d32 = reinterpret_cast<volatile uint32_t*>(dst);
    for (uint32_t k = n >> 2; k != 0u; --k) *d32++ = *s32++;
    volatile const uint8_t* s8 = reinterpret_cast<volatile const uint8_t*>(s32);
    volatile uint8_t* d8 = reinterpret_cast<volatile uint8_t*>(d32);
    for (uint32_t k = n & 3u; k != 0u; --k) *d8++ = *s8++;
    return h2::rd<uint32_t>(rec, 0x08);
}

} // namespace h2::impl
