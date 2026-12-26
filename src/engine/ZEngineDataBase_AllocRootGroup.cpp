// ZEngineDataBase::AllocRootGroup -- 0x0041E320 -- ask the object at g_pSysInterface->0x98->0x4 for the root group (its vf2) and return the field 0x54 of the result.
//
//   uint32_t __thiscall ZEngineDataBase_AllocRootGroup(ZEngineDataBase* this);     // RET, no stack arguments; `this` (ECX) is NOT used; EAX = *(uint32_t*)(r + 0x54), see below
//
// sys = [0x006A8C64];                                         // g_pSysInterface (global POINTER, used unchecked; EAX = sys from here on)
// obj = [[sys + 0x98] + 4];                                   // two unchecked pointer loads
// r   = obj.vf2(0x00684578, 0x00684580, 0, 0);                // `call [edx+8]`, __thiscall, 4 stack arguments (pushed 0,0,0x684580,0x684578), RET 0x10
// return *(uint32_t*)(r + 0x54);                              // mov eax,[eax+0x54]
//
// CALLEE-EAX (this is why the function is a "computed call" one): the receiver `obj` is loaded from memory (any class) and the original's `mov eax,[eax+0x54]` dereferences the EAX the callee
// leaves. A callee that returns without writing EAX hands back the EAX it was entered with, which here is `sys` (the `mov eax,[0x006A8C64]` before the call), so the result is then
// *(sys + 0x54). The call therefore goes through a naked thunk that loads ECX = obj, EDX = its vtable pointer, EAX = sys and pushes the 4 arguments exactly like the original.
// Arity (RET 0x10) is proven by the call site (4 pushes, no `add esp` afterwards); the class of `obj` is not known statically (ZEngineDataBase+4 holds a run-time object).
// NOT checked by the lab: the real class of `obj` and whether its vf2 reads EDX; the two address arguments (.rdata strings) are passed as plain constants.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_AllocRootGroup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a4,a3,a2,a1 ; call fn      (__thiscall virtual method with FOUR stack arguments, RET 0x10; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall AllocRootGroup_VCall4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 32]       // a4
        push dword ptr [esp + 32]       // a3
        push dword ptr [esp + 32]       // a2
        push dword ptr [esp + 32]       // a1   (every push moves the next argument to the same displacement)
        mov  ecx, [esp + 24]            // ecxv
        mov  edx, [esp + 32]            // edxv
        mov  eax, [esp + 28]            // eaxIn
        call dword ptr [esp + 20]       // fn
        ret  32
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_AllocRootGroup(void* /*ecx*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const obj = h2::rdp(engine, 4);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 8);
    const uint32_t r = AllocRootGroup_VCall4(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)), vt,
                                             0x00684578u, 0x00684580u, 0u, 0u);
    return h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x54);
}

} // namespace h2::impl
