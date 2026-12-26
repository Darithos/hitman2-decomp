// ZHitmanActionPoison_HidePoison -- 0x00522590 -- vtable slot 10 of ZHitmanActionPoison (vtable 0x00659218, only reference: the data word 0x00659240): hide the poison vial, i.e. call vf317(0)
// on the hitman at this+8, then call vf171(1, 0) on the geometry object that the engine resolves for the reference at this+0x10.
//
//   uint32_t __thiscall ZHitmanActionPoison_HidePoison(void* this);   // plain RET, no stack argument; EAX = the result of the vf171 call (all of EAX: see Callee-EAX)
//
//   hitman = [this+8];  hitman->vf317(0);                               // call [vt+0x4F4], one stack argument (ZHITMAN2 slot target 0x00481140: RET 4); result dead
//   ref = [this+0x10];                                                  // read AFTER the virtual call
//   geom = 0x00424330(sys->0x98 /*ECX*/, ref);                          // sys = [0x006A8C64] (g_pSysInterface, used unchecked); __thiscall, 1 stack arg (RET 4), result = a pointer
//   return geom->vf171(1, 0);                                           // call [vt+0x2AC] with `push 0 ; push 1`: two stack arguments (arg1 = 1, arg2 = 0), ECX = geom
//
// Callee-EAX: vf171 is called on a pointer returned by 0x00424330 (any class), so it may return without writing EAX (or write only AL). The original's EAX at that call is `geom` itself
// (`mov edx,[eax] ; ... mov ecx,eax ; call [edx+0x2ac]`), so the call goes through a naked thunk that enters the callee with EAX = ECX = geom and returns the callee's EAX unchanged.
// 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470`, whose RET 4 paths both write the full EAX (0, or [eax+0x54]).
// Global read: 0x006A8C64 (pointer). Arity of the vf317 slot is the slot target's RET 4 for the ZHITMAN2 receiver (this+8 is the acting hitman); vf171's two arguments come from the pushes
// (the receiver class is not known statically).
// Verified in the function lab (tests/lab/ZHitmanActionPoison_HidePoison.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; push 0 ; push 1 ; mov ecx,eax ; call [edx+0x2AC]   (EAX = ECX = the object at the call)
__declspec(naked) uint32_t __stdcall HidePoison_Call171(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        push 0
        push 1
        call dword ptr [edx + 2ACh]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionPoison_HidePoison(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(h2::rdp(self, 0x08), 317, 0u);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x10);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const geom = h2::callThis<void*>(0x00424330, engine, ref);
    return HidePoison_Call171(geom);
}

} // namespace h2::impl
