// FUN_00571730 -- 0x00571730 (32 bytes) -- tracklnk_hm2_if (guess from the tracked row before it): callback (its address is pushed at 0x00570560 to the
// __thiscall 0x00570440): ask the object at this+0x1C for an object through its slot 311 (+0x4DC) and, when there is one, call that object's slot 171 (+0x2AC)
// with (0, 0).
//
//   uint32_t __thiscall FUN_00571730(void* this, uint32_t unused);     // RET 4 (the stack argument is never read); ECX read first (`mov ecx,[ecx+0x1C]`)
//
//   o = [this+0x1C] ;  r = o->vf311() ;            // `mov eax,[ecx] ; call [eax+0x4DC]`, no stack argument; EAX = o's vtable at the call
//   if (r) r = r->vf171(0, 0) ;                    // `mov edx,[eax] ; push 0 ; push 0 ; mov ecx,eax ; call [edx+0x2AC]`; EAX = r, EDX = r's vtable at the call
//   return r ;
// EAX AT THE RET: 0 (the vf311 result tested) or the vf171 result. Callee-EAX rule: both calls go through naked thunks that enter with the original's EAX
// (o's vtable pointer / r) and EDX (r's vtable for the second call), since a virtual callee may return without writing EAX.
// Pop counts (rule (az), from the frame, per call site): vf311 pops 0: on the r == 0 path only `ret 4` follows it and returns to the caller only if ESP is
// unchanged by the call (nothing was pushed); vf171 pops 8: only `ret 4` follows it on the other path, which needs both pushed zeros popped by the callee.
// Receivers: o = the object at this+0x1C and r = the object vf311 returns; their classes are not known (receiver unknown slot 311 / slot 171).
// EDX at the vf311 call is the CALLER's EDX in the original (never written before it); our thunk enters with another EDX (limit: a vf311 target that read
// EDX on entry would see a different value; none is known).
// No globals.
// Verified in the function lab (tests/lab/FUN_00571730.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x4DC]   with ECX = obj
__declspec(naked) uint32_t __stdcall F571730_Call311(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x4DC]
        ret  4
    }
}
// mov edx,[eax] ; push 0 ; push 0 ; mov ecx,eax ; call [edx+0x2AC]   with EAX = r
__declspec(naked) uint32_t __stdcall F571730_Call171(uint32_t /*r*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push 0
        push 0
        mov  ecx, eax
        call dword ptr [edx + 0x2AC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00571730(void* self, void* /*edx*/, uint32_t /*unused*/) {
    const uint32_t r = F571730_Call311(h2::rdp(self, 0x1C));
    if (r == 0u) return 0u;
    return F571730_Call171(r);
}

} // namespace h2::impl
