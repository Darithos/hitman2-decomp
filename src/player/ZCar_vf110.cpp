// ZCar vtable slot 110 -- 0x00590150 -- load from a stream: the base load (0x00595400), then two reads into this->0xFF4 and this->0xFF8, then skip a record.
//
//   uint32_t __thiscall ZCar_vf110(ZCar* this, ZStream* stream);               // RET 4; EAX = the result of the LAST call 0x005BF900 (see below)
//
// callThis(0x00595400, this, stream);                                        // ZVehicle_vf110 (RET 4); result ignored (EAX is overwritten by the next LEA)
// callThis(0x005C0460, stream, this + 0xFF4, 1);                             // stream->Read(dst, count) (RET 8); result ignored
// r = callThis(0x005C0150, stream, this + 0xFF8, 1);                         // stream->Read(dst, count) (RET 8)
// return callThis(0x005BF900, stream);                                       // stream->SkipRecord() (RET 0)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX at ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is the 0x005C0150 result (nothing touches EAX between that call and the next: `mov ecx,edi`).
// A C++ call cannot choose EAX, so the last call goes through a small naked thunk that loads ECX and EAX first (CallThisEax0). The earlier results never reach EAX.
// Verified in the function lab (tests/lab/ZCar_vf110.cpp). Not hooked into the game.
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

uint32_t __fastcall ZCar_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00595400, self, stream);
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0xFF4, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0xFF8, 1u);
    return CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
