// ZTRACKLNKHM2::vf421 -- 0x00509720 -- set bit 1 of the byte at this+0x7A4 from bit 0 of the argument; when it ends up clear, vf62(0x10, 0).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf421(ZTRACKLNKHM2* this, uint32_t flag);    // RET 4 (only the low byte of the argument is used); EAX: see below
//
// b = this->0x7A4;  b = (b & ~2) | ((flag << 1) & 2);  this->0x7A4 = b;  if (!(b & 2)) return this.vf62(0x10, 0);  return (caller's EAX & 0xFFFFFF00) | b;
//
// EAX AT THE RET (it was `void` until 2026-10-11; the audit hint said call + computed):
//   * bit 1 of the new byte is set: the original never wrote more than AL (MOV AL,[ESP+4]; SHL AL,1; XOR AL,DL; AND AL,2; XOR AL,DL = the NEW byte b), bits 8..31 are the CALLER's EAX
//     unchanged -> `(entryEax & 0xFFFFFF00) | b`. The second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for such functions).
//   * bit 1 clear: EAX = the result of the vf62(0x10, 0) call (the last instruction before the RET). vf62 of ZTRACKLNKHM2 (0x0043D610, a ZActor method, RET 8) has a single RET that
//     is always preceded by MOV EAX,ESI, so it writes EAX on every path and a plain virtual call returns what the original returns (the EAX at the call, the vtable pointer, is not observable).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf421.cpp), full EAX compared through lab::EaxThunk. HOOKED in the played set.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf421(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t old = rd<uint8_t>(self, 0x7A4);
    const uint8_t now = static_cast<uint8_t>((old & ~2u) | ((flag << 1) & 2u));
    wr<uint8_t>(self, 0x7A4, now);
    if ((now & 2u) == 0) return h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
    return (entryEax & 0xFFFFFF00u) | now;
}

} // namespace h2::impl
