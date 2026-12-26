// ZOMNILIGHT vtable slot 110 -- 0x00443640 -- read the omni light's properties from a property stream: the base (ZLIGHT) read, then skip to the next record.
//
//   uint32_t __thiscall ZOMNILIGHT_vf110(ZOMNILIGHT* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// r = 0x00442B80(this, stream)                      (__thiscall, RET 4: the ZLIGHT base read (ZLIGHT_vf110); its result is the EAX of the next call)
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x00442B80 call (only `mov ecx,esi` sits between them). 0x00442B80 starts with
// `mov eax, fs:[0]` and ends in the result of its own last call, so it never returns the caller's EAX unchanged: r is a complete value of its own and is captured in full.
// A C++ call cannot choose EAX, so 0x005BF900 is called through a small naked thunk that loads ECX and EAX first (ZOMNILIGHT_vf110_CallEax0).
// Verified in the function lab (tests/lab/ZOMNILIGHT_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZOMNILIGHT_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZOMNILIGHT_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x00442B80, self, stream);
    return ZOMNILIGHT_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
