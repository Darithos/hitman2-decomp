// ZBaseGeom_GetTreeGroup -- 0x005BDA60 -- zbasegeom: find the first geometry in a sibling chain that answers a flag query with true; returns it or 0.
//
//   uint32_t __thiscall ZBaseGeom_GetTreeGroup(void* this);        // plain RET, no stack argument; ECX read
//
//   n = [this+0x54]; flags = n ? [[n+0xC]+0x23] : 0x200002;
//   if (!(flags & 0x100000)) { c = [this+0x50]; if (!c) return 0; n = [c+0x54]; }
//   while (n) { if ((uint8_t)n->vf115(0x100020) /*vtable slot 0x1CC/4, RET 4, AL tested*/) return n; n = n->vf9() /*slot 0x24/4, no argument*/; }  return 0;
// EAX: 0 (xor eax,eax) or the geometry pointer (full EAX). The result of vf9 reaches ESI and so EAX: the call goes through a naked thunk that enters with the original's EAX (= the vtable
// pointer), ECX = n and EDX = the vtable pointer (the original's EDX, read at the loop head).
// Slot numbers: both receivers are loaded pointers (any class of the chain), slots are read from the call sites (`call [edx+0x1CC]`, `call [eax+0x24]`).
// Verified in the function lab (tests/lab/ZBaseGeom_GetTreeGroup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = n ; eax = edx = [n] (vtable) ; call [eax + 0x24]   (plain RET, no stack argument)
__declspec(naked) uint32_t __stdcall ZBaseGeom_GetTreeGroup_CallVt9(uint32_t ecxv) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, eax
        call dword ptr [eax + 0x24]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZBaseGeom_GetTreeGroup(void* self, void* /*edx*/) {
    void* n = h2::rdp(self, 0x54);
    uint32_t flags;
    if (n) flags = h2::rd<uint32_t>(h2::rdp(n, 0xC), 0x23);
    else   flags = 0x200002u;
    if (!(flags & 0x100000u)) {
        void* c = h2::rdp(self, 0x50);
        if (!c) return 0u;
        n = h2::rdp(c, 0x54);
    }
    if (!n) return 0u;
    for (;;) {
        const uint32_t r = h2::vcall<uint32_t>(n, 115, 0x100020u);
        if ((uint8_t)r != 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n));
        const uint32_t next = ZBaseGeom_GetTreeGroup_CallVt9(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)));
        n = reinterpret_cast<void*>(static_cast<uintptr_t>(next));
        if (!n) return 0u;
    }
}

} // namespace h2::impl
