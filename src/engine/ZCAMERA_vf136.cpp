// ZCAMERA vtable slot 136 -- 0x00430BA0 -- load a 4-float record: three raw dwords at +0x16D/+0x171/+0x175, a float at +0x179, and that float divided by
// the dword just stored at +0x175 (read back as a float) at +0x17D.
//
//   const void* __thiscall ZCAMERA_vf136(ZCAMERA* this, const float* src);   // RET 4; RETURNS src (EAX = the argument, loaded at 0x00430BA0 and never changed; callers use it)
//
// Order: this->+0x16D = src[0]; +0x171 = src[1]; +0x175 = src[2] (raw dwords); v = src[3]; +0x179 = v; +0x17D = (float)(v / (float at +0x175)).
// Verified in the function lab (tests/lab/ZCAMERA_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

const void* __fastcall ZCAMERA_vf136(void* self, void* /*edx*/, const void* src) {
    wr<uint32_t>(self, 0x16D, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(self, 0x171, rd<uint32_t>(src, 0x4));
    wr<uint32_t>(self, 0x175, rd<uint32_t>(src, 0x8));
    const float v = rd<float>(src, 0xC);
    wr<float>(self, 0x179, v);
    wr<float>(self, 0x17D, static_cast<float>(static_cast<double>(v) / rd<float>(self, 0x175)));
    return src;
}

} // namespace h2::impl
