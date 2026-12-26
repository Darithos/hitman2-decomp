// ZCAMERA_ctor -- 0x0042FED0 -- constructor of a ZCAMERA: runs the base constructor 0x0043BAF0, zeroes the sub-object at this+0x74 (0x0042FD50), installs the vtable, initialises
// the camera fields (FOV/near/far/flags...), reads the default value at [[g_pSysInterface+0x98]+0xAD8] into this+0x18, calls 0x00430BA0 (ZCAMERA_vf136) with a local rectangle
// {0, 0, 1.0f, 1.0f} and finally ORs 0x20 into the (re-read) dword at this+0x44.
//
//   void* __thiscall ZCAMERA_ctor(ZCAMERA* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (MOV EAX,ESI before the single RET)
//
// 0x0043BAF0(this, a1, a2, a3)                     (__thiscall, RET 12; base constructor, result ignored)
// 0x0042FD50(this + 0x74)                          (__thiscall, no stack args; result ignored)
// stores (in the original's order, all raw dwords; +0x18E, +0x185, +0x181, +0x18A are UNALIGNED dword stores that overlap neighbouring fields as listed):
//   +0x00 vtable 0x006405B0, +0x28 0, +0x18E 0, +0x54 1.0f, +0x18 sys-engine-value, +0x1C 0, +0x5C 0x43C80000, +0x58 0x3F9C61AA, +0x60 0x40A00000, +0x64 0x469C4000,
//   +0x6C 0, +0x70 0, +0x48 0, +0x44 0, +0x68 0, +0x38/+0x3C/+0x40 1.0f, +0x185 1.0f, +0x181 1.0f, +0x4C 0, +0x50 0, +0x2C 0, +0x30 0, +0x34 0, +0x189 (byte) 0, +0x18A 0, +0x16C (byte) 0
// g_pSysInterface (0x006A8C64) is read once (after the 0x0042FD50 call): value = [[g+0x98]+0xAD8].
// 0x00430BA0(this, &rect)                          (__thiscall, RET 4; rect = {0, 0, 1.0f, 1.0f}: 16 bytes = the original's local room; the callee reads it, result ignored)
// [this+0x44] = [this+0x44] | 0x20                 (RE-READ after the call)
// return this
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZCAMERA_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x0042FD50, static_cast<uint8_t*>(self) + 0x74);
    wr<uint32_t>(self, 0x00, 0x006405B0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint32_t>(self, 0x18E, 0u);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const eng = rdp(sys, 0x98);
    const uint32_t v = rd<uint32_t>(eng, 0xAD8);
    wr<uint32_t>(self, 0x54, 0x3F800000u);
    wr<uint32_t>(self, 0x18, v);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x5C, 0x43C80000u);
    wr<uint32_t>(self, 0x58, 0x3F9C61AAu);
    wr<uint32_t>(self, 0x60, 0x40A00000u);
    wr<uint32_t>(self, 0x64, 0x469C4000u);
    wr<uint32_t>(self, 0x6C, 0u);
    wr<uint32_t>(self, 0x70, 0u);
    wr<uint32_t>(self, 0x48, 0u);
    wr<uint32_t>(self, 0x44, 0u);
    wr<uint32_t>(self, 0x68, 0u);
    wr<uint32_t>(self, 0x38, 0x3F800000u);
    wr<uint32_t>(self, 0x3C, 0x3F800000u);
    wr<uint32_t>(self, 0x40, 0x3F800000u);
    wr<uint32_t>(self, 0x185, 0x3F800000u);
    wr<uint32_t>(self, 0x181, 0x3F800000u);
    uint32_t rect[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    wr<uint32_t>(self, 0x4C, 0u);
    wr<uint32_t>(self, 0x50, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint8_t>(self, 0x189, 0u);
    wr<uint32_t>(self, 0x18A, 0u);
    wr<uint8_t>(self, 0x16C, 0u);
    h2::callThis<uint32_t>(0x00430BA0, self, rect);
    wr<uint32_t>(self, 0x44, rd<uint32_t>(self, 0x44) | 0x20u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
