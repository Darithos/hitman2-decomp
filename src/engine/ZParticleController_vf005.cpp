// ZParticleController vtable slot 5 -- 0x00446960 -- write the particle controller to a save stream: base part, a 0x28000-byte block at +0x18, a counted table of (key, value) dword pairs, a 0x1C604-byte block.
//
//   uint32_t __thiscall ZParticleController_vf005(ZParticleController* this, ZSaveGame* stream);       // RET 4; EAX = (result of the last stream.vf4 call & 0xFFFFFF00) | 1
//
// 0x0043BBF0(this, stream)                                   (ZGEOM_vf005, __thiscall, RET 4; result ignored: overwritten by `mov eax,[esi]`)
// stream.vf4(this + 0x18, 0x28000)                           (vtable slot 4 = `call [eax+0x10]`, (pointer, byte count), the callee pops both; the vtable pointer is read AFTER the call above)
// 0x0042BDC0(stream, dword [this + 0x28018])                 (operator<<(int): __thiscall, RET 4; the dword is read AFTER the vf4 call)
// n = number of consecutive non-zero dwords at this + 0x2801C + 8*i, i = 0 .. (stops at the first zero dword or after 0x80 entries)
// 0x0042BDC0(stream, n)
// for j = 0 .. n-1:  0x0042BDC0(stream, dword [this + 0x2801C + 8j]) ; 0x0042BDC0(stream, dword [this + 0x28020 + 8j])     (each dword is read right before its own call, i.e. AFTER the previous call)
// r = stream.vf4(dword [this + 0x2841C], 0x1C604)            (the field is a POINTER to the buffer; the stream's vtable pointer is re-read here, after the loop)
// return (r & 0xFFFFFF00) | 1                                (`mov al,1` rewrites only AL: bits 8..31 are those of the last virtual call's EAX; a uint32_t, not a bool)
//
// Callee EAX audit: the stream is a ZSaveGame, whose slot 4 is 0x0042AE50 -> 0x0042AAD0 (every path writes EAX, single `ret 8` preceded by `mov eax,edx`; see the ZSaveGame_Add waiver
// in data/callee_eax_waivers.json), so r never depends on the EAX at the call (which is the pointer loaded from this+0x2841C) and a plain virtual call is exact.
// Verified in the function lab (tests/lab/ZParticleController_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleController_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    h2::vcall<uint32_t>(stream, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o + 0x18)), 0x28000u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x28018));
    uint32_t n = 0;
    while (n < 0x80u && rd<uint32_t>(self, 0x2801C + 8 * n) != 0u) ++n;
    h2::callThis<uint32_t>(0x0042BDC0, stream, n);
    for (uint32_t j = 0; j < n; ++j) {
        h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x2801C + 8 * j));
        h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x28020 + 8 * j));
    }
    const uint32_t r = h2::vcall<uint32_t>(stream, 4, rd<uint32_t>(self, 0x2841C), 0x1C604u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
