// ZInputActionGroup_GetActionValue -- 0x0040A900 -- actions.cpp: the largest (signed byte) value that the first action's object reports for every entry of the group's enumerator at this+0x11.
//
//   uint8_t-ish __thiscall ZInputActionGroup_GetActionValue(void* this);   // plain RET, no stack argument; EAX = (last vf20 result & 0xFFFFFF00) | best  (`mov al,bl` writes only AL)
//
//   r   = 0x00409AE0(this);                    // __thiscall, no stack arg, plain RET, writes ALL of EAX on every path (a pointer or 0)
//   obj = [r+0x15];  e = [this+0x11];  best = 0 (signed byte, BL);
//   if (e != 0) {
//       e.vf18(&buf);                                           // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//       r = [this+0x11].vf20(&buf);                             // call [vt+0x50], one stack arg; EAX at the call = the vtable pointer (naked thunk, callee-EAX rule); result = r
//       while (buf[0] != 0 /* dword at the buffer start */) {
//           al = obj.vf31(r) & 0xFF;                            // mov edx,[edi] ; push eax ; mov ecx,edi ; call [edx+0x7C]; only AL is compared
//           if ((int8)al > (int8)best) best = al;               // cmp al,bl ; jle
//           r = [this+0x11].vf20(&buf);
//       }
//   }
//   return (r & 0xFFFFFF00) | best;
//
// The EAX that reaches the final `mov al,bl` is the LAST call result: the vf20 result (which may leave EAX untouched = the vtable pointer, hence the preload thunk and the lab's naked pass-through
// mock) or, when this+0x11 == 0, the result of 0x00409AE0. Slots: the enumerator's (this+0x11) slots 18 / 20 and obj's slot 31, classes not known (slot = offset/4), mock arity from the pushes.
// Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// Verified in the function lab (tests/lab/ZInputActionGroup_GetActionValue.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push buf ; call [eax+0x50]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall A900_Call20(void* /*obj*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZInputActionGroup_GetActionValue(void* self, void* /*edx*/) {
    uint8_t buf[0xC];
    uint32_t r = h2::callThis<uint32_t>(0x00409AE0, self);
    void* const e0 = h2::rdp(self, 0x11);
    void* const obj = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x15);
    int8_t best = 0;
    if (e0 != nullptr) {
        h2::vcall<uint32_t>(e0, 18, static_cast<void*>(buf));
        r = A900_Call20(h2::rdp(self, 0x11), buf);
        while (h2::rd<uint32_t>(buf, 0) != 0u) {
            const int8_t al = static_cast<int8_t>(h2::vcall<uint32_t>(obj, 31, r) & 0xFFu);
            if (al > best) best = al;
            r = A900_Call20(h2::rdp(self, 0x11), buf);
        }
    }
    return (r & 0xFFFFFF00u) | static_cast<uint8_t>(best);
}

} // namespace h2::impl
