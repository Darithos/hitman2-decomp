// FUN_00563e70 -- 0x00563E70 -- (zonscreendisplay.cpp; vtable slot 15 of the class whose constructor stores vtable 0x0065D570: the dword at 0x0065D5AC = 0x0065D570 + 15*4; also in 0x0065D5F4 and
// 0x0065DC54; direct caller FUN_0058F460 0x0058F46A: `push edi ; mov esi,ecx ; call`, same code after the call): a stream write method. Call the base version 0x0058A400(stream), then write
// the value of this's virtual getter (vtable entry +0x38) through the stream's own virtual method (vtable entry 0 of the stream).
//
//   uint32_t __thiscall FUN_00563e70(void* this, void* stream);     // RET 4; EAX = the result of the last call (stream->vf0), see below
//
//   0x0058A400(this, stream);                       // __thiscall, one stack argument (RET 4); result dead
//   eax = [this]                                    // this's vtable pointer, read after that call
//   ebx = [stream]                                  // the stream's vtable pointer, read BEFORE the getter call
//   v = call [eax+0x38](this)                       // __thiscall, no stack argument; its EAX is pushed and is also in EAX at the next call (see below)
//   return call [ebx](stream, v)                    // `push eax ; mov ecx,edi ; call [ebx]` : __thiscall on the stream, one stack argument; the slot is read at the call, EAX stays
//
// EAX AT THE RET and callee-EAX rule: the result of `call [ebx]` (a virtual call through a loaded pointer: any class) is returned as it is, and the callee may leave EAX untouched, so the
// original's EAX at that call (= v, the result of the +0x38 getter) comes back; and v itself is the EAX of the +0x38 call, whose callee may leave EAX untouched too (EAX = this's vtable
// pointer at that call). Both calls therefore go through naked preload thunks that enter the callee with the original's EAX (FUN_00563e70_CallGetter / FUN_00563e70_CallStream0).
// Slot arities, from the asm: +0x38 pops nothing (the vtable 0x0065D570's entry 14 = 0x00563DA0 is `mov eax,imm32 ; ret`, and the caller pushes nothing and adds nothing to ESP); the stream's
// slot 0 pops its one argument (nothing adjusts ESP after it, the function ends `pop edi ; pop esi ; pop ebx ; ret 4`). The base 0x0058A400 is the same sequence (RET 4).
// EBX/ESI/EDI are saved by the original; the C++ version keeps its own.
// Verified in the function lab (tests/lab/FUN_00563e70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,self ; mov eax,vtbl ; call [eax+0x38]   -- __thiscall slot without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_00563e70_CallGetter(void* /*self*/, uint32_t /*vtbl*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call dword ptr [eax + 38h]
        ret  8
    }
}
// push arg ; mov ecx,stream ; mov eax,eaxPre ; call [vtbl]   -- slot 0 of the stream: __thiscall, one stack argument (popped by the callee), EAX preloaded.
__declspec(naked) uint32_t __stdcall FUN_00563e70_CallStream0(uint32_t /*vtbl*/, void* /*stream*/, uint32_t /*arg*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call dword ptr [edx]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00563e70(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0058A400, self, stream);
    const uint32_t vtbl = h2::rd<uint32_t>(self, 0);       // mov eax,[esi]
    const uint32_t svtbl = h2::rd<uint32_t>(stream, 0);    // mov ebx,[edi]
    const uint32_t v = FUN_00563e70_CallGetter(self, vtbl);
    return FUN_00563e70_CallStream0(svtbl, stream, v, v);
}

} // namespace h2::impl
