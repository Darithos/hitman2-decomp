// FUN_005f9450 -- 0x005F9450 -- soundgraph.cpp: release the hash entry of `key` in the table of H = [this]: when H->vf4(key) says it exists (AL != 0), push its slot index onto the free list at
// this+0x810, clear the entry's field, mark the table cell -1 and decrement the live count at this+0x80C.
//
//   uint32_t __thiscall FUN_005f9450(void* this, uint32_t key);     // RET 4; ECX read (ESI = this)
//
//   r = [this]->vf4(key) ;                               // [vt+0x10] of the object [this] (`mov ecx,[esi] ; mov eax,[ecx] ; push edi ; call [eax+0x10]`): ONE stack argument, EAX AT THE CALL = the vtable pointer
//   if (!(AL of r)) return r ;                           // EAX = the callee's EAX in full (preload thunk)
//   idx = [[this+4] + ([[this]+0x10] & key)*4] ; head = [this+0x810] ;      // reads in the original's order (H, mask, tbl, head, entry)
//   [this + idx*4 + 0xC] = head ; [[this+8] + idx*0xE0 + 0xC] = 0 ; [this+0x810] = idx ;
//   e = [[this]+0x10] & key (H and [this+4] RE-READ) ; [[this+4] + e*4] = 0xFFFFFFFF ; --[this+0x80C] ;
//   return e ;                                           // EAX = the masked key
//
// EAX AT THE RET: the vf4 result in full when AL == 0, else (mask & key). Slot 4 on [this]: receiver unknown slot 4 (the single push is popped by the call: the original's `ret 4` follows directly).
// Verified in the function lab (tests/lab/FUN_005f9450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = [obj] (the vtable pointer), push arg, call [eax+0x10].
__declspec(naked) uint32_t __cdecl FUN_005f9450_Vf4(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 10h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f9450(void* self, void* /*edx*/, uint32_t key) {
    void* h = h2::rdp(self, 0x0);
    const uint32_t r = FUN_005f9450_Vf4(h, key);
    if ((r & 0xFFu) == 0u) return r;
    h = h2::rdp(self, 0x0);
    const uint32_t mask = h2::rd<uint32_t>(h, 0x10);
    const uint32_t tbl = h2::rd<uint32_t>(self, 0x4);
    const uint32_t head = h2::rd<uint32_t>(self, 0x810);
    const uint32_t idx = h2::rd<uint32_t>((void*)(uintptr_t)tbl, (uintptr_t)((mask & key) * 4u));
    h2::wr<uint32_t>(self, (uintptr_t)(idx * 4u + 0xCu), head);
    const uint32_t base = h2::rd<uint32_t>(self, 0x8);
    h2::wr<uint32_t>((void*)(uintptr_t)(idx * 0xE0u + base), 0xC, 0u);
    h = h2::rdp(self, 0x0);
    const uint32_t tbl2 = h2::rd<uint32_t>(self, 0x4);
    h2::wr<uint32_t>(self, 0x810, idx);
    const uint32_t e = h2::rd<uint32_t>(h, 0x10) & key;
    h2::wr<uint32_t>((void*)(uintptr_t)tbl2, (uintptr_t)(e * 4u), 0xFFFFFFFFu);
    h2::wr<uint32_t>(self, 0x80C, h2::rd<uint32_t>(self, 0x80C) - 1u);
    return e;
}

} // namespace h2::impl
