// ZVehicle vtable slot 198 -- 0x005958D0 -- a call followed by a tail call, both on `this`.
//
//   uint32_t __thiscall ZVehicle_vf198(ZVehicle* this);        // plain RET
//
//   push esi ; mov esi,ecx ; call 0x00595900 ; mov ecx,esi ; pop esi ; jmp 0x00595950
//   callThis(0x00595900, this); return callThis(0x00595950, this);
//
// EAX AT THE RET: the EAX of 0x00595950, which is entered with the EAX that 0x00595900 left. BOTH callees can leave EAX partly or wholly untouched:
//   0x00595900 returns with the EAX it was entered with when [this->0x5C]->0x3D == 2 (`jz 0x00595941`) or when ->0x39 is neither 1 nor 4 (`jnz 0x00595941`), and
//              returns the vtable pointer / the vcall result on its other paths; so the CALLER's EAX reaches it (and the result is the caller's EAX on those paths);
//   0x00595950 writes only AX (`fnstsw ax`) and AL (`mov al,[esi+0x1a7]`) on its short paths, so EAX bits 16..31 are the entry EAX bits.
// Therefore this takes `uint32_t entryEax` as the second parameter (the hook stub copies the caller's EAX into EDX for it) and both calls go through a naked thunk that loads
// ECX and EAX first: the first with the entry EAX, the second with the first one's result (what the original has in EAX at the `jmp`).
// Verified in the function lab (tests/lab/ZVehicle_vf198.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov eax, eaxIn ; mov ecx, ecxv ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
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

uint32_t __fastcall ZVehicle_vf198(void* self, uint32_t entryEax) {
    const uint32_t thisv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t r = CallThisEax0(h2::resolveCall(0x00595900), thisv, entryEax);
    return CallThisEax0(h2::resolveCall(0x00595950), thisv, r);
}

} // namespace h2::impl
