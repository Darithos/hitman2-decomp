// ZItemAmmo vtable slot 110 -- 0x00478360 -- read the item's properties from a property stream, then read the ammo count (dword at +0x82).
//
//   uint32_t __thiscall ZItemAmmo_vf110(ZItemAmmo* this, void* stream);                  // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x00473580(this, stream)                          (__thiscall, the ZItem base read; result ignored)
// 0x005C0460(stream, this + 0x82, 1)                (__thiscall on the stream: read 1 int into this+0x82; result kept: it is EAX when 0x005BF900 is called)
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0460 call (only `mov ecx,edi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZItemAmmo_vf110_CallEax0).
//
// Verified in the function lab (tests/lab/ZItemAmmo_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemAmmo_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItemAmmo_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x00473580, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0x82, 1u);
    return ZItemAmmo_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
