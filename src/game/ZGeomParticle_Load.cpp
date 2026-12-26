// ZGeomParticle_Load -- 0x004B3830 -- ZGeomParticle::Load(ZLoadGame*) (zgeomparticle.cpp): clears bit 6 of the flags at +0x08, then reads the particle's
// fields from the load stream one by one through the ZLoadGame operator>> helpers (each gets the field's address), and finally loads the embedded
// ZParamParticle at +0x72.
//
//   uint32_t __thiscall ZGeomParticle_Load(ZGeomParticle* this, ZLoadGame* stream);   // RET 4
//
// Callees (all __thiscall, ECX = the stream, one stack argument = a field address, RET 4, read from their asm):
//   0x0042BDE0 operator>>(int*)   0x0042BE20 operator>>(bool*)   0x0042BEA0 operator>>(vector3*)   0x0042BEE0 operator>>(matrix*)
//   0x005CA430 ZParamParticle::Load(stream) with ECX = this+0x72.
// EAX: `mov al,1` after the last call, so EAX = (result of 0x005CA430 & 0xFFFFFF00) | 1. 0x005CA430 ends with `call [0x006643FC]` = 0x0042BDE0, which ends
// `mov eax,esi` (the stream) on its only path: the callee writes EAX on every path, no preload needed.
// Verified in the function lab (tests/lab/ZGeomParticle_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomParticle_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t kInt = 0x0042BDE0, kByte = 0x0042BE20, kVec = 0x0042BEA0, kMat = 0x0042BEE0;
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    uint8_t* const p = (uint8_t*)self;
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x9E));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xA2));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0xDE));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0xE2));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0xE3));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xE4));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xF0));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xFC));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x108));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x114));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x118));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x11C));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x120));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x124));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x128));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x12C));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0x138));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0x139));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0x13A));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x13B));
    h2::callThis<uint32_t>(kByte, stream, (void*)(p + 0x15D));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x145));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0x151));
    h2::callThis<uint32_t>(kInt, stream, (void*)(p + 0x141));
    h2::callThis<uint32_t>(kMat, stream, (void*)(p + 0xBA));
    h2::callThis<uint32_t>(kVec, stream, (void*)(p + 0xAE));
    const uint32_t r = h2::callThis<uint32_t>(0x005CA430, (void*)(p + 0x72), stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
