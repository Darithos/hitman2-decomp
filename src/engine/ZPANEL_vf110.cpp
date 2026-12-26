// ZPANEL vtable slot 110 -- 0x004C0E00 -- load: run the ZBOXGATEGROUP loader on the stream, then skip the rest of the current record (0x005BF900).
//
//   uint32_t __thiscall ZPANEL_vf110(ZPANEL* this, ZStream* stream);                  // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x0042F6C0, this, stream);              // ZBOXGATEGROUP_vf110: its own body only forwards ECX (= this) and the argument to 0x0043F860 and then calls 0x005BF900
// return callThis(0x005BF900, stream);             // stream->SkipRecord(); __thiscall, no stack args
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x0042F6C0 call (only `mov ecx,esi` sits between them), so the call goes
// through a small naked thunk that loads ECX and EAX first (CallThisEax0).
// The entry EAX of THIS function does not matter: 0x0042F6C0 ends in 0x005BF900 whose entry EAX is the result of 0x0043F860, which ends in 0x005BF900 whose entry EAX is the result
// of a 0x005BF8E0 / 0x005C0460 call, and both of those write all of EAX from the record data (checked in the asm), so no path of the callee chain returns the caller's EAX.
// Verified in the function lab (tests/lab/ZPANEL_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZPANEL_vf110_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPANEL_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0042F6C0, self, stream);
    return ZPANEL_vf110_CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
