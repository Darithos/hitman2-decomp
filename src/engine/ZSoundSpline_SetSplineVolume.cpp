// ZSoundSpline_SetSplineVolume -- 0x004A5C20 -- (vtable slot at 0x0064D558, no direct caller) when the spline-volume flag byte is set, store a raw dword and the truncated float into the sound object's parameter block.
//
//   uint32_t __thiscall ZSoundSpline_SetSplineVolume(void* this, uint32_t a1, float x);   // RET 8; EAX: see below  (x87)
//
//   if ([this+0xA6] != 0) {                 // `mov al,[esi+0xA6] ; test al,al ; jz` (a byte compare)
//       blk = [[this+0x6E] + 0x18];         // pointer chain: this+0x6E -> object -> +0x18 -> the block written below
//       blk[0x78] = a1;                      // raw dword store (`mov edx,[esp+8] ; mov [ecx+0x78],edx`)
//       k = __ftol(x);                       // `fld [esp+0xC] ... call 0x005A145C`: x on ST0, the truncated integer returned in EAX (EDX:EAX); __ftol is __cdecl, reads no ECX
//       blk2 = [[this+0x6E] + 0x18];         // BOTH pointers are RE-READ after the call (`mov ecx,[esi+0x6E] ; mov edx,[ecx+0x18]`)
//       blk2[0x60] = k;
//   }
//
// EAX AT THE RET: flag byte set -> the __ftol result (nothing writes EAX afterwards); flag byte clear -> `mov al,[esi+0xA6]` leaves (callerEAX & 0xFFFFFF00) | 0 and nothing else writes
// it: `entryEax` with the low byte cleared (the hook stub passes the caller's EAX in EDX). ST0: the FLD is consumed by __ftol (the FPU stack is empty again), the function returns no float.
// The FLD of x is issued after the store to blk[0x78] here (the original loads it before the stores): invisible, both are plain loads/stores and nothing between them can fault differently.
// __ftol is called through h2::resolveCall (so the lab can stand a mock in) with the float in ST0 like the original; the x87 load runs in an __asm block at the live precision control.
// The spline-volume flag is the byte at +0xA6; ZSoundVolumetricSource_SetSourceVolume (0x004A5160) is the same function with the flag at +0xFA.
// Verified in the function lab (tests/lab/ZSoundSpline_SetSplineVolume.cpp, __ftol mocked, run at FNLAB_PC=24 and 53). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundSpline_SetSplineVolume(void* self, uint32_t entryEax, uint32_t a1, float x) {
    volatile uintptr_t vself = reinterpret_cast<uintptr_t>(self);
    if (h2::rd<uint8_t>(self, 0xA6) == 0u) return entryEax & 0xFFFFFF00u;
    void* const obj = h2::rdp(self, 0x6E);
    void* const blk = h2::rdp(obj, 0x18);
    h2::wr<uint32_t>(blk, 0x78, a1);
    const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
    uint32_t k;
    __asm {
        fld   dword ptr [x]
        call  ftolAddr
        mov   k, eax
    }
    void* const self2 = reinterpret_cast<void*>(vself);
    void* const obj2 = h2::rdp(self2, 0x6E);
    void* const blk2 = h2::rdp(obj2, 0x18);
    h2::wr<uint32_t>(blk2, 0x60, k);
    return k;
}

} // namespace h2::impl
