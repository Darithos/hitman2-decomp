// FUN_005fa5f0 -- 0x005FA5F0 -- "claim the next slot" method of a packed engine-database buffer object (enginedatabase.cpp): a byte flag per slot at this+0x4093+index, with a current index at this+0x4099;
// when the flag of the current index is already set, ask virtual slot 18 for another index and try that one. Returns "claimed" in AL with the upper EAX bits as left by the original.
//
//   uint32_t __thiscall FUN_005fa5f0(void* this);       // plain RET, no stack argument; EAX = (partial) see below
//
//   a0 = this + [this+0x4099] + 0x4093;                              // address of the flag of the current index (this is in EAX from the `lea`)
//   if (byte [a0] == 0) { byte [a0] = 1; return (a0 & 0xFFFFFF00) | 1; }                                          // `mov al,1`
//   r = this.vf18();                                                // call [vt+0x48], ECX = this; EAX at the call = a0
//   if (byte [this + r + 0x4093] == 0) {
//       r2 = this.vf18();                                           // second call: EAX at the call = the vtable pointer (`mov eax,[esi]`)
//       byte [this + r2 + 0x4093] = 1;  return (r2 & 0xFFFFFF00) | 1;                                            // `mov al,1`
//   }
//   return r & 0xFFFFFF00;                                          // `xor al,al`
// Callee-EAX (R1): the result r / r2 of the virtual call is the caller-visible EAX (upper 24 bits), so BOTH calls go through naked thunks that enter the callee with the original's EAX
// (a0 resp. the vtable pointer; the receiver is `this`, a class hierarchy of the engine database: any class may override slot 18). Slot 18 targets: not resolved (receiver class unknown).
// Verified in the function lab (tests/lab/FUN_005fa5f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[esp+8] ; mov edx,[ecx] ; call [edx+0x48]   (EAX preloaded with the original's value at the call)
__declspec(naked) uint32_t __stdcall FA5F0_Call18(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x48]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fa5f0(void* self, void* /*edx*/) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t idx = h2::rd<uint32_t>(self, 0x4099);
    const uint32_t a0 = me + idx + 0x4093u;
    if (h2::rd<uint8_t>(self, idx + 0x4093u) == 0) {
        h2::wr<uint8_t>(self, idx + 0x4093u, 1);
        return (a0 & 0xFFFFFF00u) | 1u;
    }
    const uint32_t r = FA5F0_Call18(self, a0);
    if (h2::rd<uint8_t>(self, r + 0x4093u) == 0) {
        const uint32_t r2 = FA5F0_Call18(self, h2::rd<uint32_t>(self, 0));
        h2::wr<uint8_t>(self, r2 + 0x4093u, 1);
        return (r2 & 0xFFFFFF00u) | 1u;
    }
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
