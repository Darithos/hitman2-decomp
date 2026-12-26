// ZTimeUpdateList_Remove -- 0x0041BC00 -- ask the list (vtable slot 1) for the slot that holds an entry and clear it.
//
//   uint32_t __thiscall ZTimeUpdateList_Remove(void* this, uint32_t entry);        // RET 4; EAX = the slot pointer returned by vf1 (0 when not found)
//
//   p = this.vf1(entry);                          // call [vtable+4], one stack argument, ECX = this, the callee pops it (the original has no `add esp`)
//   if (p != 0) [p] = 0;                          // dword store through the returned pointer
//   return p;
//
// EAX AT THE RET (callee-EAX): the result of the virtual call; slot 1 of the receiver's own class (this) may return without writing EAX, and then the original's EAX is the vtable pointer
// (`mov eax,[ecx]` just before the call, and EDX = entry): the call goes through a naked thunk that loads ECX, EAX (= the vtable) and EDX like the original; the lab mock sometimes returns its
// entry EAX unchanged (a non-null "slot pointer" = the vtable address then gets its dword 0 cleared, as in the original).
// Only caller 0x00422B3A (RemoveEventFromUpdateLists): `mov ecx,..; push entry ; call`.
// Verified in the function lab (tests/lab/ZTimeUpdateList_Remove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov edx,entry ; mov eax,[ecx] ; push edx ; call [eax+4]
__declspec(naked) uint32_t __stdcall ZTimeUpdateList_Remove_CallVf1(void* /*obj*/, uint32_t /*entry*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZTimeUpdateList_Remove(void* self, void* /*edx*/, uint32_t entry) {
    const uint32_t p = ZTimeUpdateList_Remove_CallVf1(self, entry);
    if (p != 0u) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, 0u);
    return p;
}

} // namespace h2::impl
