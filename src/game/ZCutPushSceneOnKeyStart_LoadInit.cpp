// ZCutPushSceneOnKeyStart_LoadInit -- 0x004972D0 -- load-time init of the cut-sequence "push scene on key start" object: read a value from the script record `a` (0x005C1630), store it at
// this+0x72, call slot 3 of the object at g_pSysInterface+0x1704 with three constants, then store the result of its slot 17 (one constant) at this+0x76 and return it.
//
//   uint32_t __thiscall ZCutPushSceneOnKeyStart_LoadInit(void* this, void* a);     // RET 4; EAX = the result of vf17 in full
//
//   [this+0x72] = 0x005C1630(a);                                    // __thiscall (ECX = a), plain RET; writes all of EAX on every path (checked in its asm)
//   [[sys+0x1704]].vf3(0x006AC0C0, 0x00688D40, 0);                  // call [edx+0x0C] (slot 3), 3 stack args; result ignored (overwritten)
//   r = [[sys+0x1704]].vf17(0x00688610);                            // call [edx+0x44] (slot 17), 1 stack arg; the object is re-read through the (re-read) global
//   [this+0x76] = r;  return r;
//
// Callee-EAX: EAX at the vf17 call is sys (`mov eax,[0x006A8C64]` before `mov ecx,[eax+0x1704]`), the callee class is unknown (a pointer loaded from the object), so the call goes through a naked
// preload thunk and the lab mock is a naked pass-through. The vtable of the object is the one stored by its owner; slot numbers are relative to that object's own vtable (not a constructor
// of this class). Global read twice, like the original. The three constants are addresses of .data objects (passed with h2::gaddr).
// Verified in the function lab (tests/lab/ZCutPushSceneOnKeyStart_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push a1 ; call [edx+0x44]
__declspec(naked) uint32_t __stdcall FUPSK_Call17(void* /*obj*/, uint32_t /*a1*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x44]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCutPushSceneOnKeyStart_LoadInit(void* self, void* /*edx*/, void* a) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1630, a));
    const void* const sys1 = h2::gp(0x006A8C64);
    const void* const obj1 = h2::rdp(sys1, 0x1704);
    h2::vcall<uint32_t>(obj1, 3, reinterpret_cast<uint32_t>(h2::gaddr(0x006AC0C0)), reinterpret_cast<uint32_t>(h2::gaddr(0x00688D40)), 0u);
    const void* const sys2 = h2::gp(0x006A8C64);
    const void* const obj2 = h2::rdp(sys2, 0x1704);
    const uint32_t r = FUPSK_Call17(const_cast<void*>(obj2), reinterpret_cast<uint32_t>(h2::gaddr(0x00688610)), reinterpret_cast<uint32_t>(sys2));
    h2::wr<uint32_t>(self, 0x76, r);
    return r;
}

} // namespace h2::impl
