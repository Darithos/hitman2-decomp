// ZLoadGame::Get -- 0x0042BA80 -- copy `n` bytes from the stream cursor into `dst` and advance the cursor.
//
//   void* __thiscall ZLoadGame_Get_0042BA80(ZLoadGame* this, void* dst, uint32_t n);   // RET 8; EAX = *(this+0xC) RE-READ after the copy (the stream object pointer)
//
//   P = *(this+0xC);  src = *(P+0xC) + *(P+4);
//   forward `rep movsd` (n >> 2 dwords) then `rep movsb` (n & 3 bytes) src -> dst (explicit loops: overlapping buffers, and even a dst that covers this+0xC or P+0xC, behave as the string op);
//   P2 = *(this+0xC);  *(P2+0xC) = *(P2+0xC) + n;  return P2;                       // both fields are read again after the copy
// Verified in the function lab (tests/lab/ZLoadGame_Get_0042BA80.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_Get_0042BA80(void* self, void* /*edx*/, void* dst, uint32_t n) {
    const void* const p = h2::rdp(self, 0xC);
    const uint32_t srcAddr = h2::rd<uint32_t>(p, 0xC) + h2::rd<uint32_t>(p, 4);
    const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(srcAddr));
    uint8_t* d = static_cast<uint8_t*>(dst);
    for (uint32_t k = n >> 2; k != 0; --k) {                               // rep movsd
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    for (uint32_t k = n & 3u; k != 0; --k) {                               // rep movsb
        const uint8_t v = *reinterpret_cast<const volatile uint8_t*>(s);
        *reinterpret_cast<volatile uint8_t*>(d) = v;
        ++s;
        ++d;
    }
    void* const p2 = h2::rdp(self, 0xC);                                   // re-read: the copy may have overwritten it
    h2::wr<uint32_t>(p2, 0xC, h2::rd<uint32_t>(p2, 0xC) + n);
    return p2;
}

} // namespace h2::impl
