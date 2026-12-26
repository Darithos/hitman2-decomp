// ZLNKWHANDS vtable slot 6 -- 0x00480830 -- load the object's saved state from a stream (base loads, two embedded sub-objects, five raw blocks, one int).
//
//   uint32_t __thiscall ZLNKWHANDS_vf006(ZLNKWHANDS* this, ZLoadGame* stream);      // RET 4; EAX = (EAX of the last call, 0x0042BDE0 -> the stream pointer) with AL = 1
//
//   0x0046F7C0(this, stream);                               // ZCTRLIKLNKOBJ_vf006 (__thiscall, RET 4): base load, result (AL) ignored
//   0x0046FAA0(this + 0x293, stream, this);                 // __thiscall on the sub-object at +0x293, RET 8, args (stream, this)
//   (this + 0x374)->vf001(stream, this);                    // embedded sub-object (vtable 0x0064ADEC, built by 0x0047FF60 with kind 0x15): slot 1 (+0x04), RET 8
//   (this + 0x30C)->vf001(stream, this);                    // embedded sub-object (kind 0x11): same slot
//   stream->vf006(this + 0x3DD, 0x0C);                      // slot 6 (+0x18) of the stream, RET 8: (destination, byte count) -- the vtable pointer is re-read before every call
//   stream->vf006(this + 0x3E9, 0x0C);   stream->vf006(this + 0x3F5, 0x0C);
//   stream->vf006(this + 0x40D, 0x01);   stream->vf006(this + 0x40E, 0x01);
//   r = 0x0042BDE0(stream, this + 0x205);                   // operator>>(int*) (__thiscall, RET 4): reads 4 bytes into this+0x205, returns the stream
//   return (r & 0xFFFFFF00) | 1;                            // `mov al,1`: only AL is written after the last call, bits 8..31 are the callee's EAX (the stream pointer)
//
// EAX: the last call 0x0042BDE0 writes EAX in full (`mov eax,esi`), so the upper 24 bits are its result; the function then sets AL = 1. The earlier call results are dead (overwritten).
// The return value is the usual `bool` convention of a load method (AL = 1); a bool would hand the callers junk upper bits, hence uint32_t with the exact value.
// Assumptions the lab cannot check: slot 1 of the sub-objects pops two arguments (0x00480030 is RET 8) and slot 6 of the stream pops two (the ZLoadGame/ZSaveGame stream's read-bytes method);
// 0x0046F7C0 / 0x0046FAA0 / 0x0042BDE0 are mocked in the lab (their real bodies are other functions).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0046F7C0, self, stream);
    h2::callThis<uint32_t>(0x0046FAA0, base + 0x293, stream, self);
    h2::vcall<uint32_t>(base + 0x374, 1, stream, self);
    h2::vcall<uint32_t>(base + 0x30C, 1, stream, self);
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(base + 0x3DD), 0x0Cu);
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(base + 0x3E9), 0x0Cu);
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(base + 0x3F5), 0x0Cu);
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(base + 0x40D), 0x01u);
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(base + 0x40E), 0x01u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(base + 0x205));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
