// ZSHAPE_GetIndices -- 0x0044F750 -- ask the shape manager for the index array of this shape's data block: manager.vf54([ [this+8] + 0x68 ]).
//
//   uint32_t __thiscall ZSHAPE_GetIndices(void* this);          // plain RET, no stack argument; EAX = the virtual call's result (a pointer to the array in the callers)
//
//   blk = [this+8];  mgr = [ [0x006A8C64] + 0x18A0 ];            // g_pSysInterface (global POINTER, unchecked), then the object at +0x18A0
//   h = [blk + 0x68];  o = [mgr + 0x18];                         // all reads before the call, in this order
//   return o.vf54(h);                                            // call [vtable+0xD8], one stack argument, the callee pops it (the original ends in a plain RET with no `add esp`)
//
// EAX AT THE RET (callee-EAX): the result of the virtual call, receiver = a loaded pointer (any class): the call goes through a naked thunk that loads ECX, EDX (= the vtable) and EAX (= h, the
// value the original has in EAX at the call); the lab mock sometimes returns its entry EAX unchanged. Slot arity (1 stack argument, RET 4) is inferred from the single push and the missing `add esp`.
// Callers (DefineSplines, GetSegment, GetSegmentEndTime, GetEvenLen, GetShapeLen, GetEvenSplinePos, ...): `mov ecx,edi ; call`, the result is dereferenced (`mov eax,[eax]`).
// Sibling: ZSHAPE_GetVertices (0x0044F730, slot 53).
// Verified in the function lab (tests/lab/ZSHAPE_GetIndices.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,h ; mov edx,[ecx] ; push eax ; call [edx+0xD8]
__declspec(naked) uint32_t __stdcall ZSHAPE_GetIndices_CallVf54(void* /*obj*/, uint32_t /*h*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0xD8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSHAPE_GetIndices(void* self, void* /*edx*/) {
    void* const blk = h2::rdp(self, 0x8);
    void* const mgr = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
    const uint32_t h = h2::rd<uint32_t>(blk, 0x68);
    void* const o = h2::rdp(mgr, 0x18);
    return ZSHAPE_GetIndices_CallVf54(o, h);
}

} // namespace h2::impl
