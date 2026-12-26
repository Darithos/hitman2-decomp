// ZIKLNKOBJ vtable slot 236 -- 0x004712E0 -- finish the sub-object at this+0x153: unless the byte at +0x136 is set, run its pending list, store (a2..a5), clear the 0x200000 flag, reset it, refresh.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf236(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);     // RET 0x14 (a1 is not read); EAX documented below
//
// b = byte[this+0x136];  if (b != 0) return <caller's EAX with AL = b>;            // `mov al,[esi+0x136] ; test al,al ; ... jnz ret`: only AL is written -> entryEax
// sub = this + 0x153
// callThis(0x0046FF10, sub, this);                           // RET 4, result not used
// callThis(0x0046FC90, sub, a2, a3, a4, a5);                 // RET 16; the original copies the four dwords onto its stack (`sub esp,0x10`) from its arguments 2..5
// dword[this+0x105] = dword[this+0x105] & 0xFFDFFFFF;        // read AFTER the call above (unaligned)
// r = callThis(0x0046FBC0, sub, 0, 1);                       // RET 8
// return 0x00471350(this)  with EAX = r on entry             // plain RET, no stack args, see below
//
// EAX AT THE RET (callee-EAX rule):
//   byte [this+0x136] != 0   EAX = (caller's EAX & 0xFFFFFF00) | b          (`mov al,..` is the only write)  -> the second parameter is `entryEax` (supplied by the hook stub)
//   otherwise                EAX = what 0x00471350 leaves. That routine returns early (its first test of [esi+0x105] / the sub-object / the object lookup) WITHOUT writing EAX on several paths,
//                            which hands back the EAX it was entered with, and in the original that is the 0x0046FBC0 result (only `mov ecx,esi` sits between them). 0x00471350 is therefore called
//                            through a naked thunk (ZIKLNKOBJ_vf236_CallEax0) that loads ECX and EAX first. 0x0046FBC0 writes all of EAX (`mov eax,[esp+0xc]`) before its first branch, so its own
//                            result does not depend on the EAX it is entered with.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf236.cpp), full EAX compared, entry EAX supplied through lab::EaxThunk; the 0x00471350 mock is a naked pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf236_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf236(void* self, uint32_t entryEax, uint32_t /*a1*/, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint8_t b = rd<uint8_t>(self, 0x136);
    if (b != 0u) return (entryEax & 0xFFFFFF00u) | b;
    void* const sub = static_cast<uint8_t*>(self) + 0x153;
    h2::callThis<uint32_t>(0x0046FF10, sub, self);
    h2::callThis<uint32_t>(0x0046FC90, sub, a2, a3, a4, a5);
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) & 0xFFDFFFFFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0046FBC0, sub, 0u, 1u);
    return ZIKLNKOBJ_vf236_CallEax0(h2::resolveCall(0x00471350), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r);
}

} // namespace h2::impl
