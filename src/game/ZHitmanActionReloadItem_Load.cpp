// ZHitmanActionReloadItem_Load -- 0x005254F0 -- load handler of ZHitmanActionReloadItem (vtable slot, data xref 0x00659344): let the base class load its part (0x00485840, the ZActionReloadItem::Load),
// then read the 0x31 bytes at this+0x2C from the stream through the stream's virtual method 6.
//
//   uint32_t __thiscall ZHitmanActionReloadItem_Load(void* this, void* stream);   // RET 4; EAX = the result of the stream's slot-6 call, all of EAX as the callee left it (see below)
//
//   0x00485840(this, stream);                                        // __thiscall (ECX = this), one stack argument (RET 4); its result is dead (EAX is reloaded from [edi])
//   return stream->vf6(this + 0x2C, 0x31);                           // call [vt+0x18]: ECX = stream, pushes 0x31 then the pointer (so the pointer is the FIRST argument), RET 8
//
// Callee-EAX: the virtual call's result is the function's EAX and the callee (the ZSaveGame/ZLoadGame stream classes, or a subclass) may return without writing EAX: the original enters the call with
// EAX = the stream's vtable pointer (`mov eax,[edi]`), so the call goes through a naked preload thunk that loads ECX and EAX like the original. Stream is a loaded object: any class.
// No direct caller (vtable slot only): convention from the asm (`mov edi,[esp+0xc]`, RET 4).
// Verified in the function lab (tests/lab/ZHitmanActionReloadItem_Load.cpp): naked EAX pass-through mock on the stream slot, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,edi ; mov eax,[edi] ; push 0x31 ; push esi ; call [eax+0x18]      (EAX = the vtable pointer at the call; the callee pops its 8 bytes)
__declspec(naked) uint32_t __stdcall ReloadItemLoad_Call18(void* /*stream*/, void* /*ptr*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x31
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x18]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionReloadItem_Load(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00485840, self, stream);
    return ReloadItemLoad_Call18(stream, static_cast<uint8_t*>(self) + 0x2C);
}

} // namespace h2::impl
