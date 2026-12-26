// FUN_005ccff0 -- 0x005CCFF0 -- insert into the red-black tree container (class with vtable 0x0065F6F4, slot 10): allocate a node, store (a1, a2) in it, link it through this->vf0.
//
//   uint32_t __thiscall FUN_005ccff0(void* this, uint32_t a1, uint32_t a2);   // RET 8 (vtable-only: 0x0065F720, no direct caller); ECX read (ESI = this)
//
//   alloc = [this+0x1D] ;  p = alloc->vf1(0) ;       // call [vt+4], one stack argument (0)  (RET 4 assumed: see the lab test)
//   n = p - 4 ; [n+0xC] = a1 ; [n+0x11] = a2 ;       // unaligned dword stores
//   return this->vf0(n) ;                            // call [vt+0], one stack argument (0x005CCA50, RET 4); EAX at the call = n
// EAX AT THE RET: the result of the vf0 call. 0x005CCA50 returns WITHOUT writing EAX on two of its paths (a root insert), so the original hands back its entry EAX = n: the call goes
// through a naked thunk that loads ECX, EAX = n and the vtable like the original (the lab mock sometimes returns its entry EAX untouched, sometimes writes only AL).
// Verified in the function lab (tests/lab/FUN_005ccff0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[esp+8](node) ; mov edx,[ecx] ; push eax ; call [edx]      (EAX = node at the call)
__declspec(naked) uint32_t __stdcall F5ccff0_CallSlot0(void* /*obj*/, uint32_t /*node*/) {
    __asm {
        mov   ecx, dword ptr [esp + 4]
        mov   eax, dword ptr [esp + 8]
        mov   edx, dword ptr [ecx]
        push  eax
        call  dword ptr [edx]
        ret   8
    }
}
} // namespace

uint32_t __fastcall FUN_005ccff0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const alloc = h2::rdp(self, 0x1D);
    const uint32_t p = h2::vcall<uint32_t>(alloc, 1, 0u);
    uint8_t* const n = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p - 4u));
    h2::wr<uint32_t>(n, 0xC, a1);
    h2::wr<uint32_t>(n, 0x11, a2);
    return F5ccff0_CallSlot0(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)));
}

} // namespace h2::impl
