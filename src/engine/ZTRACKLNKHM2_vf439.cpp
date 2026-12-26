// ZTRACKLNKHM2 vtable slot 439 -- 0x0050D290 -- load: clear flag 0x40 in this+8, re-run the 0x0050D1F0 setup, read 1 byte into this+0x73 and the bool into this+0x72 from the load stream.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf439(ZTRACKLNKHM2* this, ZLoadGame* stream);   // RET 4; EAX = (result of the 0x0042BE20 call & 0xFFFFFF00) | 1
//
// this->0x08 &= 0xFFFFFFBF;                                // read-modify-write of the dword (`and dword ptr [esi+8],0xffffffbf`)
// v = this.vf009();                                        // [eax+0x24], no stack args; the vtable is read AFTER the store above
// callThis(0x0050D1F0, this, this->0x6E /*read after the vcall*/, v);          // __thiscall, 2 stack args (first C arg = the field, second = v), RET 8; result ignored
// stream.vf006(this + 0x73, 1);                            // [edx+0x18], 2 stack args (ptr, byte count); result ignored
// r = callThis(0x0042BE20, stream, this + 0x72);           // stream >> bool* (__thiscall, RET 4)
// return (r & 0xFFFFFF00) | 1;                             // `mov al,1` after the call: bits 8..31 are the call's result (0x0042BE20 always returns `mov eax,esi`, the stream)
//
// No callee leaks the caller's EAX (0x0043EDE0 = ZTRACKLNKHM2's slot 9, a leaf class; 0x0050D1F0 ends in a full-EAX 0x005C1240 chain; result ignored anyway). Verified in the function
// lab (tests/lab/ZTRACKLNKHM2_vf439.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf439(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 8, rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);
    h2::callThis<uint32_t>(0x0050D1F0, self, rd<uint32_t>(self, 0x6E), v);
    h2::vcall<uint32_t>(stream, 6, static_cast<uint8_t*>(self) + 0x73, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<uint8_t*>(self) + 0x72);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
