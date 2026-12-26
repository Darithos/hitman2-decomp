// ZMusicControl_Load -- 0x004AA010 -- (soundcontrol.cpp) load the music control from a stream: clear flag bit 6 of this->0x08, read two bytes, three dwords and four words through the stream's
// helpers 0x0042BE20 (byte), 0x0042BDE0 (dword) and 0x0042BDA0 (word), then call the virtual method slot 9 of this (= GetInput, base target 0x00422720 `lea eax,[ecx+0x34]`, plain RET) and hand its
// result to the object's own 0x004A9EC0 (the "read DBREAD values" method, RET 4).
// Referenced only from the vtable slot at 0x0064D944 (ZMusicControl vtable stored at 0x0064D938; slot 3), no direct caller.
//
//   uint32_t __thiscall ZMusicControl_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x004A9EC0
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BE20(stream, this+0x1E3 / 0x1E4); 0x0042BDE0(stream, this+0x1F1 / 0x1F5 / 0x1F9); 0x0042BDA0(stream, this+0x1DB / 0x1DD / 0x1DF / 0x1E1);
//   in = vcall slot 9 of this (call [eax+0x24], vtable address 0x0064D938 + 9*4 = 0x0064D95C -> 0x00422720; no stack argument, pops 0);
//   r  = 0x004A9EC0(this, in)                   // __thiscall (ECX = this), one stack argument, RET 4
//
// Callee-EAX: the stream helpers write all of EAX (`mov eax,esi`, `ret 4`). The virtual call's EAX does NOT reach this function's EAX: it is pushed as the argument of 0x004A9EC0. 0x004A9EC0
// ends in `mov al,1` after `setnz dl` and writes the whole of EAX earlier on every path (`mov [esi+0x72],eax` ... the results of 0x005C1430/0x005C1330), so its bits 8..31 do not depend on the
// entry EAX: a plain call is enough, and this function's own `mov al,1` keeps them.
// Verified in the function lab (tests/lab/ZMusicControl_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusicControl_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1E3);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1E4);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1F1);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1F5);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1F9);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x1DB);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x1DD);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x1DF);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x1E1);
    const uint32_t in = h2::vcall<uint32_t>(self, 9);
    const uint32_t r = h2::callThis<uint32_t>(0x004A9EC0, self, in);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
