// ZGROUP vtable slot 107 -- 0x0043FC60 -- call 0x0043CA60 with the five arguments (a1..a4, 0); when a5's low byte is set and it returned non-zero, repeat vf107 on every child's object.
//
//   uint32_t __thiscall ZGROUP_vf107(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);     // RET 20; EAX = the 0x0043CA60 result
//
// r = callThis(0x0043CA60, this, a1, a2, a3, a4, 0);        // __thiscall, 5 stack arguments (RET 20); the result is kept in EDI and returned at the end (`mov eax,edi`)
// if ((uint8_t)a5 && r) {                                    // mov al,[esp+0x20]; test al,al  (only the LOW BYTE of a5 counts); test edi,edi
//     for (node = *(this + 0x50); node; node = node->0x60) {
//         obj = node->0x54;
//         if (!obj) {                                        // never expected: the original calls the global handler, or executes INT3 when there is none
//             h = [0x006A8C88];  if (h) h(); else INT3;      // `call eax` with ECX / EDX undefined (callee leftovers); the result is dead; the original continues after the INT3
//         }
//         obj = node->0x54;                                  // re-read after the handler
//         name = obj->0x04;  if (!name) name = 0x00684A94;   // address of a .data string (same address in the lab and the game)
//         obj->vf107(r, a2, 0, name, 1);                     // vtable +0x1AC, 5 stack arguments (pushed 1, name, 0, a2, r); result dead
//     }
// }
// return r;
//
// EAX AT THE RET: `mov eax,edi` on every path = the 0x0043CA60 result (a full write); the callee-EAX rule does not apply to the dead virtual calls. 0x0043CA60 is called with the
// arguments in the original's order (the callee is __thiscall RET 20: `this` in ECX, a1 is the first stack argument).
// Global 0x006A8C88 is the g_pInt3Handler also used by src/engine/ZParticleController_vf131.cpp (same naked helper shape: `call eax` or INT3, the handler's ECX/EDX are whatever the compiler
// has: the original's ECX/EDX at that call are callee leftovers too). The global is read only when node->0x54 is null.
// Not checked by the lab: the real 0x0043CA60 and slot-107 targets (mocked); the real handler's register expectations (the lab handler is a plain logging mock; the original's ECX at the
// call is the leftover of the previous call, ours is whatever the compiler holds: a handler that read ECX would differ).
// Verified in the function lab (tests/lab/ZGROUP_vf107.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZGROUP_vf107_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf107(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043CA60, self, a1, a2, a3, a4, 0u);
    if ((a5 & 0xFFu) == 0u) return r;
    if (r == 0u) return r;
    void* node = h2::rdp(self, 0x50);
    while (node) {
        if (h2::rd<uint32_t>(node, 0x54) == 0u) ZGROUP_vf107_Int3Handler(h2::g<uint32_t>(0x006A8C88));
        void* const obj = h2::rdp(node, 0x54);
        uint32_t name = h2::rd<uint32_t>(obj, 4);
        if (name == 0u) name = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00684A94)));
        h2::vcall<uint32_t>(obj, 107, r, a2, 0u, name, 1u);
        node = h2::rdp(node, 0x60);
    }
    return r;
}

} // namespace h2::impl
