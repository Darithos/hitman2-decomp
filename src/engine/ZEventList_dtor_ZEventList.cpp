// ZEventList_dtor_ZEventList -- 0x00425190 -- destructor body of ZEventList: set the vtable to 0x0063F584 and free the two buffers at +4 and +8.
//
//   uint32_t __thiscall ZEventList_dtor_ZEventList(void* this);          // plain RET, no stack argument; EAX = the result of the LAST free call (see below)
//
//   eax = [this+4];  [this+0] = 0x0063F584;
//   eax = 0x004029D0(eax);                 // free helper: __cdecl, one stack argument, `push eax ; call` ... `add esp,8` after both calls; EAX at the call = the pointer being freed
//   eax = 0x004029D0([this+8]);            // [this+8] is re-read after the first call; EAX at the call = the first call's result
//   return eax;
//
// EAX AT THE RET (callee-EAX): the free helper 0x004029D0 is `mov ecx,[0x6A8C58] ; test ; jz -> jmp 0x005A0D12 ; else call [vtable+0xC] ; ret`: it can return WITHOUT writing EAX (the CRT free path)
// and then hands back the EAX it was entered with, so the second call's result depends on the first call's, and the final EAX on both. Both calls therefore go through a naked thunk that
// preloads EAX like the original (same CallCdecl1Eax thunk as ConstrainedParticleSystem_dtor); the lab mock sometimes returns its entry EAX unchanged.
// Single caller 0x00422DF4 (FreeRoutsLists): `mov ecx,esi ; call`, result unused; the convention (ECX = this, no stack argument) is from the asm.
// Verified in the function lab (tests/lab/ZEventList_dtor_ZEventList.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov eax, eaxIn ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZEventList_dtor_CallCdecl1Eax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZEventList_dtor_ZEventList(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x4);
    h2::wr<uint32_t>(self, 0x0, 0x0063F584u);
    eax = ZEventList_dtor_CallCdecl1Eax(h2::resolveCall(0x004029D0), eax, eax);
    const uint32_t second = h2::rd<uint32_t>(self, 0x8);
    eax = ZEventList_dtor_CallCdecl1Eax(h2::resolveCall(0x004029D0), eax, second);
    return eax;
}

} // namespace h2::impl
