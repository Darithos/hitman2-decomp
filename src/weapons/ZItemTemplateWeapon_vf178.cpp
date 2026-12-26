// ZItemTemplateWeapon vtable slot 178 -- 0x00475560 -- read three properties of `obj` into a big local scratch object that is constructed and destroyed again (the values are not used any more).
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf178(ZItemTemplateWeapon* this /*unused: ECX is overwritten*/, ZEntity* obj);          // RET 4; EAX = (dtor result & ~0xFF) | 1
//
// frame: 0x40D0 bytes (`mov eax,0x40D0 ; call 0x005A1750` = __chkstk): +0 L0, +4 L1, +8 L2, +0xC the scratch object O (the callees write into this frame: the local has the whole size).
// obj->vf34(0x006872B0 /*address of a global*/, &L1);                         // vtable +0x88, 2 stack args (RET 8); the vtable is re-read for every call
// obj->vf34(0x006873A4 /*address of a global*/, &L0);
// 0x00424330([g_pSysInterface]->0x98, L0);                                    // GeomRefToPtr, __thiscall, 1 stack arg; L0 is read back from the frame (the callee fills it); result ignored
// obj->vf34(0x006874A4 /*address of a global*/, &L2);
// 0x005B1260(&O);                                                             // constructor of the scratch object, __thiscall, plain RET (the object is 0x40C4 bytes: all the rest of the frame)
// r = 0x005B12D0(&O);                                                         // its destructor, __thiscall, plain RET
// return (r & 0xFFFFFF00) | 1;                                                // `mov al,1` after the destructor call
//
// Callee-EAX: only the destructor's result reaches EAX (bits 8..31). 0x005B12D0 writes EAX itself before any pass-through can matter (`mov eax,[esi+0x4008]` after its first call, then
// the results of its own calls), so its result does not depend on the caller's EAX (which is the constructor's `mov eax,esi` = &O). The vf34 results are ignored. The three vf34 calls
// have arg slots of an unknown class: the log of the lab compares the out pointers RELATIVE to each other (+0, +4, +8, O = +0xC) to prove the frame layout.
// Global read: 0x006A8C64 (pointer, once). Address-of: 0x006872B0, 0x006873A4, 0x006874A4. Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf178.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf178(void* /*self*/, void* /*edx*/, void* obj) {
    volatile uint8_t frame[0x40D0];                                           // the original's frame (sub esp,0x40D0 via __chkstk)
    uint8_t* const base = const_cast<uint8_t*>(&frame[0]);
    uint32_t* const l0 = reinterpret_cast<uint32_t*>(base + 0);
    uint32_t* const l1 = reinterpret_cast<uint32_t*>(base + 4);
    uint32_t* const l2 = reinterpret_cast<uint32_t*>(base + 8);
    void* const scratch = base + 0xC;
    h2::vcall<uint32_t>(obj, 34, h2::gaddr(0x006872B0), l1);
    h2::vcall<uint32_t>(obj, 34, h2::gaddr(0x006873A4), l0);
    const uint32_t v = *const_cast<volatile uint32_t*>(l0);
    h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
    h2::vcall<uint32_t>(obj, 34, h2::gaddr(0x006874A4), l2);
    h2::callThis<uint32_t>(0x005B1260, scratch);
    const uint32_t r = h2::callThis<uint32_t>(0x005B12D0, scratch);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
