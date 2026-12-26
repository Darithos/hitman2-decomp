// ZLIST vtable slot 91 -- 0x00445510 -- ask every child object of the list at this+0x18 whether it handles (a1, a2) (its vf91); stop and answer "true" at the first one that does.
//
//   uint32_t __thiscall ZLIST_vf091(ZLIST* this, uint32_t a1, uint32_t a2);       // RET 8; `entryEax` = the caller's EAX at the call; EAX: see below
//
// lst = this->0x18;  if (!lst) goto no;                          // no EAX written before the exit
// uint32_t iter[3];                                              // 12-byte local iterator (`sub esp,0xc`)
// lst->vf18(iter);                                               // vtable +0x48, __thiscall, RET 4: begin
// r = this->0x18'->vf20(iter);                                   // vtable +0x50, RET 4: next; returns the child reference; this->0x18 is RE-READ (as in the loop below)
// while (iter[0] != 0) {                                         // the FIRST iterator dword says "valid"
//     engine = [0x006A8C64]->0x98;                               // g_pSysInterface is a global POINTER, re-read in every iteration
//     obj = 0x00424330(engine, r);                               // GeomRefToPtr: __thiscall, 1 stack arg (RET 4)
//     if (obj && (AL of obj->vf91(a1, a2)) != 0) return (that EAX & 0xFFFFFF00) | 1;       // vtable +0x16C, RET 8; `mov al,1` keeps its EAX bits 8..31
//     r = this->0x18'->vf20(iter);
// }
// no: return (EAX & 0xFFFFFF00);                                 // `xor al,al`: EAX is entryEax (null list) or the last vf20 result
// EAX AT THE RET / callee-EAX: bits 8..31 come from entryEax, from the last vf20 result, or from the vf91 result of the child. vf91 is a virtual method of an unknown class and
// tools/audit_callee_eax.py finds a leaky slot-91 target (this very function, 0x00445510, which returns the caller's EAX bits when its list is empty), so that call goes through a
// naked thunk that preloads ECX = EAX = the child object (the original's `mov ecx,eax` leaves EAX = obj) and EDX = its vtable pointer. vf20 targets are not leaky.
// Global read: 0x006A8C64 (pointer, once per loop iteration). Verified in the function lab (tests/lab/ZLIST_vf091.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push b ; push a ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX (RET 8)
__declspec(naked) uint32_t __stdcall ZLIST_vf091_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLIST_vf091(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2) {
    const void* lst = h2::rdp(self, 0x18);
    if (lst == nullptr) return entryEax & 0xFFFFFF00u;
    uint32_t iter[3] = {0u, 0u, 0u};                                                // the original's 12-byte frame slot (sub esp,0xC)
    h2::vcall<uint32_t>(lst, 0x48 / 4, iter);
    lst = h2::rdp(self, 0x18);
    uint32_t r = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    while (*reinterpret_cast<volatile uint32_t*>(&iter[0]) != 0) {
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const obj = h2::callThis<const void*>(0x00424330, engine, r);
        if (obj != nullptr) {
            const uint32_t vt = h2::rd<uint32_t>(obj, 0);                           // mov edx,[eax]
            const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x16C);
            const uint32_t v = ZLIST_vf091_CallEax2(static_cast<uintptr_t>(fn), ptrBits(obj), ptrBits(obj), vt, a1, a2);
            if (static_cast<uint8_t>(v) != 0) return (v & 0xFFFFFF00u) | 1u;
        }
        lst = h2::rdp(self, 0x18);
        r = h2::vcall<uint32_t>(lst, 0x50 / 4, iter);
    }
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
