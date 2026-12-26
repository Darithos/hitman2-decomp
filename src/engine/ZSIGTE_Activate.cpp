// ZSIGTE_Activate -- 0x004A2770 -- store the active flag at +0x74 and, when the group object at +0x78 exists, tell it: vf48(flag == 0), then vf12 (MakeActive) or vf11 (MakeInactive).
//
//   uint32_t __thiscall ZSIGTE_Activate(void* this, uint32_t flag);   // RET 4; EAX = the caller's EAX (no group), else the result of the last virtual call (see below)
//
//   obj = dword[this+0x78];  dword[this+0x74] = flag;
//   if (obj == 0) return entryEax;                                   // `jz` before any write to EAX: EAX is the CALLER's EAX unchanged -> second parameter `entryEax`
//   r48 = obj->vf48((flag == 0) ? 1 : 0);                            // `mov eax,[ecx] ; test edi,edi ; setz dl ; push edx ; call [eax+0xC0]` (one stack argument, RET 4)
//   obj = dword[this+0x78];                                          // RE-READ after the call (`mov ecx,[esi+0x78]`)
//   if (flag != 0) return obj->vf12();                               // `mov eax,[ecx] ; call [eax+0x30]`: MakeActive,   no stack argument
//   return obj->vf11();                                              // `mov edx,[ecx] ; call [edx+0x2C]`: MakeInactive, no stack argument (EAX still holds r48 at the call)
//
// Callee-EAX: the receiver is a loaded pointer (any class), the slot targets (0x0043D200 -> 0x005BC210, 0x0043B960 -> 0x005BB310, 0x0043B950 -> 0x005BB160 for the ZGEOM family) were
// read but a subclass may override them, so all three calls go through naked preload thunks that enter the callee with the original's EAX: the vtable pointer for vf48 and vf12 (`mov
// eax,[ecx]`), the vf48 result for vf11 (the original loads the vtable into EDX there). The last call's result is returned in full.
// EDX: `setz dl` writes only DL, so the pushed vf48 argument carries the caller's EDX bits 8..31; the hook stub puts the entry EAX into EDX for `entryEax` functions, so they cannot be
// reproduced here: the argument is the zero-extended bool. The only caller (0x004A2D5F, ZSIGTE::Command) has EDX = 0 or 1 at the call (`xor edx,edx ; setz dl ; push edx`), where it is exact,
// and the vf48 targets read the argument as a byte (0x005BC210: `mov al,[esp+4]`).
// Convention: no data xref, one direct caller; asm-derived (`mov esi,ecx`, `mov edi,[esp+0xc]` after two pushes = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZSIGTE_Activate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;
using h2::wr;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0xC0]
__declspec(naked) uint32_t __stdcall SA_CallVf48(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC0]
        ret  8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x30]
__declspec(naked) uint32_t __stdcall SA_CallVf12(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x30]
        ret  4
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x2C]
__declspec(naked) uint32_t __stdcall SA_CallVf11(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x2C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSIGTE_Activate(void* self, uint32_t entryEax, uint32_t flag) {
    void* const obj = rdp(self, 0x78);
    wr<uint32_t>(self, 0x74, flag);
    if (obj == nullptr) return entryEax;
    const uint32_t r48 = SA_CallVf48(obj, flag == 0u ? 1u : 0u);
    void* const obj2 = rdp(self, 0x78);
    if (flag != 0u) return SA_CallVf12(obj2);
    return SA_CallVf11(obj2, r48);
}

} // namespace h2::impl
