// ZHitmanActionRetrieveSniper_PlaceSuitcase -- 0x005271B0 -- ZHitmanActionRetrieveSniper::PlaceSuitcase (called from Execute 0x00526E3B: `mov ecx,esi ; call`, nothing pushed): put the
// suitcase at a fixed local offset (0, 0, -75.0f) through two virtual calls.
//
//   uint32_t __thiscall ZHitmanActionRetrieveSniper_PlaceSuitcase(void* this);     // plain RET, no stack argument; EAX = the result of the LAST virtual call (slot 31), all of EAX
//
//   float v[3] = { 0.0f, 0.0f, -75.0f (0xC2960000) };         // 12-byte local frame (`sub esp,0xc`; the original's buffer is exactly this big)
//   this[+0x10]->vf34(v);                                      // call [vt+0x88], one stack argument (the pointer to v); result ignored
//   return this[+0xC]->vf31(v);                                // call [vt+0x7C], one stack argument; ECX = the object at this+0x0C, vtable re-read after the first call
//
// Callee-EAX (R1): the slot-31 call is the last instruction before `ret`, so its EAX is ours. A virtual callee of unknown class may return without writing EAX, then the original returns
// the EAX it had at the call = the vtable pointer (`mov eax,[ecx]`): the call goes through a naked thunk that loads ECX and EAX like the original (the lab mocks sometimes return
// without writing EAX or only AL). The slot-34 result is dead (overwritten by the `mov eax,[ecx]` that follows).
// Verified in the function lab (tests/lab/ZHitmanActionRetrieveSniper_PlaceSuitcase.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[obj] ; mov eax,[ecx] ; push buf ; call [eax+0x7C]      (EAX = the vtable pointer at the call; the vtable is read right before the call, as in the original)
__declspec(naked) uint32_t __stdcall PlaceSuitcase_Call7C(void* /*obj*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 7Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionRetrieveSniper_PlaceSuitcase(void* self, void* /*edx*/) {
    void* const obj1 = h2::rdp(self, 0x10);
    uint32_t v[3];
    v[0] = 0u;
    v[1] = 0u;
    v[2] = 0xC2960000u;
    h2::vcall<uint32_t>(obj1, 34, static_cast<void*>(v));
    void* const obj2 = h2::rdp(self, 0x0C);
    return PlaceSuitcase_Call7C(obj2, v);
}

} // namespace h2::impl
