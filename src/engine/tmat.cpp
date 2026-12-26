// tmat -- 0x005C2B80 -- store the TRANSPOSE of a 3x3 float matrix: nine raw dword moves from the source matrix to the destination.
//
//   uint32_t __fastcall tmat(void* dst /*ECX*/, const void* src /*EDX*/);   // true register convention: ECX and EDX are inputs, no stack argument, plain RET
//
//   dst[0x18]=src[0x18]; dst[0x0C]=src[0x1C]; dst[0x00]=src[0x20]; dst[0x1C]=src[0x0C]; dst[0x10]=src[0x10];
//   dst[0x04]=src[0x14]; dst[0x20]=src[0x00]; dst[0x14]=src[0x04]; dst[0x08]=src[0x08];     // loaded and stored in exactly this order (dst may overlap src)
//   return src[0x04];                                                                       // EAX: the last `mov eax,[edx+4]` (the final load goes to EDX, not EAX): all of EAX
//
// Callers (0x00473912, 0x004743F8, ...): `lea edx,[..]; lea ecx,[..]; call 0x005C2B80`; the result is not used by the ones checked, but EAX = src[4] is reproduced anyway.
// Verified in the function lab (tests/lab/tmat.cpp), including dst == src and partial overlaps. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall tmat(void* dst, const void* src) {
    h2::wr<uint32_t>(dst, 0x18, h2::rd<uint32_t>(src, 0x18));
    h2::wr<uint32_t>(dst, 0x0C, h2::rd<uint32_t>(src, 0x1C));
    h2::wr<uint32_t>(dst, 0x00, h2::rd<uint32_t>(src, 0x20));
    h2::wr<uint32_t>(dst, 0x1C, h2::rd<uint32_t>(src, 0x0C));
    h2::wr<uint32_t>(dst, 0x10, h2::rd<uint32_t>(src, 0x10));
    h2::wr<uint32_t>(dst, 0x04, h2::rd<uint32_t>(src, 0x14));
    h2::wr<uint32_t>(dst, 0x20, h2::rd<uint32_t>(src, 0x00));
    const uint32_t e = h2::rd<uint32_t>(src, 0x04);
    h2::wr<uint32_t>(dst, 0x14, e);
    h2::wr<uint32_t>(dst, 0x08, h2::rd<uint32_t>(src, 0x08));
    return e;
}

} // namespace h2::impl
