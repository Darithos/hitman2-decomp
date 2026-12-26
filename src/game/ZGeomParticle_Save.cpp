// ZGeomParticle_Save -- 0x004B3690 -- ZGeomParticle::Save(ZSaveGame*) (zgeomparticle.cpp): clears bit 6 of the flags at +0x08, then writes the particle's
// fields into the save stream one by one through the ZSaveGame operator<< helpers, and finally saves the embedded ZParamParticle at +0x72.
//
//   uint32_t __thiscall ZGeomParticle_Save(ZGeomParticle* this, ZSaveGame* stream);   // RET 4
//
// Callees (all __thiscall, ECX = the stream, one stack argument, RET 4, read from their asm):
//   0x0042BDC0 operator<<(int value)        0x0042BE00 operator<<(bool/byte value, pushed zero-extended)
//   0x0042BE80 operator<<(vector3* p)       0x0042BEC0 operator<<(matrix* p)
//   0x005CA3E0 ZParamParticle::Save(stream) with ECX = this+0x72.
// The dword at +0x120 is a TIMETYPE passed by value (`push ecx ; mov eax,esp ; mov [eax],ecx`): the same as a pushed dword.
// EAX: `mov al,1` after the last call, so EAX = (result of 0x005CA3E0 & 0xFFFFFF00) | 1. 0x005CA3E0 ends with `call [0x006643F4]` = 0x0042BDC0, which ends
// `mov eax,esi` (the stream) on its only path, so EAX is written by the callee on every path: no preload needed.
// Verified in the function lab (tests/lab/ZGeomParticle_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomParticle_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t kInt = 0x0042BDC0, kByte = 0x0042BE00, kVec = 0x0042BE80, kMat = 0x0042BEC0;
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    uint8_t* const p = (uint8_t*)self;
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x9E));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xA2));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0xDE));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0xE2));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0xE3));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xE4));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xF0));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xFC));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x108));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x114));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x118));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x11C));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x120));   // TIMETYPE by value
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x124));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x128));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x12C));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0x138));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0x139));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0x13A));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x13B));
    h2::callThis<uint32_t>(kByte, stream, (uint32_t)h2::rd<uint8_t>(self, 0x15D));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x145));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x151));
    h2::callThis<uint32_t>(kInt, stream, h2::rd<uint32_t>(self, 0x141));
    h2::callThis<uint32_t>(kMat, stream, (void*)(p + 0xBA));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xAE));
    const uint32_t r = h2::callThis<uint32_t>(0x005CA3E0, (void*)(p + 0x72), stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
