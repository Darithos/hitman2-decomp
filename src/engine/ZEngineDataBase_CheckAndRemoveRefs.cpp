// ZEngineDataBase::CheckAndRemoveRefs -- 0x0041F280 -- tell g_pSysMem to drop its references, then forward to 0x00404C80 when this->4 is set.
//
//   uint32_t __thiscall ZEngineDataBase_CheckAndRemoveRefs(ZEngineDataBase* this);     // RET, no stack arguments; EAX = see below
//
// r = [0x006A8C58].vf16();                                  // g_pSysMem (global POINTER, used unchecked): `mov eax,[ecx]; call [eax+0x40]`, __thiscall, NO stack arguments (RET 0), result kept
// obj = this->4;
// if (obj == 0) return r;                                   // plain `ret`
// return 0x00404C80(obj);                                   // `jmp 0x00404C80` with ECX = obj: a tail call; 0x00404C80 is a bare `ret` (returns the EAX it is entered with = r)
//
// EAX: on both paths EAX is the result of the virtual call (the tail target is a bare `ret`, which hands back the EAX it was entered with). The class of the g_pSysMem object lives outside
// the exe's vtables (ZSysMem), so the callee may well return without writing EAX: the call goes through a naked thunk that loads ECX = obj, EAX = the vtable pointer (`mov eax,[ecx]`) and
// EDX = the caller's EDX like the original, and the tail call through a thunk that preloads EAX = r. The tail target is CALLED (it does nothing but `ret`); the lab mocks it at the `jmp` site.
// Arity: the call site pushes nothing (the stack holds only the saved ESI), so the slot target is RET 0.
// NOT checked by the lab: EDX at the tail call, the stack depth seen by the target (one extra return address) and the real ZSysMem slot 16 (mocked).
// Global read: 0x006A8C58 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_CheckAndRemoveRefs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; call fn      (__thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall CheckAndRemoveRefs_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 16]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  16
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_CheckAndRemoveRefs(void* self, void* edx) {
    void* const mem = h2::gp(0x006A8C58);
    const uint32_t vt = h2::rd<uint32_t>(mem, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x40);
    const uint32_t r = CheckAndRemoveRefs_Call0(fn, bits(mem), vt, bits(edx));
    const uint32_t obj = h2::rd<uint32_t>(self, 4);
    if (obj == 0) return r;
    return CheckAndRemoveRefs_Call0(h2::resolveCall(0x00404C80), obj, r, bits(edx));
}

} // namespace h2::impl
