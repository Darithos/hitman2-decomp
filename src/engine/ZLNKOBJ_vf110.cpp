// ZLNKOBJ vtable slot 110 -- 0x0047C440 -- load two name strings from a stream and resolve each through vf180, keeping the results at this->0x5C and this->0x60.
//
//   uint32_t __thiscall ZLNKOBJ_vf110(ZLNKOBJ* this, ZStream* stream);               // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x0047E340, this, stream);                                               // base load (a bare `ret 4` stub in this exe, still called)
// char frame[0x400];  bufA = frame, bufB = frame + 0x200;                            // the original's two 512-byte stack buffers, contiguous
// callThis(0x005C05D0, stream, bufA);  callThis(0x005C05D0, stream, bufB);           // stream->ReadString(buf): the real callee fills the whole 512-byte region
// this->0x5C = this.vf180(bufA, this + 0x64);   this->0x60 = this.vf180(bufB, this + 0x68);
// return callThis(0x005BF900, stream);                                               // stream->SkipRecord()
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX at
// ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is the second vf180 call's result (nothing touches EAX between `mov [esi+0x60],eax` and the call). A C++ call cannot
// choose EAX, so the call goes through a small naked thunk that loads EAX with that result first (CallThisEax0). Stored `this` fields are written in the original's order.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t frame[0x400];                                   // the original: sub esp,0x400 -- bufA = frame (0x200 bytes), bufB = frame + 0x200 (0x200 bytes)
    uint8_t* const bufA = frame;
    uint8_t* const bufB = frame + 0x200;
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005C05D0, stream, bufA);
    h2::callThis<uint32_t>(0x005C05D0, stream, bufB);
    wr<uint32_t>(self, 0x5C, h2::vcall<uint32_t>(self, 180, bufA, static_cast<uint8_t*>(self) + 0x64));
    const uint32_t r2 = h2::vcall<uint32_t>(self, 180, bufB, static_cast<uint8_t*>(self) + 0x68);
    wr<uint32_t>(self, 0x60, r2);
    return CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r2);
}

} // namespace h2::impl
