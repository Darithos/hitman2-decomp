// ZWINOBJSPRITEHOLDER vtable slot 47 -- 0x005AF460 -- unlink the node a1->node from this holder's doubly linked list and advance the caller's iterator a1 to the neighbour.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf047(ZWINOBJSPRITEHOLDER* this, ITER* a1);    // RET 4; EAX = the node's `next` field as read at the end (0 or the next node)
//                                                                                        // ITER = { node* node; int32 dir; } (the iterator, 8 bytes)
//   node = a1->node;                                         // `mov esi,[ebx]`
//   if (node == 0) {                                         // a null iterator: a diagnostic call, then the original carries on (and crashes on node = 0 below)
//       cell2 = [0x006643D0]; dbg = [cell2];                 // .rdata constant 0x006A8C5C -> the global holding the diagnostic object
//       (*dbg)->slot9(dbg, "<string at 0x006997A4>");        // `mov ecx,[eax]; push 0x6997A4; push eax; call [ecx+0x24]; add esp,8`: __cdecl, first argument = the object,
//                                                            //  ECX = its vtable pointer, EAX = the object
//   }
//   if (this->0x24 == 0) { ...lazily create the pool object exactly as ZWINOBJSPRITEHOLDER_vf038 does (0x1C bytes: allocator slot 1 or CRT malloc 0x005A0D7B; fields set in the order
//                          [p]=0x0063B530 [p+0x10]=8 [p+0x14]=0 [p+0x18]=1 [p+0xC]=8 [p+4]=0 [p+8]=0; this->0x24 = p, 0 on failure) }
//   this->0x24->slot1(node);                                 // `mov ecx,[edi+0x24]; mov edx,[ecx]; push esi; call [edx+4]` (RET 4), this->0x24 and its vtable re-read
//   a1->node = (a1->dir > 0) ? node->prev : node->next;       // `cmp [ebx+4],0; jle`: SIGNED compare; `mov eax,[esi]` / `mov ecx,[esi+4]` then `mov [ebx],reg`
//   prev = [node];                                           // all node fields are read AFTER the calls and re-read where the original re-reads
//   if (prev) [prev+4] = [node+4]; else this->0x1C = [node+4];
//   next = [node+4];                                         // `mov eax,[esi+4]` RE-READ after the store above
//   if (next) [next] = [node]; else this->0x20 = [node];
//   [node+4] = 0; [node] = 0;                                // in this order, both paths
//   return next;                                             // EAX = `next` (0 on the else path); callee results never reach EAX (overwritten by `mov eax,[esi]`)
//
// Callee-EAX is irrelevant (no call result reaches the RET; allocator results are tested and used as pointers, neither 0x0041B630 nor 0x005A0D7B is leaky: tools/audit_callee_eax.py).
// ARITY: pool object / list slot 1 = 0x005ADEC0 (RET 4); allocator slot 1 = 0x0041B630 (RET 4); the diagnostic object's slot 9 is called __cdecl (caller pops 8 bytes), its class is
// not in data/vtables_raw.json (the object created for 0x006A8C5C), so its target is only known to be a plain function taking (object, string).
// Globals: 0x006643CC / 0x006643D0 are .rdata constants (read with g<>); the globals they point at, 0x006A8C58 (allocator) and 0x006A8C5C (diagnostic object), are declared as pointer
// fixtures by the lab test. The diagnostic call is made through a naked helper that enters with ECX = the vtable and EAX = the object like the original.
// NOT DRIVEN TO COMPLETION BY THE LAB (page 0 cannot be mapped; the original is resumed by a vectored handler, this version is stopped at its first crash by SEH and only the call log
// UP TO the crash is compared): (a) a null iterator node (after the diagnostic call the original dereferences node = 0), (b) a failed allocation (`this->0x24 = 0`, then `[0]`).
// UNCHECKED BY THE LAB: the real allocator / pool object / diagnostic object code (mocked).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf047.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
// eax = obj ; ecx = [obj] (its vtable) ; push 0x006997A4 ; push obj ; call [ecx+0x24] ; add esp,8   -- the original's diagnostic call (a __cdecl function with (object, string)).
__declspec(naked) void __stdcall ZWINOBJSPRITEHOLDER_vf047_DiagCall(uint32_t /*obj*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push 0x006997A4
        push eax
        call dword ptr [ecx + 0x24]
        add  esp, 8
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf047(void* self, void* /*edx*/, void* a1) {
    const uint32_t node = h2::rd<uint32_t>(a1, 0);
    if (node == 0u) {
        const uint32_t dbg = h2::rd<uint32_t>(PP(h2::g<uint32_t>(0x006643D0)), 0);
        ZWINOBJSPRITEHOLDER_vf047_DiagCall(dbg);
    }
    if (h2::rd<uint32_t>(self, 0x24) == 0u) {
        const void* const alloc = h2::rdp(PP(h2::g<uint32_t>(0x006643CC)), 0);
        uint32_t p;
        if (alloc != nullptr) {
            p = h2::vcall<uint32_t>(alloc, 1, 0x1Cu);
        } else {
            p = h2::callCdecl<uint32_t>(0x005A0D7B, 0x1Cu);
        }
        if (p != 0u) {
            void* const o = PP(p);
            h2::wr<uint32_t>(o, 0x00, 0x0063B530u);
            h2::wr<uint32_t>(o, 0x10, 8u);
            h2::wr<uint32_t>(o, 0x14, 0u);
            h2::wr<uint32_t>(o, 0x18, 1u);
            h2::wr<uint32_t>(o, 0x0C, 8u);
            h2::wr<uint32_t>(o, 0x04, 0u);
            h2::wr<uint32_t>(o, 0x08, 0u);
        }
        h2::wr<uint32_t>(self, 0x24, p);
    }
    h2::vcall<uint32_t>(h2::rdp(self, 0x24), 1, node);
    void* const n = PP(node);
    if (h2::rd<int32_t>(a1, 4) > 0) {
        const uint32_t v = h2::rd<uint32_t>(n, 0);
        h2::wr<uint32_t>(a1, 0, v);
    } else {
        const uint32_t v = h2::rd<uint32_t>(n, 4);
        h2::wr<uint32_t>(a1, 0, v);
    }
    const uint32_t prev = h2::rd<uint32_t>(n, 0);
    if (prev != 0u) {
        const uint32_t nx = h2::rd<uint32_t>(n, 4);
        h2::wr<uint32_t>(PP(prev), 4, nx);
    } else {
        const uint32_t nx = h2::rd<uint32_t>(n, 4);
        h2::wr<uint32_t>(self, 0x1C, nx);
    }
    const uint32_t next = h2::rd<uint32_t>(n, 4);
    if (next != 0u) {
        const uint32_t pv = h2::rd<uint32_t>(n, 0);
        h2::wr<uint32_t>(PP(next), 0, pv);
        h2::wr<uint32_t>(n, 4, 0u);
        h2::wr<uint32_t>(n, 0, 0u);
    } else {
        const uint32_t pv = h2::rd<uint32_t>(n, 0);
        h2::wr<uint32_t>(self, 0x20, pv);
        h2::wr<uint32_t>(n, 4, 0u);
        h2::wr<uint32_t>(n, 0, 0u);
    }
    return next;
}

} // namespace h2::impl
