// ConstrainedParticleSystem::SetParticleValues (4-argument overload) -- 0x004DF6A0 -- set position, vector at +0x24 and the float at +0x30 of particle `index`
// (0x34-byte records, array at this->+0x0F).
//
//   uint32_t __thiscall ConstrainedParticleSystem::SetParticleValues(ConstrainedParticleSystem* this, int index, const void* pos, const void* v24, float mass);   // RET 0x10
//
// rec = (this->+0x0F) + index * 0x34
//   0x004DEFB0(rec, pos, 1)         __thiscall, 2 stack args (C order: pos, then the byte flag 1); sets rec+0x0C from pos; result ignored
//   then the array pointer is read AGAIN:  rec+0x24..0x2F = v24[0..2]   (read, write, read, write ... in order)
//   then the array pointer is read AGAIN:  rec+0x30 = mass              (FLD m32 / FSTP m32: a signalling NaN comes out quiet; done with the real instructions)
//
// EAX: the original's EAX is the `lea eax,[ecx+esi+0x24]` of the SECOND array pointer read (the destination of the vector copy, a pointer into the array) and nothing writes
// EAX afterwards, so the function RETURNS rec2+0x24; callers may read it. `mass` is passed as its raw bits (uint32_t) so that the 4 bytes pushed by the caller are kept.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticleValues_004DF6A0.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_SetParticleValues_004DF6A0(void* self, void* /*edx*/, int32_t index, const void* pos, const void* v24, uint32_t massBits) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    h2::callThis<uint32_t>(0x004DEFB0, static_cast<uint8_t*>(rdp(self, 0x0F)) + off, pos, 1u);
    uint8_t* const dst = static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x24;
    uint32_t t = rd<uint32_t>(v24, 0x0);
    wr<uint32_t>(dst, 0x0, t);
    t = rd<uint32_t>(v24, 0x4);
    wr<uint32_t>(dst, 0x4, t);
    t = rd<uint32_t>(v24, 0x8);
    wr<uint32_t>(dst, 0x8, t);
    void* const massp = static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x30;
    __asm {
        mov   edx, massp
        fld   dword ptr [massBits]
        fstp  dword ptr [edx]
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
}

} // namespace h2::impl
