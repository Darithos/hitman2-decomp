// ZLNKWHANDS vtable slot 5 -- 0x00480790 -- write the object's state to a property stream (base routine, the sub-objects at +0x293 / +0x374 / +0x30C, then a few raw fields).
//
//   uint32_t __thiscall ZLNKWHANDS_vf005(ZLNKWHANDS* this, void* stream);                // RET 4; EAX = (result of 0x0042BDC0 & 0xFFFFFF00) | 1
//
// 1. callThis(0x0046F770, this, stream)                       base routine (ZCTRLIKLNKOBJ_vf005, RET 4); result ignored by the original (it carries on whatever it returns)
// 2. callThis(0x0046FA00, this + 0x293, stream, this)         (RET 8)
// 3. (this+0x374).vf000(stream, this)      -- `mov eax,[edi+0x374] ; lea ecx,[edi+0x374] ; call [eax]`: the vtable is the dword AT +0x374, receiver = this+0x374, two stack args
// 4. (this+0x30C).vf000(stream, this)      -- same for +0x30C
// 5. stream.vf004(this+0x3DD, 12); stream.vf004(this+0x3E9, 12); stream.vf004(this+0x3F5, 12); stream.vf004(this+0x40D, 1); stream.vf004(this+0x40E, 1)
//                                           -- the stream's vtable is re-read from [stream] before each call; (pointer, byte count), the callee pops both
// 6. r = callThis(0x0042BDC0, stream, *(uint32_t*)(this + 0x205))    -- operator<<(int): re-reads the dword after all the calls above; RET 4
// 7. `pop edi ; mov al,1 ; pop esi ; ret 4`: only AL is written, so EAX = (r & 0xFFFFFF00) | 1, and r is the 0x0042BDC0 result
//
// EAX / callee: 0x0042BDC0 ends `mov eax,esi` (esi = ecx = the stream) on its only path, i.e. it writes ALL of EAX (r = stream in the real game), so no entry-EAX preload is needed;
// the results of all the other calls are dead (overwritten before the RET). The stream is any stream class (not in vtables_raw.json): its slot-4 results are dead.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    const uint32_t s = u32(stream);
    const uint32_t t = u32(self);
    h2::callThis<uint32_t>(0x0046F770, self, s);
    h2::callThis<uint32_t>(0x0046FA00, o + 0x293, s, t);
    h2::vcall<uint32_t>(o + 0x374, 0, s, t);
    h2::vcall<uint32_t>(o + 0x30C, 0, s, t);
    h2::vcall<uint32_t>(stream, 4, u32(o + 0x3DD), 0xCu);
    h2::vcall<uint32_t>(stream, 4, u32(o + 0x3E9), 0xCu);
    h2::vcall<uint32_t>(stream, 4, u32(o + 0x3F5), 0xCu);
    h2::vcall<uint32_t>(stream, 4, u32(o + 0x40D), 1u);
    h2::vcall<uint32_t>(stream, 4, u32(o + 0x40E), 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x205));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
