// ZFollowShape_Load -- 0x0049BE00 -- ZFollowShape::Load(ZLoadGame*) (eventsbase.cpp): clear bit 0x40 of the flags dword at this+8, let the object fetch its value block (virtual call) and hand it
// to 0x0049BD90, then read four values from the load stream into the object.
//
//   uint32_t __thiscall ZFollowShape_Load(void* this, void* stream);       // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->8 &= ~0x40;                                          // `and dword ptr [esi+8],0xFFFFFFBF`: read-modify-write
//   v = this->vtable[0x24 / 4]();                              // `mov eax,[esi] ; push edi ; call [eax+0x24]`: the `push edi` is a register SAVE (popped at the end), NOT an argument: no stack argument, RET 0
//   0x0049BD90(this, v);                                       // __thiscall, ONE stack argument (RET 4)
//   0x0042BDE0(stream, this + 0x84);  0x0042BE20(stream, this + 0x90);  0x0042BDE0(stream, this + 0x91);  0x0042BDE0(stream, this + 0x76);    // stream >> dword / byte / dword / dword
//   return (r & 0xFFFFFF00) | 1;
//
// The slot 0x24/4 = 9 is read from the object's own vtable ([this]); the vtable address stored by the constructor of the class is not known to this function (it is a member of
// ZFollowShape's own class: see the limits in the hand-back). The PS2 twin reads the same shape: `pDVar1 = (**(code**)(*(int*)this + 0x28))(); GetValues(this, pDVar1);`.
// EAX: the virtual call's result is an ARGUMENT of 0x0049BD90 (not returned), but a callee that does not write EAX hands back the vtable pointer (`mov eax,[esi]` is EAX at the call), so the
// call goes through a naked preload thunk and the lab mock is a naked pass-through. The returned EAX is the last stream call's result (0x0042BDE0 ends in `mov eax,esi` on its only path)
// with `mov al,1`. Verified in the function lab (tests/lab/ZFollowShape_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZFollowShape_Load_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZFollowShape_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t vtable = h2::rd<uint32_t>(self, 0);                                                          // mov eax,[esi]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x24);   // call [eax+0x24]
    const uint32_t v = ZFollowShape_Load_CallEax0(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vtable);
    h2::callThis<uint32_t>(0x0049BD90, self, v);
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x84);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x90);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x91);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x76);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
