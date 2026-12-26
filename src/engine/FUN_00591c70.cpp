// FUN_00591c70 -- 0x00591C70 -- (car.cpp) free the block that this+0 points to: `mov eax,[ecx] ; push eax ; call operator_delete ; pop ecx ; ret`.
//
//   uint32_t __thiscall FUN_00591c70(void* this);        // plain RET, no stack argument; EAX = the result of operator_delete (see below)
//
//   p = [this];  return 0x004029D0(p);     // operator_delete: __cdecl, one stack argument (`pop ecx` afterwards), ECX not read
//
// EAX AT THE RET and callee-EAX rule: the result of the last call stays in EAX. 0x004029D0 (`mov ecx,[0x6A8C58] ; test ; jz -> jmp 0x005A0D12 ; mov eax,[ecx] ; push edx ; call [eax+0xC] ; ret`)
// can return without writing EAX (its callees are not shown to write it), and then the original's EAX at the call (= p, the loaded pointer, `mov eax,[ecx]`) comes back. The call goes
// through a naked preload thunk that enters the callee with EAX = p (FUN_00591c70_CallDelete); the lab mock is a naked cdecl pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_00591c70.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov eax,eaxIn ; push arg ; call edx ; add esp,4   -- an original __cdecl callee (one stack argument) entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall FUN_00591c70_CallDelete(uintptr_t /*fn*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00591c70(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0);
    return FUN_00591c70_CallDelete(h2::resolveCall(0x004029D0), p, p);
}

} // namespace h2::impl
