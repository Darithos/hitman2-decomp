// ZSoundAnimation_Load -- 0x004A7410 -- ZSoundAnimation::Load (soundcontrol.cpp): clears flag 0x40 of this+0x8, reads four fields from the load stream (operator>>), then lets 0x004A7210
// read the object's values from the value block returned by virtual slot 9.
//
//   uint32_t __thiscall ZSoundAnimation_Load(ZSoundAnimation* this, ZLoadGame* stream);        // RET 4 (vtable 0x0064D688 slot 3)
//
//   this[0x08] &= ~0x40;
//   0x0042BDA0(stream, &this[0x72]);          // operator>>(word): __thiscall, ECX = stream, one stack argument (RET 4)
//   0x0042BDE0(stream, &this[0x74]);          // operator>>(dword): same convention
//   0x0042BDE0(stream, &this[0x7C]);
//   0x0042BDE0(stream, &this[0x80]);
//   v = this->vf9();                          // call [vtable+0x24], no stack argument, result = EAX
//   r = 0x004A7210(this, v);                  // __thiscall, one stack argument (RET 4); its last instructions are `mov al,1 ... ret 4`, so bits 8..31 of ITS result may be the EAX it entered with
//   return (r & 0xFFFFFF00) | 1;              // `mov al,1`
// CALLEE-EAX: 0x004A7210 (511 bytes) is entered with EAX = v (the result of vf9: `push eax ; mov ecx,esi ; call`) and writes only AL at its end, so it goes through a naked preload thunk
// (EAX = v, ECX = this, one stack argument) exactly like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZSoundAnimation_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(fn, self, arg, eaxIn): ECX = self, EAX = eaxIn, push arg, call fn (the callee pops the argument), ret 16.
__declspec(naked) uint32_t __stdcall ZSoundAnimation_Load_CallEax(uintptr_t /*fn*/, const void* /*self*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSoundAnimation_Load(void* self, void* /*edx*/, void* stream) {
    const uint8_t* const me = static_cast<const uint8_t*>(self);
    auto P = [me](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + off)); };
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08);
    h2::wr<uint32_t>(self, 0x08, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, P(0x72));
    h2::callThis<uint32_t>(0x0042BDE0, stream, P(0x74));
    h2::callThis<uint32_t>(0x0042BDE0, stream, P(0x7C));
    h2::callThis<uint32_t>(0x0042BDE0, stream, P(0x80));
    const uint32_t v = h2::vcall<uint32_t>(self, 9);         // vtable 0x0064D688 slot 9 (+0x24)
    const uint32_t r = ZSoundAnimation_Load_CallEax(h2::resolveCall(0x004A7210), self, v, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
