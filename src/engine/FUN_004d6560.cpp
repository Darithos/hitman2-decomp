// FUN_004d6560 -- 0x004D6560 (hm2lights.cpp) -- reader ("Load") of a light object, counterpart of FUN_004d64f0: clears flag 0x40 of this+0x08, runs the base reader 0x004D5EB0, reads five fields from a
// ZLoadGame stream, runs LoadInit 0x004D6450 and finally 0x004D5D30 with the byte this[0x76].
//
//   uint32_t __thiscall FUN_004d6560(void* this, void* stream);   // RET 4; EAX = (result of 0x004D5D30 & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   0x004D5EB0(this, stream);                                      // __thiscall, one stack argument, RET 4; result ignored
//   stream >> (int*)(this+0x81) >> (int*)(this+0x85) (0x0042BDE0) ; stream >> (char**)(this+0x89) (0x0042BFA0) ; stream >> (bool*)(this+0x8D) (0x0042BE20) ; stream >> (short*)(this+0x7D) (0x0042BDA0)
//   r0 = 0x004D6450(this);                                         // LoadInit, __thiscall, no stack argument, plain RET; EAX = result of its last call
//   r  = 0x004D5D30(this, (uint8_t)this[0x76]);                    // __thiscall, one stack argument, RET 4
//
// Callee-EAX: 0x004D5D30 returns WITHOUT writing EAX when this[0x72] == 0 (`jz 0x004D5E73` right after the prologue), i.e. EAX = its entry EAX, which is the result r0 of 0x004D6450 (nothing in
// between writes EAX: `xor edx,edx ; mov dl,[esi+0x76] ; mov ecx,esi ; push edx`). The call therefore goes through a naked preload thunk (CallThisEax1) that loads EAX = r0 first.
// The stream operators write all of EAX (`mov eax,esi`).
// Verified in tests/lab/FUN_004d6560.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push arg ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax1_6560(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004d6560(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004D5EB0, self, stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x81);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x85);
    h2::callThis<uint32_t>(0x0042BFA0, stream, o + 0x89);
    h2::callThis<uint32_t>(0x0042BE20, stream, o + 0x8D);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x7D);
    const uint32_t r0 = h2::callThis<uint32_t>(0x004D6450, self);
    const uint32_t r = CallThisEax1_6560(h2::resolveCall(0x004D5D30), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r0, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x76)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
