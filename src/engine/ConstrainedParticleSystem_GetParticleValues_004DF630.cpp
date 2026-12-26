// ConstrainedParticleSystem::GetParticleValues -- 0x004DF630 -- copy several vectors/floats of particle `index` out to the caller's buffers (0x34-byte records, array at this->+0x0F).
//
//   uint32_t __thiscall ConstrainedParticleSystem::GetParticleValues(ConstrainedParticleSystem* this, int index, void* outPos, void* outV24, void* outMass, void* outV18);   // RET 0x14
//
// rec = (this->+0x0F) + index * 0x34
//   0x004DF010(rec, outPos)        __thiscall, 1 stack arg: copies rec+0x0C..0x17 (3 dwords) to outPos     (result ignored)
//   then, EACH time re-reading the array pointer this->+0x0F (the callee's mock or an output buffer may have changed it):
//   outV24[0..2]  = rec+0x24..0x2F   (read, write, read, write ... in order)
//   *outMass      = rec+0x30         (one dword)
//   outV18[0..2]  = rec+0x18..0x23   (read, write, read, write ... in order)
//
// EAX: the last instruction that touches EAX is `mov eax,[eax+8]` = the dword read from rec+0x20 (the third dword of the last copy, read BEFORE its store), so the function
// RETURNS that raw dword (not a pointer); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetParticleValues_004DF630.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_GetParticleValues_004DF630(void* self, void* /*edx*/, int32_t index, void* outPos, void* outV24, void* outMass, void* outV18) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    h2::callThis<uint32_t>(0x004DF010, static_cast<uint8_t*>(rdp(self, 0x0F)) + off, outPos);
    // copy 1: rec+0x24.. -> outV24
    const uint8_t* src = static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x24;
    uint32_t t = rd<uint32_t>(src, 0x0);
    wr<uint32_t>(outV24, 0x0, t);
    t = rd<uint32_t>(src, 0x4);
    wr<uint32_t>(outV24, 0x4, t);
    t = rd<uint32_t>(src, 0x8);
    wr<uint32_t>(outV24, 0x8, t);
    // the mass dword
    t = rd<uint32_t>(static_cast<uint8_t*>(rdp(self, 0x0F)) + off, 0x30);
    wr<uint32_t>(outMass, 0x0, t);
    // copy 2: rec+0x18.. -> outV18 (EAX = the third dword read)
    src = static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x18;
    t = rd<uint32_t>(src, 0x0);
    wr<uint32_t>(outV18, 0x0, t);
    t = rd<uint32_t>(src, 0x4);
    wr<uint32_t>(outV18, 0x4, t);
    t = rd<uint32_t>(src, 0x8);
    wr<uint32_t>(outV18, 0x8, t);
    return t;
}

} // namespace h2::impl
