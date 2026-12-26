// ZTRACKLNKHM2 vtable slot 423 -- 0x0050B9A0 -- set bit 0 of the byte at +0x7A3 from a flag; when the bit ends up set also store a dword at +0x79F.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf423(ZTRACKLNKHM2* this, uint32_t value, uint8_t flag);   // RET 8; EAX: see below
//
// b = (old byte with bit 0 replaced by bit 0 of `flag`);  byte +0x7A3 = b;  if (b & 1) { dword +0x79F = value; return value; }  return (caller's EAX & 0xFFFFFF00) | b;
//
// EAX AT THE RET (it was `void` until 2026-10-11; the audit hint said arg1 + computed):
//   * bit 0 of the new byte is set: MOV EAX,[ESP+4] loads `value` (arg1) and stores it at +0x79F; EAX = value, the full dword.
//   * bit 0 clear: the only writes to EAX are in AL (MOV AL,DL; XOR AL,BL; AND AL,1; XOR AL,DL = the NEW byte b, whose bit 0 is 0), bits 8..31 are the CALLER's EAX unchanged ->
//     `(entryEax & 0xFFFFFF00) | b`. The second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for such functions).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf423.cpp), full EAX compared through lab::EaxThunk. HOOKED in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf423(void* self, uint32_t entryEax, uint32_t value, uint32_t flag) {
    const uint8_t old = rd<uint8_t>(self, 0x7A3);
    const uint8_t b = static_cast<uint8_t>(((old ^ flag) & 1) ^ old);
    wr<uint8_t>(self, 0x7A3, b);
    if (b & 1) {
        wr<uint32_t>(self, 0x79F, value);
        return value;
    }
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
