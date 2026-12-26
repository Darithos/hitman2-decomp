// ZConditionList vtable slot 156 -- 0x0046DE10 -- store a2 into the table at this->0x5A[a1] (entries of 16 bytes, field +0xC), then store a word into the entry's +4 slot
// unless that slot is the stack slot of a1 itself. The result is the ADDRESS of the +4 slot.
//
//   uint32_t __thiscall ZConditionList_vf156(ZConditionList* this, uint32_t a1, uint32_t a2);     // RET 8
//
// eax = a1 << 4;
// *(uint32_t*)(this->0x5A + eax + 0xC) = a2;                 // table base read here
// eax = eax + this->0x5A + 4;                                // table base read AGAIN (the original re-loads ECX)
// if (eax != &a1) {                                          // `lea edx,[esp+8]` after the push = the caller's stack slot of a1
//     *(uint32_t*)eax = g_pSysInterface->0x38 + 0x3D090000;  // the global is read only on this path
// }
// return eax;                                                // EAX = the address of the +4 slot (both paths)
//
// The comparison with &a1 is reproduced by comparing with the address of this function's own a1 parameter, which is the same stack slot (the arguments are the
// stack arguments of __fastcall). The equal outcome (store skipped) is not reached by the lab: the table would have to lie exactly on the caller's stack.
// Verified in the function lab (tests/lab/ZConditionList_vf156.cpp), with the non-equal outcome driven. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZConditionList_vf156(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uintptr_t argSlot = reinterpret_cast<uintptr_t>(&a1);
    uint32_t eax = a1 << 4;
    const uint32_t base1 = h2::rd<uint32_t>(self, 0x5A);
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(base1)), eax + 0xCu, a2);
    const uint32_t base2 = h2::rd<uint32_t>(self, 0x5A);
    eax = eax + base2 + 4u;
    if (static_cast<uintptr_t>(eax) != argSlot) {
        const void* const sys = h2::gp(0x006A8C64);
        const uint32_t value = h2::rd<uint32_t>(sys, 0x38) + 0x3D090000u;
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0, value);
    }
    return eax;
}

} // namespace h2::impl
