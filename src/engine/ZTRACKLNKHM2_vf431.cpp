// ZTRACKLNKHM2 vtable slot 431 -- 0x0050CAC0 -- two geometry references -> two objects; when the first one answers a class query (vf115) call its vf130 with the second.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf431(ZTRACKLNKHM2* this, uint32_t refA, uint32_t refB);   // RET 8; `this` is unused; EAX see below
//
// if (!refA) return 0;
// A = 0x00424330([g_pSysInterface]->0x98, refA);      // __thiscall, 1 stack arg; the global is read again for the second call
// B = 0x00424330([g_pSysInterface]->0x98, refB);      // B may be 0 (only passed on); A is used unchecked (null would crash)
// e = A.vf115(0x200420);                               // vtable +0x1CC, 1 stack arg; only AL is tested
// if (!(e & 0xFF)) return e & 0xFFFFFF00;              // `xor al,al`: the upper 24 bits of the vf115 result survive
// return A.vf130(B);                                   // vtable +0x208, 1 stack arg (RET 4); EAX = the callee's result
// Callee-EAX: both virtual calls use preload thunks (CallV1) loading ECX, EAX, EDX like the original: slot 115 with EAX = the vtable pointer just read from A, slot 130 with EAX = the slot-115
// result (it is still in EAX at the call); the lab mocks are naked EAX pass-throughs. 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`, which writes the full EAX on both paths (not returned here).
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf431.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf431_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]       // a  (each push moves ESP by 4: the other arguments are read 4 higher afterwards)
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t Vf431_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf431_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf431(void* /*self*/, void* /*edx*/, uint32_t refA, uint32_t refB) {
    if (refA == 0) return 0u;
    void* const engA = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const objA = h2::callThis<void*>(0x00424330, engA, refA);
    void* const engB = h2::rdp(h2::gp(0x006A8C64), 0x98);                                  // the global is read again
    const uint32_t objB = h2::callThis<uint32_t>(0x00424330, engB, refB);
    const uint32_t a = Vf431_Bits(objA);
    const uint32_t vt1 = h2::rd<uint32_t>(objA, 0);                                         // mov eax,[esi]
    const uint32_t e = Vf431_CallV1(Vf431_Slot(vt1, 115), a, vt1, Vf431_Bits(engB), 0x00200420u);
    if ((e & 0xFFu) == 0) return e & 0xFFFFFF00u;
    const uint32_t vt2 = h2::rd<uint32_t>(objA, 0);                                         // mov edx,[esi]: read again
    return Vf431_CallV1(Vf431_Slot(vt2, 130), a, e, vt2, objB);
}

} // namespace h2::impl
