// FUN_005fb6b0 -- 0x005FB6B0 -- (eventcontroller.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x005EFA6A of the verified thunk FUN_005efa60) walk the
// container [this+8] with a 12-byte iterator in the frame and, at the first element whose [+4] equals the argument, call the container's slot 17 on the iterator (a remove / erase).
//
//   uint32_t __thiscall FUN_005fb6b0(void* this, uint32_t key);     // RET 4
//
//   if (!c = [this+8]) return;                         // EAX untouched: the CALLER's EAX
//   char it[12];                                       // the original's `sub esp,0xC` frame (R2)
//   c->vf18(&it);                                      // +0x48: first / begin (one argument, RET 4)
//   e = [this+8]->vf21(&it);                           // +0x54: next element (one argument, RET 4); 0 = end
//   while (e) {
//       if (e[4] == key) return [this+8]->vf17(&it);   // +0x44 (one argument, RET 4): EAX = its result
//       e = [this+8]->vf21(&it);
//   }
//   return 0;                                          // EAX = the 0 the last vf21 returned
//
// [this+8] is re-read before every call (the original reloads it), e[4] is compared before the reload (original order). EAX: the null path never writes EAX, so the second parameter
// is `entryEax` (the hook stub copies the caller's EAX into EDX). Callee-EAX rule: vf17's result is the function's EAX and vf21's result decides the loop: every virtual call goes through
// the naked thunk FUN_005fb6b0_VC that enters the slot with ECX = the container and EAX = its vtable pointer (`mov eax,[ecx] ; ... ; call [eax+off]`, exactly the original's EAX at each
// call site), so a slot that returns without writing EAX gives what the original would.
// Receiver: [this+8] (class unknown: `receiver unknown slot 17/18/21`); each slot pops ONE argument, from the original's frame: the iterator is addressed as `lea edx,[esp+8]` at the
// same depth before and after each call, and the epilogue `pop edi ; pop esi ; add esp,0xC ; ret 4` after the vf21 / vf17 calls only balances when each popped its one push.
// Padding: `lea ecx,[ecx]` at 0x005FB6DD (3 bytes, executed once on the loop entry) is not reproduced: pad 005FB6DD(3 bytes, skipped).
// Verified in the function lab (tests/lab/FUN_005fb6b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// __stdcall(obj, off, arg): mov ecx,obj ; mov eax,[ecx] ; mov edx,arg ; push edx ; call [eax+off]  (at the call EAX = the vtable pointer and EDX = the iterator address, both as
// in the original; the slot pops its one argument)
__declspec(naked) uint32_t __stdcall FUN_005fb6b0_VC(void* /*obj*/, uint32_t /*off*/, void* /*arg*/) {
    __asm {
        push ebx
        mov  ecx, dword ptr [esp + 8]
        mov  ebx, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 16]
        mov  eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + ebx]
        pop  ebx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005fb6b0(void* self, uint32_t entryEax, uint32_t key) {
    if (h2::rdp(self, 8) == nullptr) return entryEax;
    uint8_t it[12];
    FUN_005fb6b0_VC(h2::rdp(self, 8), 0x48, it);
    uint32_t e = FUN_005fb6b0_VC(h2::rdp(self, 8), 0x54, it);
    while (e != 0u) {
        const bool hit = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 4) == key;
        void* const c = h2::rdp(self, 8);
        if (hit) return FUN_005fb6b0_VC(c, 0x44, it);
        e = FUN_005fb6b0_VC(c, 0x54, it);
    }
    return e;
}

} // namespace h2::impl
