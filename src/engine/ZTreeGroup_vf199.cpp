// ZTreeGroup::vf199 -- 0x004573F0 -- forward `value` (and 0) to vf3 of the indexed child object.
//
//   uint32_t __thiscall ZTreeGroup_vf199(ZTreeGroup* this, uint32_t index, uint32_t unused, uint32_t value);   // RET 0xC; RETURNS the result of the vf3 call (EAX passes straight through)
//
// return this->(0x5D + 4 * index).vf3(value, 0);                             // the second stack dword is not used
//
// EAX AT THE CALL: the original's last write to EAX before `call [edx+0xC]` is `mov eax,[esp+0xC]` = `value` (the third C argument; it is then pushed as the first argument of vf3), and
// the result of the call is what it returns. A child method that returns without writing EAX (tools/audit_callee_eax.py: one of the three methods known for slot 3, 0x005ADF70, never
// writes EAX; it is not known which child classes this group holds) therefore hands back `value` (or `value` with its low byte replaced). A C++ call cannot choose EAX, so the call goes through a small naked
// thunk (ZTreeGroup_vf199_CallVf3) that reads the vtable and loads ECX/EAX/the two stack arguments exactly like the original.
// Verified in the function lab (tests/lab/ZTreeGroup_vf199.cpp), full EAX compared; the slot-3 mock is a naked pass-through that logs the EAX it is entered with and sometimes returns without
// writing EAX / writes only AL / writes all of it. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, eaxIn ; push a2 ; push a1 ; mov edx, [ecx] ; call [edx + 0xC]   (vtable slot 3, two stack arguments that the callee pops; a1 is the first C argument, pushed last)
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf199_CallVf3(void* obj, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 16]       // a2
        push dword ptr [esp + 16]       // a1
        mov  ecx, [esp + 12]            // obj
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [ecx]
        call dword ptr [edx + 0xC]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf199(void* self, void* /*edx*/, uint32_t index, uint32_t /*unused*/, uint32_t value) {
    void* const obj = rdp(self, 0x5D + index * 4u);
    return ZTreeGroup_vf199_CallVf3(obj, value, value, 0u);                                           // EAX at the call = value
}

} // namespace h2::impl
