// ZTRACKLNKHM2 vtable slot 389 -- 0x0050A630 -- pick one of three cached dwords depending on the track-link's flag byte at +0x7A3 and on the name of the object returned by vf309 (slot 0x4D4/4),
// otherwise tail-jump to 0x0046A050 (ZActor_vf389).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf389(ZTRACKLNKHM2* this);                    // RET 0; EAX = the dword picked, 0, or the jump target's EAX
//
//   f = *(uint8_t*)(this+0x7A3);
//   if ((int8_t)f >= 0)  return 0;                                                  // xor eax,eax
//   if (f & 1)           return *(uint32_t*)(this+0x79F);
//   obj = this.vf309();                                                             // slot 309; EAX at the call = this's vtable pointer (`mov eax,[edi]`)
//   if (obj != 0) {
//       p = obj.vf177();                                                            // slot 0x2C4/4 = 177 of OBJ's class (any class), EAX at the call = obj; ESI = result (a pointer, dereferenced unchecked)
//       s = *(char**)(p+4);  if (!s) s = (char*)0x00684A94;                         // default string
//       if (__strcmpi(s, (char*)0x0068E118) == 0) return *(uint32_t*)(this+0x78B);  // __cdecl, result tested only
//       s = *(char**)(p+4);  if (!s) s = (char*)0x00684A94;                         // the original re-reads [p+4] (the first call may have changed memory)
//       if (__strcmpi(s, (char*)0x0068E110) == 0) return *(uint32_t*)(this+0x793);
//   }
//   return 0x0046A050(this);                                                        // tail call (`mov ecx,edi ; jmp`), no stack arguments
//
// EAX AT THE RET: the slot 309 / slot 177 results are the callees' EAX with their entry EAX as the fallback (vf309 is `jmp [..]` through a subobject; vf177 targets exist in 12 variants), so both
// calls go through a naked thunk that preloads EAX like the original (ZTRACKLNKHM2_vf389_VCallEax0). The tail target 0x0046A050 starts with `mov eax,[edi]`, so its result does not depend on
// the caller's EAX: a plain call is exact there.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf389.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; call [edx + slot*4]    (no stack arguments, EAX preloaded with eaxIn)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf389_VCallEax0(void* obj, uint32_t slot, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax * 4]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf389(void* self, void* /*edx*/) {
    const uint8_t f = rd<uint8_t>(self, 0x7A3);
    if ((f & 0x80u) == 0) return 0u;
    if (f & 1u) return rd<uint32_t>(self, 0x79F);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(
        ZTRACKLNKHM2_vf389_VCallEax0(self, 309, rd<uint32_t>(self, 0))));
    if (obj != nullptr) {
        const void* const p = reinterpret_cast<const void*>(static_cast<uintptr_t>(
            ZTRACKLNKHM2_vf389_VCallEax0(obj, 177, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)))));
        const char* s = static_cast<const char*>(rdp(p, 4));
        if (s == nullptr) s = reinterpret_cast<const char*>(0x00684A94);
        if (h2::callCdecl<int32_t>(0x00619070, s, reinterpret_cast<const char*>(0x0068E118)) == 0) return rd<uint32_t>(self, 0x78B);
        s = static_cast<const char*>(rdp(p, 4));
        if (s == nullptr) s = reinterpret_cast<const char*>(0x00684A94);
        if (h2::callCdecl<int32_t>(0x00619070, s, reinterpret_cast<const char*>(0x0068E110)) == 0) return rd<uint32_t>(self, 0x793);
    }
    return h2::callThis<uint32_t>(0x0046A050, self);
}

} // namespace h2::impl
