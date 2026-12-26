// ZHitmanActionReloadItem_Execute -- 0x00525510 -- Execute of ZHitmanActionReloadItem (vtable slot, data xref 0x00659334): when the dword at this+0x5D is non-zero tail-jump into the base class
// Execute (0x00485A90); otherwise ask the owner (this+0xC) for its weapon/item object (virtual 4), tell that object (virtual 171, 5, 0) and reload it (0x004859B0).
//
//   uint32_t __thiscall ZHitmanActionReloadItem_Execute(void* this);   // plain RET, no stack argument; EAX = (r3 & 0xFFFFFF00) (`xor al,al`), or 0 when the object is null, or the tail callee's EAX
//
//   if (*(uint32_t*)(this + 0x5D) != 0) return 0x00485A90(this);               // `mov ecx,edi ; pop edi ; jmp 0x00485A90`: __thiscall, plain RET (reads/writes EAX only after its own `mov eax,[ecx]`)
//   obj = this[+0xC]->vf4();                                                   // call [vt+0x10], no stack argument (the `push esi` before it is the register save), EAX = the vtable pointer at the call
//   if (obj == 0) return 0;                                                    // EAX = the null result, `xor al,al` keeps 0
//   obj->vf171(5, 0);                                                          // call [vt+0x2AC]: pushes 0 then 5 (so 5 is the FIRST argument), RET 8; the result is dead (0x004859B0 overwrites EAX first)
//   r3 = 0x004859B0(this, obj);                                                // __thiscall (ECX = this), one stack argument (RET 4); its EAX derives only from its own calls (the entry EAX is dead: `mov eax,[ecx]`)
//   return r3 & 0xFFFFFF00;                                                    // `xor al,al`: bits 8..31 are what the callee left
//
// Callee-EAX: slot 4's result reaches EAX only as the null test (a null result is returned as 0); it goes through a naked preload thunk (EAX = the vtable pointer at the call) like the original.
// 0x00485A90 and 0x004859B0 begin with `mov eax,[ecx]` / write EAX before reading it, so they never return the caller's EAX: plain calls. Slot 171's result is dead.
// Verified in the function lab (tests/lab/ZHitmanActionReloadItem_Execute.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[edi+0xC] ; mov eax,[ecx] ; call [eax+0x10]      (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall ReloadExec_Call10(void* /*owner*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x10]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionReloadItem_Execute(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x5D) != 0u) return h2::callThis<uint32_t>(0x00485A90, self);
    void* const owner = h2::rdp(self, 0x0C);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(ReloadExec_Call10(owner)));
    if (obj == nullptr) return 0u;
    h2::vcall<uint32_t>(obj, 171, 5u, 0u);
    const uint32_t r3 = h2::callThis<uint32_t>(0x004859B0, self, obj);
    return r3 & 0xFFFFFF00u;
}

} // namespace h2::impl
