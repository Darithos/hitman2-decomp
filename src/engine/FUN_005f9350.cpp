// FUN_005f9350 -- 0x005F9350 -- soundgraph.cpp: look a key up in the hash table descriptor H = [this]: returns the address of the 0xE0-byte entry (`[this+8] + index*0xE0`) the key maps to, or 0.
//
//   uint32_t __thiscall FUN_005f9350(void* this, uint32_t key);     // RET 4; ECX read (ESI = this)
//
//   H = [this] ; if (!H) return 0 ; if (!key) return 0 ;
//   if (!(AL of H->vf5(key))) return 0 ;                 // [vt+0x14], ONE stack argument; EAX AT THE CALL = the vtable pointer ([ecx] was just loaded into EAX): preload thunk (only AL is tested)
//   H = [this] (RE-READ) ; mask = [H+0x10] ; tbl = [this+4] ; idx = [tbl + (mask & key)*4] ;
//   if (idx == 0xFFFFFFFF) return 0 ;
//   return idx * 0xE0 + [this+8] ;                       // EAX = the entry address in full (imul eax,eax,0xe0 ; add eax,ecx)
//
// EAX AT THE RET: 0 (xor eax,eax) or the entry address (full). Slot 5 on H: receiver unknown slot 5 (class of the table descriptor not named; the single push is popped by the call).
// Verified in the function lab (tests/lab/FUN_005f9350.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = [obj] (the vtable pointer), push arg, call [eax+0x14].
__declspec(naked) uint32_t __cdecl FUN_005f9350_Vf5(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 14h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f9350(void* self, void* /*edx*/, uint32_t key) {
    void* h = h2::rdp(self, 0x0);
    if (!h) return 0u;
    if (!key) return 0u;
    if ((FUN_005f9350_Vf5(h, key) & 0xFFu) == 0u) return 0u;
    h = h2::rdp(self, 0x0);
    const uint32_t mask = h2::rd<uint32_t>(h, 0x10);
    const uint32_t tbl = h2::rd<uint32_t>(self, 0x4);
    const uint32_t idx = h2::rd<uint32_t>((void*)(uintptr_t)tbl, (uintptr_t)((mask & key) * 4u));
    if (idx == 0xFFFFFFFFu) return 0u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x8);
    return idx * 0xE0u + base;
}

} // namespace h2::impl
