// ZPathfinder3 vtable slot 134 -- 0x0059C280 -- fill the pending record of the pathfinder when the sequence number matches (tag 1).
//
//   uint32_t __thiscall ZPathfinder3_vf134(ZPathfinder3* this, const void* obj, const uint16_t* src1, const int32_t* src2, uint32_t a4, uint32_t key);   // RET 0x14
//
// seq = (obj->+0x37 - key - 1) (32-bit). If seq != this->+0x08: return false. Otherwise, with dst = this->+0x04 (re-read before each store):
//   dst->+0x0A = 1 (byte);  dst->+0x00 = word at src1;  dst->+0x09 = (byte) seq;  dst->+0x02 = word at src2+0;  dst->+0x04 = word at src2+4;
//   dst->+0x06 = word at src2+8;  return true. a4 is not used. Verified in the function lab (tests/lab/ZPathfinder3_vf134.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1), exactly like the original's `xor eax,eax` / `mov eax,1`: a `bool` return would leave junk in EAX bits 8..31 and callers that test
// EAX (not AL) would take the wrong branch (this crashed the pathfinder when Terminal Hospitality loaded: tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf134(void* self, void* /*edx*/, const void* obj, const void* src1, const void* src2, uint32_t /*a4*/, uint32_t key) {
    const uint32_t seq = rd<uint32_t>(obj, 0x37) - key - 1;
    if (seq != rd<uint32_t>(self, 0x08)) return 0u;
    wr<uint8_t>(rdp(self, 0x04), 0x0A, 1);
    wr<uint16_t>(rdp(self, 0x04), 0x00, rd<uint16_t>(src1, 0));
    wr<uint8_t>(rdp(self, 0x04), 0x09, static_cast<uint8_t>(seq));
    const uint16_t w0 = rd<uint16_t>(src2, 0x0);
    wr<uint16_t>(rdp(self, 0x04), 0x02, w0);
    wr<uint16_t>(rdp(self, 0x04), 0x04, rd<uint16_t>(src2, 0x4));
    const uint16_t w2 = rd<uint16_t>(src2, 0x8);
    wr<uint16_t>(rdp(self, 0x04), 0x06, w2);
    return 1u;
}

} // namespace h2::impl
