// ZBoneModifyBase::GetParticlePos -- 0x00613980 -- (zbonemodifybase.cpp) zero the output vector, then (when a ragdoll is held at this+0x264) let it fill it: returns true when there is a ragdoll.
//
//   bool __thiscall ZBoneModifyBase_GetParticlePos(void* this, float* outPos, uint32_t index);     // RET 8; the result is in AL only (see below)
//
//   out[0] = out[1] = out[2] = 0 ;                                    // three dwords, in this order
//   ecx = [this+0x264] ;  if (ecx == 0) { al = 0 ; return ; }
//   0x00614CE0(ecx, outPos, index) ;                                  // FUN_00614ce0: __thiscall, RET 8 (read from its asm), EAX at the call = outPos; the result is not used
//   al = 1 ; return ;
// EAX AT THE RET: `xor al,al` / `mov al,1` write only AL, so the upper 24 bits are what EAX held: on the null path `mov eax,[esp+4]` left EAX = outPos, so EAX = outPos & 0xFFFFFF00; on the
// call path EAX = (the callee's EAX & 0xFFFFFF00) | 1. 0x00614CE0 ends in an indirect call (through the .rdata pointer to 0x004DF4C0) whose EAX it returns, so the call goes through a naked
// preload thunk that enters it with EAX = outPos; the lab mock is a naked pass-through. Declared uint32_t: callers test AL only, but the full EAX is reproduced.
// Verified in the function lab (tests/lab/ZBoneModifyBase_GetParticlePos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall callee with TWO stack arguments (RET 8); a1 is the first C argument (pushed last).
__declspec(naked) uint32_t __stdcall ZBoneModifyBase_GetParticlePos_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZBoneModifyBase_GetParticlePos(void* self, void* /*edx*/, void* outPos, uint32_t index) {
    h2::wr<uint32_t>(outPos, 0, 0u);
    h2::wr<uint32_t>(outPos, 4, 0u);
    h2::wr<uint32_t>(outPos, 8, 0u);
    const uint32_t sub = h2::rd<uint32_t>(self, 0x264);
    const uint32_t out = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(outPos));
    if (sub == 0) return out & 0xFFFFFF00u;
    const uint32_t r = ZBoneModifyBase_GetParticlePos_CallThisEax2(h2::resolveCall(0x00614CE0), sub, out, out, index);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
