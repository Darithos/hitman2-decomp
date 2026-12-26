// FUN_0048c620 -- 0x0048C620 -- checkinside.cpp method (the Load of the class: ZLoadGame* argument): clear bit 0x40 of the flags dword at this+8, let the object fetch its value block (virtual
// call) and hand it to 0x004FDA30, then read four values from the load stream into the object.
//
//   uint32_t __thiscall FUN_0048c620(void* this, void* stream);       // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->8 &= ~0x40;                                          // `and dword ptr [esi+8],0xFFFFFFBF`: read-modify-write
//   v = this->vtable[0x24 / 4]();                              // `mov eax,[esi] ; push edi ; call [eax+0x24]`: the `push edi` is a register SAVE (popped before `ret 4`), NOT an argument: RET 0
//   0x004FDA30(this, v);                                       // __thiscall, ONE stack argument (RET 4)
//   0x0042BE20(stream, this + 0x88);  0x0042BE20(stream, this + 0x89);  0x0042BDE0(stream, this + 0x76);  0x0042BDE0(stream, this + 0x72);      // stream >> byte / byte / dword / dword
//   return (r & 0xFFFFFF00) | 1;
//
// The slot 0x24/4 = 9 is read from the object's own vtable ([this]); the vtable address stored by the constructor of this class is not known to this function.
// EAX: the virtual call's result is an ARGUMENT of 0x004FDA30 (not returned), but a callee that does not write EAX hands back the vtable pointer (`mov eax,[esi]` is EAX at the call), so the call
// goes through a naked preload thunk and the lab mock is a naked pass-through. The returned EAX is the last stream call's result (0x0042BDE0 ends in `mov eax,esi` on its only path) with `mov al,1`.
// Verified in the function lab (tests/lab/FUN_0048c620.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0048c620_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0048c620(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t vtable = h2::rd<uint32_t>(self, 0);                                                          // mov eax,[esi]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x24);   // call [eax+0x24]
    const uint32_t v = FUN_0048c620_CallEax0(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vtable);
    h2::callThis<uint32_t>(0x004FDA30, self, v);
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x88);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x89);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x76);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x72);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
