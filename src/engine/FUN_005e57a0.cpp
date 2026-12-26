// FUN_005e57a0 -- 0x005E57A0 -- glacierhost.cpp: write six fields of this to a stream object `stream` (argument) through its virtual methods, then let the optional sub-object at this+0x24
// write itself.
//
//   uint32_t __thiscall FUN_005e57a0(void* this, void* stream);   // RET 4; EAX = the result of the LAST call: 0x005E5AA0 (when this+0x24 != 0) else stream slot 12's result
//
//   stream.vf16(&this[+4]);                  // call [vt+0x40], one argument (the address this+4)
//   stream.vf12([this+0x10]);  stream.vf12([this+0x14]);        // call [vt+0x30], one argument each
//   stream.vf11([this+0x18]);  stream.vf11([this+0x20]);        // call [vt+0x2C], one argument each
//   stream.vf12([this+0x24] != 0);           // call [vt+0x30]; EAX = 0 / 1 at the call (`xor eax,eax ; test ecx,ecx ; setnz al ; push eax`)
//   if ([this+0x24] != 0) return 0x005E5AA0(sub = [this+0x24], stream);        // thiscall on the sub-object, one argument = stream, RET 4; EAX at the call = the vf12 result
//   return the vf12 result
//
// EAX: callee-EAX rule: the stream slot 12 and 0x005E5AA0 may return without writing EAX, and the original's EAX at each call (0/1 for slot 12, then slot 12's own result for 0x005E5AA0)
// reaches the caller: both final calls go through naked preload thunks (`F57A0_CallSlot12(stream, eaxIn)` loads EAX = the pushed flag; `F57A0_CallSub(ecx, arg, eaxIn)` calls the resolved
// 0x005E5AA0 with EAX = the previous result). Slots 16, 12, 11 of the stream: receiver unknown (stream class), wide sets [0..7] / [0,1,2,3,4,7] / [0,1,2,3,4,5], each push is popped by its call.
// Convention from the asm: ECX read first (`mov edi,ecx`), one stack argument, `ret 4`; no direct caller checked. No global. Size 99.
// Verified in the function lab (tests/lab/FUN_005e57a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F57A0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// `xor eax,eax ; test ecx,ecx ; setnz al ; mov ecx,esi ; push eax ; call [edx+0x30]` : EAX = the pushed flag at the call.
__declspec(naked) uint32_t __stdcall F57A0_CallSlot12(void* /*stream*/, uint32_t /*flag*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 30h]
        ret  8
    }
}
// `push esi ; call 0x005E5AA0` with ECX = the sub-object and EAX = the previous call's result (EAX untouched in between).
__declspec(naked) uint32_t __stdcall F57A0_CallSub(void* /*ecx*/, void* /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        push esi
        push 0x005E5AA0
        call F57A0_Resolve
        add  esp, 4
        mov  esi, eax
        mov  ecx, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 20]
        call esi
        pop  esi
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e57a0(void* self, void* /*edx*/, void* stream) {
    h2::vcall<void>(stream, 16, reinterpret_cast<uint32_t>(self) + 4u);
    h2::vcall<void>(stream, 12, h2::rd<uint32_t>(self, 0x10));
    h2::vcall<void>(stream, 12, h2::rd<uint32_t>(self, 0x14));
    h2::vcall<void>(stream, 11, h2::rd<uint32_t>(self, 0x18));
    h2::vcall<void>(stream, 11, h2::rd<uint32_t>(self, 0x20));
    const uint32_t flag = h2::rd<uint32_t>(self, 0x24) != 0u ? 1u : 0u;
    uint32_t r = F57A0_CallSlot12(stream, flag);
    void* const sub = h2::rdp(self, 0x24);
    if (sub != nullptr) r = F57A0_CallSub(sub, stream, r);
    return r;
}

} // namespace h2::impl
