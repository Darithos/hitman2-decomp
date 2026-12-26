// ZIKLNKOBJ vtable slot 110 -- 0x004704A0 -- load: the ZLNKOBJ base load from a stream, then skip the rest of the stream record.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf110(ZIKLNKOBJ* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// r = 0x0047C440(this, stream)        (__thiscall, ZLNKOBJ_vf110; its result is the EAX that is live when 0x005BF900 is called)
// return 0x005BF900(stream)           (__thiscall, no stack args, plain RET)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x0047C440 call (only `mov ecx,esi` sits between them). A C++ call cannot choose
// EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZIKLNKOBJ_vf110_CallEax0), exactly like src/weapons/ZItemAmmo_vf110.cpp.
// The first call does not depend on the caller's EAX: 0x0047C440 (ZLNKOBJ_vf110) only reaches a `ret` after its own 0x005BF900 call whose entry EAX is a vf180 result.
//
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0047C440, self, stream);
    return ZIKLNKOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
