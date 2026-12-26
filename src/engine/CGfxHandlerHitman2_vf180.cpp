// CGfxHandlerHitman2 vtable slot 180 -- 0x00533C10 -- create a "TextButton" child of `group`, attach it and set it up. Returns the new object (or 0).
//
//   uint32_t __thiscall CGfxHandlerHitman2_vf180(CGfxHandlerHitman2* this, ZGROUP* group, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
//                                                   // RET 0x1C (7 stack args); EAX = ESI = the result of the first call (the created object, or 0)
//
// esi = group.vf159("TextButton" (0x0068AC30), 0x43424D52, 0x0010042B, 0, 1)          (slot 0x27C/4 = 159; 5 stack args pushed 1, 0, 0x10042B, 0x43424D52, 0x68AC30)
// if (esi != 0) {
//     edi = this.vf175(esi, a2)                    (slot 0x2BC/4; ZWinGfxHandler_vf175 0x004BC1E0, RET 8; the result is the object used by the later edi calls)
//     edi.vf146(0x2F)                              (slot 0x248/4)
//     0x00534240(esi + 0xB4, a5, a6, a7)           (__thiscall, 3 stack args, RET 12)
//     esi.vf187(a3)                                (slot 0x2EC/4)
//     esi.vf82()                                   (slot 0x148/4)
//     0x005BBFA0(*(esi + 8), 0x800000, 0)          (__thiscall, ECX = the dword at esi+8 read NOW, 2 stack args, RET 8)
//     esi.vf83()                                   (slot 0x14C/4)
//     esi.vf180(1)                                 (slot 0x2D0/4 = 180)
//     edi.vf143(a4)                                (slot 0x23C/4)
// }
// return esi;
//
// EAX AT THE RET: `mov eax,esi` on both paths, with ESI = the EAX of the slot-159 call, taken in full. The slot-159 receiver `group` is an object we cannot name statically (it is
// a parameter), and the method behind slot 159 can return without writing EAX (ZGEOM's slot 159 is a bare `ret` at 0x00403FE0, ZCAMERA's writes only AL, ZGROUP's 0x00440480 ends in
// further virtual calls): then ESI is the EAX the original had AT THE CALL, which is the vtable pointer of `group` (`mov eax,[ecx]` right before the pushes). A plain
// `return h2::vcall<uint32_t>(...)` would return whatever the compiler had in EAX, so the first call goes through a small naked thunk that loads ECX, EAX (= vtable pointer) and
// the five stack arguments exactly like the original. The results of all the later calls are overwritten by `mov eax,esi`.
// Verified in the function lab (tests/lab/CGfxHandlerHitman2_vf180.cpp): the slot-159 mock is a naked pass-through that sometimes returns its entry EAX unchanged, else 0 or an
// object pointer; the full EAX is compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; push 0 ; push 0x10042B ; push 0x43424D52 ; push 0x68AC30 ; call [eax+0x27C]
// -- the slot-159 call of the original, with EAX = the vtable pointer at the call (a callee that returns without writing EAX hands it back).
__declspec(naked) uint32_t __stdcall CGfxHandlerHitman2_vf180_CallSlot159(uint32_t obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        push 0
        push 0x10042B
        push 0x43424D52
        push 0x68AC30
        call dword ptr [eax + 0x27C]
        ret  4
    }
}
inline void* P(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall CGfxHandlerHitman2_vf180(void* self, void* /*edx*/, void* group, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    const uint32_t esi = CGfxHandlerHitman2_vf180_CallSlot159(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(group)));
    if (esi != 0) {
        void* const obj = P(esi);
        const uint32_t edi = h2::vcall<uint32_t>(self, 175, esi, a2);
        void* const edp = P(edi);
        h2::vcall<uint32_t>(edp, 146, 0x2Fu);
        h2::callThis<uint32_t>(0x00534240, static_cast<uint8_t*>(obj) + 0xB4, a5, a6, a7);
        h2::vcall<uint32_t>(obj, 187, a3);
        h2::vcall<uint32_t>(obj, 82);
        h2::callThis<uint32_t>(0x005BBFA0, P(rd<uint32_t>(obj, 8)), 0x800000u, 0u);
        h2::vcall<uint32_t>(obj, 83);
        h2::vcall<uint32_t>(obj, 180, 1u);
        h2::vcall<uint32_t>(edp, 143, a4);
    }
    return esi;
}

} // namespace h2::impl
