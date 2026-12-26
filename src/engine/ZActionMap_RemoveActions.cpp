// ZActionMap_RemoveActions -- 0x0040A220 -- actions.cpp: destroy every action entry of the map's list (this+0x1D): unregister it (0x005B4400), run the destructor matching its kind (0x0040B070 / 0x0040A720 / 0x0040AA90) and free it.
//
//   uint32_t __thiscall ZActionMap_RemoveActions(ZActionMap* this);   // plain RET, no stack argument; EAX = entry EAX when this+0x1D == 0, else 0
//
//   e = [this+0x1D];  if (!e) return entryEax;                      // `jz` to the epilogue with EAX never written (entryEax)
//   e.vf18(&it); n = e.vf20(&it);                                  // slots 0x48 / 0x50, one stack argument each (12-byte local iterator, `sub esp,0xC`); the list pointer is re-read before every vf20
//   while (it.first != 0) {
//       0x005B4400([[this+0x15]+0x1338] /*ECX*/, n->[+8]);         // __thiscall, RET 4; [this+0x15] is re-read every time
//       p = n->[+4];
//       switch (n->kind) {                                          // [n]
//         case 0: if (p) { 0x0040B070(p /*ECX*/); free(p); } break;     // free = 0x004029D0, __cdecl, one argument
//         case 1: if (p) { 0x0040A720(p /*ECX*/); free(p); } break;
//         case 2: if (p) { 0x0040AA90(p /*ECX*/); free(p); } break; }
//       n = e.vf20(&it); }
//   return 0;                                                       // EAX = the tested-zero iterator dword on both loop exits
//
// No callee result reaches EAX (the last EAX is the iterator dword that was just tested to be zero). Convention: __thiscall (ECX = this is read first), no stack argument, plain RET; the second parameter is
// entryEax (the hook stub copies the caller's EAX into EDX). Slots 18 / 20 belong to the list object (receiver class not identified).
// Verified in the function lab (tests/lab/ZActionMap_RemoveActions.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionMap_RemoveActions(void* self, uint32_t entryEax) {
    void* const e = h2::rdp(self, 0x1D);
    if (e == nullptr) return entryEax;
    uint8_t it[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(it));
    uint32_t n = h2::vcall<uint32_t>(h2::rdp(self, 0x1D), 20, static_cast<void*>(it));
    while (h2::rd<uint32_t>(it, 0) != 0u) {
        void* const node = reinterpret_cast<void*>(static_cast<uintptr_t>(n));
        const uint32_t arg = h2::rd<uint32_t>(node, 8);
        void* const owner = h2::rdp(self, 0x15);
        h2::callThis<uint32_t>(0x005B4400, h2::rdp(owner, 0x1338), arg);
        const uint32_t kind = h2::rd<uint32_t>(node, 0);
        uintptr_t target = 0;
        if (kind == 0u) target = 0x0040B070;
        else if (kind == 1u) target = 0x0040A720;
        else if (kind == 2u) target = 0x0040AA90;
        if (target != 0) {
            void* const p = h2::rdp(node, 4);
            if (p != nullptr) {
                h2::callThis<uint32_t>(target, p);
                h2::callCdecl<uint32_t>(0x004029D0, p);
            }
        }
        n = h2::vcall<uint32_t>(h2::rdp(self, 0x1D), 20, static_cast<void*>(it));
    }
    return 0u;
}

} // namespace h2::impl
