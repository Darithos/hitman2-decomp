// FUN_005ae930 -- 0x005AE930 -- vtable slot 3 (0x0065EFBC) of the class with vtable 0x0065EFB0: release the owned object at +0x1C, then walk the intrusive list at +4 calling vf25 for each node.
//
//   uint32_t __thiscall FUN_005ae930(void* this);                    // plain RET, no stack argument; EAX = see below
//
//   if ((o = [this+0x1C]) != 0) { o->vf0(1); [this+0x1C] = 0; }     // call [vt+0], one stack argument (scalar deleting destructor), EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   for (node = [this+4]; node != 0; ) {                             // next is read BEFORE the call
//       next = [node+4];
//       this->vf25(node);                                            // call [vt+0x64] (0x005ADFA0, RET 4), ECX = this, the vtable is re-read every time; EAX at the call = node
//       node = next;
//   }
//   [this+0x14] = 0 ; [this+4] = 0 ;
//
// EAX AT THE RET (R1, callee-EAX): the function never writes EAX itself; it is the caller's EAX (`entryEax`) when no call is made, else the EAX the LAST virtual call left (a virtual callee
// may return without writing EAX, then it is the EAX the original had at the call). Both virtual calls therefore go through naked thunks that load ECX/EAX/EDX like the original.
// Verified in the function lab (tests/lab/FUN_005ae930.cpp: naked EAX pass-through mocks; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push 1 ; call [eax]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F930_Call0(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
// mov ecx,[esp+4](this) ; mov eax,[esp+8](node) ; mov edx,[ecx] ; push eax ; call [edx+0x64]      (EAX = node, EDX = the vtable at the call)
__declspec(naked) uint32_t __stdcall F930_Call25(void* /*self*/, void* /*node*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x64]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005ae930(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const owned = h2::rdp(self, 0x1C);
    if (owned) {
        eax = F930_Call0(owned);
        h2::wr<uint32_t>(self, 0x1C, 0u);
    }
    void* node = h2::rdp(self, 4);
    while (node) {
        void* const next = h2::rdp(node, 4);
        eax = F930_Call25(self, node);
        node = next;
    }
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    return eax;
}

} // namespace h2::impl
