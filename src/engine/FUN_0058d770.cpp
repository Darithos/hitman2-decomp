// FUN_0058d770 -- 0x0058D770 -- zgeom_if.cpp (the same shape as 0x00584AB0 and 0x0058F460): save/serialize step: run the parent's step 0x0058F460, then hand this's class-name string to the
// argument object's slot 0.
//
//   uint32_t __thiscall FUN_0058d770(void* this, void* stream);     // RET 4; EAX = the slot-0 call's EAX (it may leave EAX untouched: see below)
//
//   0x0058F460(this, stream);                           // __thiscall, RET 4; result ignored (EAX is overwritten next)
//   vt  = [this];                                       // `mov eax,[esi]`  -- read after the call
//   svt = [stream];                                     // `mov ebx,[edi]`  -- the stream's vtable is read BEFORE the slot-14 call and used after it (EBX is not re-read)
//   r1  = this.vf14();                                  // `call [eax+0x38]`: slot 0x38/4 = 14 of this's vtable (stored vtable 0x0065DBD0 (FUN_0058d6d0): slot 14 = 0x0065DC08 -> 0x0058D6A0,
//                                                       //   `mov eax,0x00693AC0 ; ret`: no argument, returns the class-name string); EAX at the call = vt (naked preload thunk)
//   return stream->vf0(r1);                             // `push eax ; mov ecx,stream ; call [ebx]`: slot 0 of the stream's vtable (class unknown: any stream), ONE stack argument popped by
//                                                       //   the callee (no `add esp` in the original); EAX at the call = r1 (naked preload thunk); its EAX is the result
//
// Callee-EAX (R1): both virtual calls may return without writing EAX; each goes through a naked thunk that enters it with the original's ECX / EAX.
// Verified in the function lab (tests/lab/FUN_0058d770.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,vt ; call [eax+0x38]    (slot 14, no stack argument, EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_0058d770_Call14(void* /*obj*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        call dword ptr [eax + 0x38]
        ret  8
    }
}
// mov ecx,stream ; mov edx,svt ; mov eax,eaxIn ; push eax ; call [edx]    (slot 0 of the vtable value read earlier, one stack argument, EAX = the previous result)
__declspec(naked) uint32_t __stdcall FUN_0058d770_CallSlot0(void* /*stream*/, uint32_t /*svt*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push eax
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0058d770(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0058F460, self, stream);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t svt = h2::rd<uint32_t>(stream, 0);
    const uint32_t r1 = FUN_0058d770_Call14(self, vt);
    return FUN_0058d770_CallSlot0(stream, svt, r1);
}

} // namespace h2::impl
