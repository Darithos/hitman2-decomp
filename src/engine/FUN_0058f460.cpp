// FUN_0058f460 -- 0x0058F460 -- (moveonspline_if.cpp; vtable slot 15 of the class whose dtor body 0x0058F3C0 stores the vtable 0x0065DC60: the dword at 0x0065DC9C = 0x0065DC60 + 15*4) a stream
// write method, the override of FUN_00563e70: call the parent version 0x00563E70(stream), then write the value of this's virtual getter (vtable entry +0x38, slot 14 of 0x0065DC60 =
// 0x0058F390 = `mov eax,0x693AB4 ; ret`, the class name "Vehicle_If") through the stream's own virtual method (vtable entry 0 of the stream).
//
//   uint32_t __thiscall FUN_0058f460(void* this, void* stream);     // RET 4; EAX = the result of the last call (stream->vf0), see below
//
//   0x00563E70(this, stream);                       // __thiscall, one stack argument (RET 4); result dead
//   eax = [this]                                    // this's vtable pointer, read after that call
//   ebx = [stream]                                  // the stream's vtable pointer, read BEFORE the getter call
//   v = call [eax+0x38](this)                       // __thiscall, no stack argument; its EAX is pushed and is also in EAX at the next call (see below)
//   return call [ebx](stream, v)                    // `push eax ; mov ecx,edi ; call [ebx]` : __thiscall on the stream, one stack argument; the slot is read at the call, EAX stays
//
// The body is the same code as FUN_00563e70 (verified, src/engine/FUN_00563e70.cpp) with another parent call; PS2 twin: none for this address.
// EAX AT THE RET and callee-EAX rule: the result of `call [ebx]` (a virtual call through a loaded pointer: any class) is returned as it is, and the callee may leave EAX untouched, so the
// original's EAX at that call (= v, the result of the +0x38 getter) comes back; and v itself is the EAX of the +0x38 call, whose callee (an override in a derived class) may leave EAX
// untouched too (EAX = this's vtable pointer at that call). Both calls therefore go through naked preload thunks that enter the callee with the original's EAX.
// Slot arities, from the asm: +0x38 pops nothing (0x0058F390 is `mov eax,imm32 ; ret`, and the caller pushes nothing and adds nothing to ESP); the stream's slot 0 pops its one argument
// (nothing adjusts ESP after it, the function ends `pop edi ; pop esi ; pop ebx ; ret 4`; the same sequence in FUN_00563e70). EBX/ESI/EDI are saved by the original; the C++ version keeps its own.
// Verified in the function lab (tests/lab/FUN_0058f460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,self ; mov eax,vtbl ; call [eax+0x38]   -- __thiscall slot without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_0058f460_CallGetter(void* /*self*/, uint32_t /*vtbl*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call dword ptr [eax + 38h]
        ret  8
    }
}
// push arg ; mov ecx,stream ; mov eax,eaxPre ; call [vtbl]   -- slot 0 of the stream: __thiscall, one stack argument (popped by the callee), EAX preloaded.
__declspec(naked) uint32_t __stdcall FUN_0058f460_CallStream0(uint32_t /*vtbl*/, void* /*stream*/, uint32_t /*arg*/, uint32_t /*eaxPre*/) {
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

uint32_t __fastcall FUN_0058f460(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00563E70, self, stream);
    const uint32_t vtbl = h2::rd<uint32_t>(self, 0);       // mov eax,[esi]
    const uint32_t svtbl = h2::rd<uint32_t>(stream, 0);    // mov ebx,[edi]
    const uint32_t v = FUN_0058f460_CallGetter(self, vtbl);
    return FUN_0058f460_CallStream0(svtbl, stream, v, v);
}

} // namespace h2::impl
