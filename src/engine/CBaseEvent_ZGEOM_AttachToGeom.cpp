// CBaseEvent_ZGEOM_AttachToGeom -- 0x004E4C00 -- (rigidbody.cpp) free the block pointed to by this+0x15F, if any, and clear the pointer.
//
//   uint32_t __thiscall CBaseEvent_ZGEOM_AttachToGeom(void* this);    // plain RET, no stack argument (it ends `pop esi ; ret`); EAX = see below
//
//   p = [this+0x15F];
//   if (p != 0) 0x004029D0(p);                         // operator_delete: __cdecl, `push eax ; call ; add esp,4`
//   [this+0x15F] = 0;
//   return (p == 0) ? 0 : <what 0x004029D0 left in EAX>;
//
// EAX AT THE RET: EAX = p (0 when the pointer was null: `mov eax,[esi+0x15f] ; test eax,eax ; jz` and the final `mov [esi+0x15f],0` do not touch EAX), else the result of the delete call.
// Callee-EAX: 0x004029D0 is `mov ecx,[0x6A8C58] ; test ; jz -> jmp CRT free 0x5A0D12 ; else call [allocator->vtable+0xC] ; ret`: it returns whatever the allocator's slot or the CRT free
// leaves in EAX, and neither is guaranteed to write EAX, so the call goes through a naked thunk that enters it with EAX = p (as the original does).
// Verified in the function lab (tests/lab/CBaseEvent_ZGEOM_AttachToGeom.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
uintptr_t __cdecl CBaseEvent_ZGEOM_AttachToGeom_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall CBaseEvent_ZGEOM_AttachToGeom_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call CBaseEvent_ZGEOM_AttachToGeom_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax, p ; push p ; call 0x004029D0 ; add esp, 4   (cdecl)
__declspec(naked) uint32_t __cdecl CBaseEvent_ZGEOM_AttachToGeom_DeleteEax(uint32_t /*p*/) {
    __asm {
        push 0x004029D0
        call CBaseEvent_ZGEOM_AttachToGeom_ResEdx
        mov  eax, dword ptr [esp + 4]
        push eax
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall CBaseEvent_ZGEOM_AttachToGeom(void* self, void* /*edx*/) {
    const uint32_t p = rd<uint32_t>(self, 0x15F);
    uint32_t r = p;                                   // EAX = p (0) when nothing was freed
    if (p != 0u) r = CBaseEvent_ZGEOM_AttachToGeom_DeleteEax(p);
    wr<uint32_t>(self, 0x15F, 0u);
    return r;
}

} // namespace h2::impl
