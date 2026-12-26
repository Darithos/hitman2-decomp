// ZHM2LookAroundCam_Init -- 0x004ED660 -- look-around camera Init(a, b): InitData, base Init, then resets a block of fields and sets the default zoom/limit through 0x004EA6C0.
//
//   uint32_t __thiscall ZHM2LookAroundCam_Init(ZHM2LookAroundCam* this, uint32_t a, uint32_t b);   // RET 8; EAX = the result of 0x004EA6C0
//
// callThis(0x004EE760, this);                              // ZHM2LookAroundCam_InitData, plain RET
// callThis(0x004E9F00, this, a, b);                        // base Init, RET 8
// this->0x92 = 0;  this->0x96 = 0;  this->0x12C = 0x43960000;  this->0x128 = 0x43960000;  this->0x10E = this->0x112 = this->0x116 = 0;
// r = callThis(0x004EA6C0, this, 0x43960000, 0xC1A00000);  // RET 8 (two raw float arguments: push 0xC1A00000 ; push eax=0x43960000)
// this->0x1A8 = 0;  0x1A4 = 0;  byte 0x1A1 = 0;  byte 0x1A2 = 0;  0x1F4 = 0x1F8 = 0x1FC = 0;  byte 0x200 = 0;  bytes 0x225..0x227 = 0;  dword 0x201 = 0x3F490FDB;   return r;
//
// Callee-EAX: 0x004EA6C0 begins with `mov eax,[esp+4]` and ends in `ret 8` without touching EAX again, so it always writes the full EAX (= its first argument): a plain call keeps the result.
// No global. Verified in the function lab (tests/lab/ZHM2LookAroundCam_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2LookAroundCam_Init(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x004EE760, self);
    h2::callThis<uint32_t>(0x004E9F00, self, a, b);
    h2::wr<uint32_t>(self, 0x92, 0u);
    h2::wr<uint32_t>(self, 0x96, 0u);
    h2::wr<uint32_t>(self, 0x12C, 0x43960000u);
    h2::wr<uint32_t>(self, 0x128, 0x43960000u);
    h2::wr<uint32_t>(self, 0x10E, 0u);
    h2::wr<uint32_t>(self, 0x112, 0u);
    h2::wr<uint32_t>(self, 0x116, 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x004EA6C0, self, 0x43960000u, 0xC1A00000u);
    h2::wr<uint32_t>(self, 0x1A8, 0u);
    h2::wr<uint32_t>(self, 0x1A4, 0u);
    h2::wr<uint8_t>(self, 0x1A1, 0);
    h2::wr<uint8_t>(self, 0x1A2, 0);
    h2::wr<uint32_t>(self, 0x1F4, 0u);
    h2::wr<uint32_t>(self, 0x1F8, 0u);
    h2::wr<uint32_t>(self, 0x1FC, 0u);
    h2::wr<uint8_t>(self, 0x200, 0);
    h2::wr<uint8_t>(self, 0x225, 0);
    h2::wr<uint8_t>(self, 0x226, 0);
    h2::wr<uint8_t>(self, 0x227, 0);
    h2::wr<uint32_t>(self, 0x201, 0x3F490FDBu);
    return r;
}

} // namespace h2::impl
