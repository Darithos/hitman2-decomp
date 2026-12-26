// ZShotActivate::Load -- 0x004B7B40 -- vtable slot 3 (vtable 0x0064EDD8): clear flag 0x40 in this+8, fetch the input stream with virtual slot 9 and run the initializer 0x004B7930 on it.
//
//   uint32_t __thiscall ZShotActivate_Load(ZShotActivate* this, void* loadGame);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1; the argument is not used
//
//   [this+8] &= ~0x40 ;
//   r  = this->vf9();                // call [vt+0x24], no stack argument (ZShotActivate's slot 9 = 0x00422720 `lea eax,[ecx+0x34] ; ret`), ECX = this; EAX = the vtable pointer at the call
//   r2 = 0x004B7930(this, r);        // thiscall, one stack argument = r (RET 4)
//   return (r2 & 0xFFFFFF00) | 1;    // `mov al,1` after the call: bits 8..31 stay the callee's result
// Callee-EAX: the vtable is read BEFORE the flag store (`mov eax,[esi]` precedes the `and`/store) and a slot target may return without writing EAX (the original then pushes the vtable
// pointer as the argument), so the virtual call goes through a naked thunk that loads EAX like the original; the lab mock sometimes returns its entry EAX. 0x004B7930 (SEH frame, ends
// with `call 0x005AE5C0`, which starts with `mov eax,fs:[0]`) writes EAX inside on every path, so its call is a plain callThis.
// Only a vtable reference (no direct caller). Verified in the function lab (tests/lab/ZShotActivate_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZShotActivate_Load_Vf9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZShotActivate_Load(void* self, void* /*edx*/, void* /*loadGame*/) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = ZShotActivate_Load_Vf9(self);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004B7930, self, r);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
