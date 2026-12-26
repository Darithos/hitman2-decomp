// ZCONTROL::vf195 -- 0x004BFC60 -- handle message 0x104: call vf186 and report true; any other value reports false.
//
//   uint32_t __thiscall ZCONTROL_vf195(ZCONTROL* this, uint32_t message);                              // RET 4; AL = bool; bits 8..31 see below (it was `bool` until 2026-10-11)
//
// if (message != 0x104) return false;  this.vf186();  return true;
//
// EAX AT THE RET (callee-leak fix, HOOKED in the played set): the original writes only AL on both paths.
//   message == 0x104 : `mov eax,[ecx] ; call [eax+0x2E8] ; mov al,1`  -> (vf186's EAX & 0xFFFFFF00) | 1. vf186 (slot 186: 0x004BED60, 0x004BFB60 ...) can return without
//                      writing EAX, which hands back the EAX it was called with: the VTABLE POINTER the original just loaded. The call goes through a naked thunk
//                      (ZCONTROL_vf195_CallThisEax0) that loads ECX and EAX = [this] like the original, so the upper 24 bits are then the vtable pointer's.
//   otherwise        : `xor al,al ; ret 4` -> EAX is never written except AL: bits 8..31 are the CALLER's EAX on entry -> second parameter `entryEax` (the hook stub copies the caller's
//                      EAX into EDX for functions whose second parameter is named so), result `entryEax & 0xFFFFFF00`.
//
// Verified in the function lab (tests/lab/ZCONTROL_vf195.cpp), full EAX compared on both paths (original called through lab::EaxThunk with a random entry EAX; the slot-186 mock is a
// naked EAX pass-through that sometimes returns without writing EAX / writes only AL).
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall method without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZCONTROL_vf195_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCONTROL_vf195(void* self, uint32_t entryEax, uint32_t message) {
    if (message != 0x104u) return entryEax & 0xFFFFFF00u;                      // xor al,al: bits 8..31 are the caller's EAX
    const uint32_t vtable = rd<uint32_t>(self, 0);                              // mov eax,[ecx]: EAX at the call
    const uint32_t r = ZCONTROL_vf195_CallThisEax0(rd<uint32_t>(rdp(self, 0), 186u * 4u), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vtable);
    return (r & 0xFFFFFF00u) | 1u;                                              // mov al,1
}

} // namespace h2::impl
