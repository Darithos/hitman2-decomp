// ZScrollArea::vf205 -- 0x004C1BB0 -- when the byte at +0xBC is set: this.vf33(&L[3], &L[0]), L[1] += this[0xB8], this[0xA8].vf32(&L[3], &L[0]); then (flag byte set, +0xA4 object present, and
// this.vf217() > __ftol(this[0xB4])) call vf211 of the +0xA4 object with this[0xB8] / (float)(this.vf217() - __ftol(this[0xB4])).
//
//   uint32_t __thiscall ZScrollArea_vf205(ZScrollArea* this, uint32_t flag);          // RET 4; the second parameter is named entryEax: see below. Only the low byte of `flag` is tested.
//
//   if ((byte)this[0xBC] == 0) return;                                            // EAX = (caller's EAX & 0xFFFFFF00)   (`mov al,[esi+0xbc]` writes AL only; AL = 0 here)
//   float L[12] (the original's 0x30-byte frame area; only L[0..5] are used)
//   this.vf33(&L[3], &L[0]);                                                      // slot 0x84/4 = 33, result ignored
//   L[1] = (float)(L[1] + this[0xB8]);                                            // FLD / FADD m32 / FSTP m32
//   r32 = this[0xA8].vf32(&L[3], &L[0]);                                          // slot 0x80/4 = 32 of the object at +0xA8 (NOT null-checked), called with EAX = that object's vtable pointer
//   if ((byte)flag == 0) return;                                                  // EAX = (r32 & 0xFFFFFF00): `mov al,[esp+0x3c]` replaces AL only
//   if (this[0xA4] == 0) return 0;                                                // EAX = 0 (`mov eax,[esi+0xa4] ; test eax,eax ; jz`)
//   e1 = __ftol(this[0xB4]);   r217 = this.vf217() [EAX = vtable at the call]
//   if (r217 <= e1 (signed)) return r217;                                         // EAX = the vf217 result
//   e2 = __ftol(this[0xB4]);   vt = this[0xA4]->vtable;   r217b = this.vf217() [EAX = e2 at the call];   diff = r217b - e2;
//   a = (float)(this[0xB8] / (double)(int)diff)                                   // FILD dword ; FDIVR m32 ; FSTP m32 (x87, live precision)
//   return vt[0x34C/4 = 211](this[0xA4] (re-read), a)                              // called with ECX = the re-read +0xA4 object, EAX = diff; EAX = its result
// The original keeps `diff` in its own argument slot and passes the float in an extra pushed slot; both are plain locals here.
//
// EAX AT THE RET (entryEax / callee-EAX rule). Five paths write only part of EAX or return a callee's result:
//  * `return entryEax & 0xFFFFFF00`  (flag byte 0): that is the caller's EAX: this function takes it as `entryEax` (the hook stub copies the caller's EAX into EDX).
//  * after the vf32 call: (r32 & 0xFFFFFF00). The callee is called through a thunk with EAX = the object's vtable pointer (the original's `mov eax,[ecx]`), because a real callee may return without
//    writing EAX (the receiver is a pointer loaded from the object: any class).
//  * vf217 (ZScrollArea_vf217 = 0x004C1920; ends in `jmp __ftol` so it writes all of EAX) and the vf211 call on the loaded object (+0xA4, normally a ZScrollbar: its vf211 returns the result of its own
//    vf205) go through thunks that load EAX exactly like the original (vtable pointer / e2 / diff).
// `__ftol` (0x005A145C) takes its value in ST0 and writes EAX = low dword of the truncated integer: called via a helper that does the FLD first. The whole function is x87-sequence-exact (the three
// arithmetic sequences are naked helpers).  Verified in the function lab (tests/lab/ZScrollArea_vf205.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [obj] ; call [eax + slot*4]    (no stack arguments; EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf205_VCallVt0(void* obj, uint32_t slot) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + edx * 4]
        ret  8
    }
}
// same, two stack arguments (a1 = first C argument, pushed last)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf205_VCallVt2(void* obj, uint32_t slot, const void* a1, const void* a2) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + edx * 4]
        ret  16
    }
}
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; call [edx + slot*4]    (no stack arguments; EAX preloaded with eaxIn)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf205_VCallEax0(void* obj, uint32_t slot, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        mov  edx, [eax + edx * 4]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call edx    (an original __thiscall method with ONE stack argument)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf205_CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// fld dword [p] ; call fn (0x005A145C = __ftol: value in ST0, result in EAX)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf205_Ftol(uintptr_t fn, const void* p) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 4]
        fld  dword ptr [ecx]
        call edx
        ret  8
    }
}
// L[1] = (float)(L[1] + this[0xB8])   (fld m32 ; fadd m32 ; fstp m32)
__declspec(naked) void __stdcall ZScrollArea_vf205_AddY(const void* self, void* L) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        fld  dword ptr [ecx + 4]
        fadd dword ptr [edx + 0xB8]
        fstp dword ptr [ecx + 4]
        ret  8
    }
}
// *out = (float)(this[0xB8] / (double)(int)diff)   (fild m32 ; fdivr m32 ; fstp m32)
__declspec(naked) void __stdcall ZScrollArea_vf205_Div(const void* self, int32_t diff, uint32_t* out) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 12]
        fild dword ptr [esp + 8]
        fdivr dword ptr [ecx + 0xB8]
        fstp dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf205(void* self, uint32_t entryEax, uint32_t flag) {
    if (rd<uint8_t>(self, 0xBC) == 0) return entryEax & 0xFFFFFF00u;
    uint32_t L[12];                                                            // the original reserves 0x30 bytes here (R2: callees may write the whole region)
    h2::vcall<uint32_t>(self, 33, static_cast<const void*>(&L[3]), static_cast<const void*>(&L[0]));
    ZScrollArea_vf205_AddY(self, L);
    void* const obj = rdp(self, 0xA8);
    const uint32_t r32 = ZScrollArea_vf205_VCallVt2(obj, 32, &L[3], &L[0]);
    if ((flag & 0xFFu) == 0) return r32 & 0xFFFFFF00u;
    if (rd<uint32_t>(self, 0xA4) == 0) return 0u;
    const uint32_t e1 = ZScrollArea_vf205_Ftol(h2::resolveCall(0x005A145C), static_cast<const uint8_t*>(self) + 0xB4);
    const uint32_t r217 = ZScrollArea_vf205_VCallVt0(self, 217);
    if (static_cast<int32_t>(r217) <= static_cast<int32_t>(e1)) return r217;
    const uint32_t e2 = ZScrollArea_vf205_Ftol(h2::resolveCall(0x005A145C), static_cast<const uint8_t*>(self) + 0xB4);
    const uint32_t vt = rd<uint32_t>(rdp(self, 0xA4), 0);                      // `mov ebx,[ecx]` of the +0xA4 object, taken BEFORE the vf217 call
    const uint32_t r217b = ZScrollArea_vf205_VCallEax0(self, 217, e2);
    const uint32_t diff = r217b - e2;
    uint32_t argBits;
    ZScrollArea_vf205_Div(self, static_cast<int32_t>(diff), &argBits);
    void* const child = rdp(self, 0xA4);                                       // re-read after the call
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 211u * 4u);
    return ZScrollArea_vf205_CallEax1(fn, child, diff, argBits);
}

} // namespace h2::impl
