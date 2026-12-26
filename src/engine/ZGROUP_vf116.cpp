// ZGROUP vtable slot 116 -- 0x004414D0 -- run the base handler, then for every node of the child chain at this+0x50 (next link at node+0x60): resolve the node through the engine database and,
// unless a1 already knows it (a1.vf10 != 0), forward (a1, a2) to vf116 of the object the node references.
//
//   uint32_t __thiscall ZGROUP_vf116(ZGROUP* this, uint32_t a1, uint32_t a2);      // RET 8; EAX = the last call's result (see below); a1 is a POINTER to an object (its vtable is used)
//
// r = 0x0043E8B0(this, a1, a2);                         // __thiscall, 2 stack args (RET 8): ZGEOM_vf116 base handler; r is the result when the chain is empty
// for (node = this->0x50; node != 0; node = node->0x60) {                   // the link is read AFTER the calls of the iteration
//     ebx = 0x00424300([g_pSysInterface + 0x98] /*ECX*/, node);             // __thiscall, 1 stack arg; result kept in EBX
//     r = a1.vf10(ebx);                                                     // call [vtable+0x28], 1 stack arg (RET 4)
//     if (r == 0) {
//         obj = 0x00424330([g_pSysInterface + 0x98] /*ECX, global re-read*/, ebx);   // GeomRefToPtr, result dereferenced unchecked
//         r = obj.vf116(a1, a2);                                            // call [vtable+0x1D0], 2 stack args (RET 8)
//     }
// }
// return r;                                             // EAX = the last of those results (the vf10 result when it was non-zero)
//
// Callee-EAX: slot 10 and slot 116 targets over every known class, 0x0043E8B0, 0x00424300 and 0x00424330 write the full EAX on every path (tools/audit_callee_eax.py leaky()), so plain calls are exact.
// Global read: 0x006A8C64 (pointer, re-read before each of the two calls, used unchecked). Verified in the function lab (tests/lab/ZGROUP_vf116.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf116(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t r = h2::callThis<uint32_t>(0x0043E8B0, self, a1, a2);
    void* node = rdp(self, 0x50);
    if (node == nullptr) return r;
    const void* const a1obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    do {
        const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ebx = h2::callThis<uint32_t>(0x00424300, engine, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        r = h2::vcall<uint32_t>(a1obj, 10, ebx);
        if (r == 0) {
            const void* const engine2 = rdp(h2::gp(0x006A8C64), 0x98);
            const void* const obj = h2::callThis<const void*>(0x00424330, engine2, ebx);
            r = h2::vcall<uint32_t>(obj, 116, a1, a2);
        }
        node = rdp(node, 0x60);
    } while (node != nullptr);
    return r;
}

} // namespace h2::impl
