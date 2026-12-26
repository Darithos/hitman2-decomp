// ZIKLNKOBJ vtable slot 253 -- 0x00471820 -- call 0x00471350, then tail call 0x00471030, both on this.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf253(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result, see below; second parameter = the caller's EAX
//
// r = callThis(0x00471350, this);       // `call 0x00471350`, ECX = this, no stack args
// return callThis(0x00471030, this);    // `mov ecx,esi; pop esi; jmp 0x00471030`, with EAX = r
//
// THE ORIGINAL NEVER WRITES EAX ITSELF and both callees can return without writing it: 0x00471350 returns at once (`jz 0x471549`) when bit 21 of [this+0x105] is clear,
// and 0x00471030 does the same when bit 0 of [this+0x105] is clear (pop edi; pop esi; add esp; ret). So the function returns the CALLER's EAX unchanged on such paths:
// the second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for exactly this), and both calls go through a naked thunk that loads
// ECX and EAX like the original did (CallThisEax0): 0x00471350 is entered with entryEax, 0x00471030 with the EAX 0x00471350 returned.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf253.cpp): the original is called through lab::EaxThunk, both lab mocks sometimes return their entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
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

uint32_t __fastcall ZIKLNKOBJ_vf253(void* self, uint32_t entryEax) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t r = CallThisEax0(h2::resolveCall(0x00471350), me, entryEax);
    return CallThisEax0(h2::resolveCall(0x00471030), me, r);
}

} // namespace h2::impl
