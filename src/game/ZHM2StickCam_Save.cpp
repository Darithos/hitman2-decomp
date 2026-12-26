// ZHM2StickCam_Save -- 0x004F5330 -- ZHM2StickCam::Save (hm2stickcam.cpp; no direct caller, vtable slot): write the base camera state, then three dwords of this to the save stream.
//
//   uint32_t __thiscall ZHM2StickCam_Save(void* this, void* ar);      // RET 4; EAX = (r3 & 0xFFFFFF00) | 1 (`mov al,1` at the end)
//
//   0x004EAB30(this, ar);                            // __thiscall, ONE stack argument (RET 4); result dead (EAX is reloaded next)
//   0x0042BDC0(ar, [this+0x1A1]);                    // operator<<(ZSaveGame*, int): __thiscall ECX = ar, ONE stack argument (RET 4); [this+0x1A1] read before the call
//   0x0042BDC0(ar, [this+0x1A5]);                    // the field is read AFTER the previous call returned
//   r3 = 0x0042BDC0(ar, [this+0x1A9]);
//   return (r3 & 0xFFFFFF00) | 1;                    // `pop edi ; mov al,1 ; pop esi ; ret 4`: only AL is written
//
// Callee-EAX: 0x0042BDC0 (23 bytes: `push esi ; mov esi,ecx ; mov eax,[esi] ; ... call [eax+0x10] ; mov eax,esi ; pop esi ; ret 4`) writes all of EAX (= its ECX) on its only path, so a plain call is
// enough and r3 = ar in the game; the lab mock returns random values, which come back in bits 8..31. The unaligned fields +0x1A1/+0x1A5/+0x1A9 are read as dwords like the original.
// Verified in the function lab (tests/lab/ZHM2StickCam_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2StickCam_Save(void* self, void* /*edx*/, void* ar) {
    h2::callThis<uint32_t>(0x004EAB30, self, ar);
    h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x1A1));
    h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x1A5));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x1A9));
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
