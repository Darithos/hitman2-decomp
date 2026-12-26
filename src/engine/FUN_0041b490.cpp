// FUN_0041b490 -- 0x0041B490 -- vtable slot 31 (0x0063C1D4) of the locked heap-wrapper class (vtable 0x0063C158): walk the list headed at [this+0x18] (link = the node's dword 0)
// and call vtable slot 32 (+0x80, the block verifier 0x0041B430, __thiscall, RET 4) with every node.
//
//   uint32_t __thiscall FUN_0041b490(void* this);                      // plain RET; EAX = see below
//
//   for (node = [this+0x18]; node != 0; node = [node]) this->vf032(node);       // the link is read AFTER the call
//
// EAX: an empty list leaves EAX untouched (the caller's EAX: the second parameter is entryEax, hook stub -> EDX); otherwise EAX is the EAX the LAST slot-32 call left. That callee
// (0x0041B430) returns with `mov al,1` / `mov al,bl`, i.e. a PARTIAL EAX whose bits 8..31 come from whatever it computed before, and when a callee leaves EAX alone it is the
// vtable pointer the original loaded (`mov eax,[edi]` right before `call [eax+0x80]`). So every call goes through a naked thunk that loads ECX, EAX = [this] and the stack argument
// exactly like the original (callee-EAX rule), and the last result is returned unchanged.
// The class of `this` is the locked wrapper (the only vtable that holds this function); its slot 32 is 0x0041B430 (RET 4).
// Verified in the function lab (tests/lab/FUN_0041b490.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax + slot*4]  -- the original's exact register state at a virtual call; returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall FUN_0041b490_VCallEax1(void* /*obj*/, uint32_t /*slot*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx*4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0041b490(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* node = rdp(self, 0x18);
    while (node != nullptr) {
        eax = FUN_0041b490_VCallEax1(self, 32, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        node = rdp(node, 0);
    }
    return eax;
}

} // namespace h2::impl
