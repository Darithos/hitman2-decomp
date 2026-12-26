// FUN_005cd020 -- 0x005CD020 -- erase by key (class with vtable 0x0065F6F4, slot 11): find the node (vf2), unlink it (0x005CCE50) and free it through the allocator at this+0x1D.
//
//   uint32_t __thiscall FUN_005cd020(void* this, int key);   // RET 4 (vtable-only: 0x0065F724, no direct caller); ECX read (ESI = this)
//
//   n = this->vf2(key, 0) ;                          // call [vt+8], two stack arguments (0x005CC7B0, RET 8); the node or 0
//   if (n == 0) return n ;                           // EAX = the callee's 0
//   a  = [this+0x1D] ; vt = [a] ;                    // the allocator's vtable pointer is read FIRST and kept in EDI
//   r  = FUN_005cce50(this, n) ;                     // thiscall, RET 4
//   a2 = [this+0x1D] ;                               // RE-READ
//   return ((__thiscall)[vt+0x20])(a2, r) ;          // slot 8 of the allocator's (cached) vtable, one stack argument (RET 4 assumed: see the lab test)
// EAX AT THE RET: the result of the last call, i.e. the allocator's slot-8 callee (a class not known statically): EAX at that call is r (`push eax`), so a callee that returns without
// writing EAX hands r back: the call goes through a naked thunk that loads ECX, EAX = r and the cached vtable like the original (lab mock: partial EAX).
// The vf2 result is tested for zero only; its callee (0x005CC7B0 in all three vtables) writes EAX on every path (plain vcall).
// Verified in the function lab (tests/lab/FUN_005cd020.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[esp+8](r) ; mov edx,[esp+12](vtable) ; push eax ; call [edx+0x20]      (EAX = r at the call)
__declspec(naked) uint32_t __stdcall F5cd020_CallFree(void* /*obj*/, uint32_t /*r*/, void* /*vtable*/) {
    __asm {
        mov   ecx, dword ptr [esp + 4]
        mov   eax, dword ptr [esp + 8]
        mov   edx, dword ptr [esp + 12]
        push  eax
        call  dword ptr [edx + 20h]
        ret   12
    }
}
} // namespace

uint32_t __fastcall FUN_005cd020(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t n = h2::vcall<uint32_t>(self, 2, key, 0u);
    if (n == 0u) return n;
    void* const alloc = h2::rdp(self, 0x1D);
    void* const vt = h2::rdp(alloc, 0);                                            // EDI
    const uint32_t r = h2::callThis<uint32_t>(0x005CCE50, self, n);
    void* const alloc2 = h2::rdp(self, 0x1D);
    return F5cd020_CallFree(alloc2, r, vt);
}

} // namespace h2::impl
