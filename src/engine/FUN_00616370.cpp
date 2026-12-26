// FUN_00616370 -- 0x00616370 (ragdoll2.cpp) -- fill a table of 23 dwords at this+0x183 .. this+0x1DB (unaligned) with the results of
// 23 calls of slot 164 (+0x290) of the object pointed to by this+0x36, one per id (2, 11, 12, 22, 23, 14 .. 21, 3 .. 10, 43, 28).
//
//   uint32_t __thiscall FUN_00616370(void* this);                 // plain RET, no stack args; EAX = the result of the last slot-164 call
//
// The pointer this+0x36 is re-read before every call (the original reloads it after each store). Slot 164 pops 1 dword (one push per call,
// no stack correction afterwards); its receiver class is unknown (a pointer loaded from the object; receiver unknown slot 164).
//
// Callee-EAX rule: every stored value and the returned EAX are a virtual call's result. The original enters the calls alternately with
// EAX = the receiver's vtable pointer (`mov eax,[ecx] ; call [eax+0x290]`, even calls) and EAX = the previous call's result
// (`mov edx,[ecx] ; call [edx+0x290]`, odd calls). Every call therefore goes through the naked preload thunk FUN_00616370_Call164, which
// enters the slot with that EAX, so a slot that returns without writing EAX gives the same value as in the original.
//
// Verified in the function lab (tests/lab/FUN_00616370.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x290]   (slot 164, pops 1 dword)
__declspec(naked) uint32_t __stdcall FUN_00616370_Call164(void* obj, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push edx
        mov  edx, [ecx]
        call dword ptr [edx + 290h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00616370(void* self, void* /*edx*/) {
    static const uint32_t ids[23] = {0x02, 0x0B, 0x0C, 0x16, 0x17, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,
                                     0x15, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x2B, 0x1C};
    uint32_t eax = 0;
    for (int i = 0; i < 23; ++i) {
        void* obj = h2::rdp(self, 0x36);
        // even calls: EAX = the vtable pointer at entry; odd calls: EAX = the previous result
        const uint32_t eaxIn = (i & 1) ? eax : h2::rd<uint32_t>(obj, 0);
        eax = FUN_00616370_Call164(obj, ids[i], eaxIn);
        h2::wr<uint32_t>(self, 0x183 + 4 * i, eax);
    }
    return eax;
}

} // namespace h2::impl
