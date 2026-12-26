// ZTRACKLNKHM2 vtable slot 435 -- 0x0050CD10 -- geometry reference -> object -> its vf130(); -1 for a null reference.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf435(ZTRACKLNKHM2* this, uint32_t ref);              // RET 4; `this` is unused; EAX = 0xFFFFFFFF or the vf130 result
//
// if (!ref) return 0xFFFFFFFF;                          // `or eax,-1`
// obj = 0x00424330([g_pSysInterface]->0x98, ref);       // __thiscall, 1 stack arg; used unchecked
// return obj.vf130();                                   // vtable +0x208, NO stack argument (plain RET 0 on the receivers of this class: the call site pushes nothing)
// Callee-EAX: the virtual call goes through a preload thunk (CallV0) with EAX = obj and EDX = the vtable pointer, as in the original (the 0x00424330 result is still in EAX); the lab mock
// is a naked EAX pass-through. 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`, which writes the full EAX on both paths.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf435.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, no stack argument
__declspec(naked) uint32_t __stdcall Vf435_CallV0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf435(void* /*self*/, void* /*edx*/, uint32_t ref) {
    if (ref == 0) return 0xFFFFFFFFu;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, eng, ref);
    const void* const objp = reinterpret_cast<const void*>(static_cast<uintptr_t>(obj));
    const uint32_t vt = h2::rd<uint32_t>(objp, 0);                                          // mov edx,[eax]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x208);
    return Vf435_CallV0(fn, obj, obj, vt);
}

} // namespace h2::impl
