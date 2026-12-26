// ZIKLNKOBJ vtable slot 243 -- 0x00470910 -- delete every element of the container at this+0x1F1, then call 0x004724B0 on the object at this+0x1F5.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf243(ZIKLNKOBJ* this);            // plain RET; entryEax = the CALLER's EAX at the call (see below); EAX = the result of 0x004724B0
//
// list = *(this + 0x1F1);                                          // re-read from memory before every use (4 times below)
// if (list != 0) {
//     uint32_t it[3];                                              // the iterator: the original's `sub esp,0xC`
//     list.vf18(it);                                               // slot 0x48 / 4: begin
//     p = list.vf21(it);                                           // slot 0x54 / 4: next, returns a pointer to an element slot or 0
//     while (p != 0) {
//         e = *(void**)p;
//         if (e != 0) { list.vf17(it);                             // slot 0x44 / 4: remove the current element from the container
//                       e.vf0(1); }                                // slot 0: deleting destructor with the "free" flag
//         p = list.vf21(it);                                       // list re-read from this+0x1F1 each time
//     }
// }
// return 0x004724B0(ECX = *(this + 0x1F5));                        // __thiscall, no stack args
//
// EAX AT THE RET (this was the "partial EAX" case): 0x004724B0 is `cmp [ecx],0 ; jz ret ; jmp 0x004724C0`, so with [ecx] == 0 it returns straight away with the EAX it was CALLED with.
// That EAX is, in the original, the live EAX at 0x00470973: with list == 0 nothing wrote EAX since the entry (-> the caller's EAX: parameter entryEax, the hook stub supplies it in EDX);
// otherwise the last container call was `vf21` whose result was tested against zero before leaving the loop, so EAX == 0. A naked thunk (ZIKLNKOBJ_vf243_CallEax0) loads ECX and EAX
// like the original before the call. The vf17 / vf18 / element-destructor results are not used at all; the vf21 result is only tested against zero, and every vf21 target in the image
// (0x00441540 ZGROUP, 0x005AE2F0 ZWINOBJSPRITEHOLDER, 0x0043BAD0 ZGEOM family) writes EAX completely before it returns, so those calls stay plain vcalls.
// R2: it[3] (12 bytes) is exactly the original's frame; the real methods write up to 12 bytes through the pointer.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf243.cpp), full EAX compared, original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf243_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf243(void* self, uint32_t entryEax) {
    uint32_t it[3];                                             // 12 bytes: the original's `sub esp,0xC` (the iterator)
    uint32_t eax = entryEax;                                    // EAX at 0x00470973 when the container pointer is null
    if (rdp(self, 0x1F1) != nullptr) {
        h2::vcall<uint32_t>(rdp(self, 0x1F1), 18, static_cast<void*>(it));
        void* p = h2::vcall<void*>(rdp(self, 0x1F1), 21, static_cast<void*>(it));
        while (p != nullptr) {
            void* const e = rdp(p, 0);
            if (e != nullptr) {
                h2::vcall<uint32_t>(rdp(self, 0x1F1), 17, static_cast<void*>(it));
                h2::vcall<uint32_t>(e, 0, 1u);
            }
            p = h2::vcall<void*>(rdp(self, 0x1F1), 21, static_cast<void*>(it));
        }
        eax = 0u;                                               // the loop ends on `test eax,eax ; jz`: EAX == 0
    }
    return ZIKLNKOBJ_vf243_CallEax0(h2::resolveCall(0x004724B0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdp(self, 0x1F5))), eax);
}

} // namespace h2::impl
