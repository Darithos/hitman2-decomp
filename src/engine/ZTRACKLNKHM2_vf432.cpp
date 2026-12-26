// ZTRACKLNKHM2 vtable slot 432 -- 0x0050CB20 -- geometry reference -> object; when it answers a class query (vf115) call its vf131(b, c).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf432(ZTRACKLNKHM2* this, uint32_t ref, uint32_t b, uint32_t c);   // RET 12; `this` is unused; EAX see below
//
// if (!ref) return 0;                                  // EAX = ref = 0
// obj = 0x00424330([g_pSysInterface]->0x98, ref);      // __thiscall, 1 stack arg; used unchecked
// e = obj.vf115(0x200420);                              // vtable +0x1CC, 1 stack arg; only AL is tested
// if (!(e & 0xFF)) return e;                            // nothing touches EAX after the test: the FULL vf115 result is returned
// return obj.vf131(b, c);                               // vtable +0x20C, 2 stack args (RET 8); EAX = the callee's result; EDX = b at the call
// Callee-EAX: preload thunks (CallV1/CallV2): slot 115 with EAX = obj (the 0x00424330 result is still in EAX), EDX = the vtable pointer; slot 131 with EAX = the vtable pointer, EDX = b; the lab
// mocks are naked EAX pass-throughs. 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`, which writes the full EAX on both paths (kept in ESI, not returned).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf432.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf432_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// two stack arguments (RET 8): C++ order a, b = top of stack first
__declspec(naked) uint32_t __stdcall Vf432_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
inline uint32_t Vf432_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf432(void* /*self*/, void* /*edx*/, uint32_t ref, uint32_t b, uint32_t c) {
    if (ref == 0) return 0u;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, eng, ref);
    const uint32_t vt1 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);          // mov edx,[esi]
    const uint32_t e = Vf432_CallV1(Vf432_Slot(vt1, 115), obj, obj, vt1, 0x00200420u);
    if ((e & 0xFFu) == 0) return e;
    const uint32_t vt2 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);         // mov eax,[esi]: read again
    return Vf432_CallV2(Vf432_Slot(vt2, 131), obj, vt2, b, b, c);
}

} // namespace h2::impl
