// ZIKLNKOBJ vtable slot 242 -- 0x004708A0 -- remove the object `a1` from the link list (this+0x1F1) if it is the list's current entry: clear its flag bits, erase the entry and delete the object.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf242(ZIKLNKOBJ* this, ZObject* a1);      // RET 4; EAX: see below
//
//   list = *(void**)(this + 0x1F1);  if (list == 0) return <caller's EAX>;                // entryEax
//   uint32_t it[3];  list->vf18(it);                                                        // +0x48: begin(iterator out), the 12-byte stack buffer (`sub esp,0xC`)
//   list = *(void**)(this + 0x1F1);                                                         // re-read
//   p = list->vf21(it);                                                                     // +0x54: next(it) -> pointer to a slot holding an object pointer (0 = none)
//   if (p == 0) return 0;
//   if (a1 != *(void**)p) return p;                                                         // `cmp edi,[eax]` leaves EAX = p
//   m = a1->vf1();                                                                          // +4, no args
//   *(uint32_t*)(this + 0x105) &= ~m;                                                       // the field is read AFTER the call (`mov ecx,[esi+0x105]`)
//   list = *(void**)(this + 0x1F1);  r = list->vf17(it);                                    // +0x44: erase(it)   (vtable re-read from the re-read list)
//   return a1->vf0(1);                                                                      // +0, 1 stack arg (the deleting-destructor flag); vtable read from a1 AFTER the erase call
//
// EAX AT THE RET (R1): no list -> the caller's EAX (`uint32_t entryEax` second parameter); p == 0 -> 0; a1 mismatch -> the pointer p (non-zero); otherwise the result of a1's vf0 -- called
// with EAX = the result of the erase call (r above) and ECX = a1: slot 0 targets include a bare stub (0x00403FE0, `ret`) that returns without writing EAX, so the original hands r back in
// that case. The vf0 call therefore goes through a naked thunk that loads ECX, EAX = r and the argument (`ZIKLNKOBJ_vf242_CallVf0`); the lab mock is a naked pass-through that sometimes
// returns its entry EAX unchanged. The other virtual results (list vf18/vf21/vf17, a1->vf1) are consumed and never returned; slots 17/18/21 and 1 are not leaky for any class
// (tools/audit_callee_eax.py).
// Unchecked (lab cannot see): the original has EDX = the vtable pointer (`mov edx,[edi]`) at the vf0 call; the thunk loads it the same way. At the earlier calls EDX is leftover and not reproduced.
// R2: the iterator buffer is 12 bytes; the mocks write all of it.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf242.cpp), full EAX compared incl. the entryEax path. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push flag ; call [edx] ; ret 12
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf242_CallVf0(void* obj, uint32_t eaxIn, uint32_t flag) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf242(void* self, uint32_t entryEax, void* a1) {
    void* list = rdp(self, 0x1F1);
    if (list == nullptr) return entryEax;
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    list = rdp(self, 0x1F1);
    const uint32_t p = h2::vcall<uint32_t>(list, 21, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    if (p == 0u) return 0u;
    if (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)) != rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0)) return p;
    const uint32_t m = h2::vcall<uint32_t>(a1, 1);
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) & ~m);
    list = rdp(self, 0x1F1);
    const uint32_t r = h2::vcall<uint32_t>(list, 17, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)));
    return ZIKLNKOBJ_vf242_CallVf0(a1, r, 1u);
}

} // namespace h2::impl
