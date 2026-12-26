// ZIKLNKOBJ vtable slot 244 -- 0x00470990 -- make sure the object at this+0x1F5 is initialised (vf247 when its first dword is 0), then tail call 0x004722A0 on it.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf244(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result, see below
//
// p = this->0x1F5;                                   // mov eax,[esi+0x1f5]
// if (*(uint32_t*)p == 0) eax = this.vf247();        // virtual slot 0x3DC/4 = 247, no stack args; the original calls it with EAX = p
// return callThis(0x004722A0, this->0x1F5 /*re-read after the vcall*/)   // `mov ecx,[esi+0x1f5]; pop esi; jmp 0x004722a0`, with EAX = p or the vf247 result
//
// TWO CALLEES THAT CAN RETURN WITHOUT WRITING EAX: (1) 0x004722A0 does `pop esi; ret` when [ecx] is 0 (EAX untouched = the EAX at the jump: p, or the vf247 result);
// (2) the slot-247 target in every class (0x00470830) returns at once when [this+0x1f1] is 0 without writing EAX, so the EAX after the vcall is p. Both calls therefore
// go through naked thunks that load EAX like the original (VCallEax0, CallThisEax0). The pointer field at +0x1F5 is read twice, in the original's order.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf244.cpp): both lab mocks sometimes return their entry EAX unchanged. Not hooked into the game.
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
// mov ecx, self ; mov eax, eaxIn ; mov edx,[ecx] ; call [edx + 0x3DC]   -- virtual slot 247 with a chosen entry EAX.
__declspec(naked) uint32_t __stdcall VCallEax0_3DC(uint32_t self, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x3DC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf244(void* self, void* /*edx*/) {
    uint32_t eax = rd<uint32_t>(self, 0x1F5);
    if (rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 0) == 0)
        eax = VCallEax0_3DC(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax);
    return CallThisEax0(h2::resolveCall(0x004722A0), rd<uint32_t>(self, 0x1F5), eax);
}

} // namespace h2::impl
