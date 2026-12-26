// ZItemWeapon vtable slot 208 -- 0x00476F20 -- shots-per-magazine of the weapon's template, or, when that is 0, the same query on the weapon's ammo object; -1 when there is no ammo object.
//
//   uint32_t __thiscall ZItemWeapon_vf208(ZItemWeapon* this);       // plain RET; EAX = see below (full 32 bits on every path)
//
//   A = this->vf203();                       // slot 203 (+0x32C): 0x00475C10 = `mov eax,[ecx]; jmp [eax+0x2C4]` (-> slot 177, the template accessor), RET 0
//   r = A->vf205();                          // slot 205 (+0x334) on the TEMPLATE object A (ECX = A, EAX = A at the call)
//   if (r != 0) return r;                    // EAX = r, whatever the callee left in it
//   if (this->vf192() == 0) return -1;       // slot 192 (+0x300): 0x00476EF0 = GeomRefToPtr(engine, this->0x92 ref), RET 0;  `or eax,-1`  -> EAX = 0xFFFFFFFF
//   B = this->vf192();                       // called a SECOND time (the original calls it twice and keeps only the second result)
//   return B->vf192();                       // TAIL JUMP `jmp [edx+0x300]`: ECX = B, EAX = B at the jump, RET 0 target; its EAX is ours
//
// CALLEE-EAX (lab2_task "Lessons from waves 3-4"): EAX at the call of A->vf205 is A (`mov ecx,eax` keeps it), at the tail jump it is B. Slot 205 / slot 192 are called through LOADED pointers,
// so any class may be the receiver: slot 205 targets include bare-`ret` stubs (0x00403FE0, ZItemContainer/ZTreeGroup stubs) and others that do not write EAX on every path, and slot 192 does
// too (ZItemTemplateWeapon 0x00475690 writes ST0 only, 0x0047D190). A plain C++ vcall would return whatever the compiler had in EAX, so both calls go through a naked thunk (CallEax0) that loads
// ECX and EAX like the original. The two `this` calls (slot 203 and slot 192 on `this`) go to 0x00475C10 / 0x00476EF0 which write EAX on every path (leaky=False), result only used as pointers/tests.
// Assumptions the lab cannot check: slot 192 of the real object B (the weapon's ammo-template object, ZItemTemplateAmmo 0x004787C0) is RET 0 like the tail target here: the tail is emulated as
// `call` + `ret` and would mis-pop for a RET n > 0 target (the original would too: it jumps with this function's own frame); slot 205 of A pops nothing (template class: 0x00475680 `RET 0`).
// Verified in the function lab (tests/lab/ZItemWeapon_vf208.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX (naked: EAX/ECX exactly as loaded).
__declspec(naked) uint32_t __stdcall CallEax0(uintptr_t fn, void* ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uintptr_t slotFn(const void* obj, unsigned slot) {            // vtable pointer = dword 0 of the object, slot = displacement / 4
    return rd<uint32_t>(rdp(obj, 0), slot * 4u);
}
} // namespace

uint32_t __fastcall ZItemWeapon_vf208(void* self, void* /*edx*/) {
    void* const a = h2::vcall<void*>(self, 203);
    const uint32_t r = CallEax0(slotFn(a, 205), a, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)));
    if (r != 0u) return r;
    if (h2::vcall<uint32_t>(self, 192) == 0u) return 0xFFFFFFFFu;
    void* const b = h2::vcall<void*>(self, 192);
    return CallEax0(slotFn(b, 192), b, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b)));
}

} // namespace h2::impl
