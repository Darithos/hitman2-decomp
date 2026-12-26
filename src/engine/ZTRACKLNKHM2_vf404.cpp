// ZTRACKLNKHM2 vtable slot 404 -- 0x0050BFA0 -- first call: set flag 0x10 in the byte at this+0x7A3 and register a string-id based entry through 0x004FE9F0; then, when the argument byte is 0, call vf375(0).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf404(ZTRACKLNKHM2* this, uint32_t flag);            // RET 4; EAX = see below (callers read it)
//
// al = this->0x7A3;
// if (!(al & 0x10)) {
//     this->0x7A3 = al | 0x10;
//     sys = [0x006A8C64]; eng = sys->0x98; (dead load: [eng+0xAE0] -> a stack slot that is never read); obj = eng->0xAE0;   // the pointer is read twice, only the second read is used
//     r1 = obj.vf0(0x0068734C, 0x0068E1E0);            // vtable +0, 2 stack args (RET 8)
//     r2 = obj.vf0(0x0068734C, 0x0068E1E0);            // the vtable pointer of obj is read again
//     eax = 0x004FE9F0(this /*ECX*/, r2 /*EDX*/, r1, 9, 0, 0, 0, 0x96);     // __fastcall(ecx, edx, 6 stack args): RET 0x18
// }
// al = (uint8_t)flag;  if (al == 0) eax = this.vf375(0);                       // vtable +0x5DC, 1 stack arg (RET 4), the vtable pointer of this is read again
// return eax;                                                                    // `mov al,[esp+0xc]` keeps bits 8..31 of EAX
// EAX: path 1 (flag already set): (entryEax & ~0xFF) | (flag & 0xFF) -> `entryEax`; path 2: (result of 0x004FE9F0 & ~0xFF) | (flag & 0xFF); with flag==0 the result of vf375 instead
// (full EAX as the callee leaves it: preload thunks CallV1/CallV2 load ECX, EAX, EDX like the original; the lab mocks are naked EAX pass-throughs).
// Callee-EAX: 0x004FE9F0 writes EAX before every `ret` (xor ebp,ebp; mov eax,[edi] ... mov eax,ebp / [esi-4] / the result of a function pointer) and does not read the caller's EAX,
// so a plain call returns the right value; ECX/EDX are real arguments (ecx = this, edx = r2), hence the __fastcall cast. The two slot-0 results are the string ids r1, r2.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf404.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (RET 4)
__declspec(naked) uint32_t __stdcall Vf404_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall Vf404_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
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
inline uint32_t Vf404_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf404_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf404(void* self, uint32_t entryEax, uint32_t flag) {
    uint32_t eax = (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0x7A3);                  // mov al,[edi+0x7a3]
    if ((eax & 0x10u) == 0) {
        h2::wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>((eax & 0xFFu) | 0x10u));
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        volatile uint32_t deadSlot = h2::rd<uint32_t>(eng, 0xAE0);                          // mov edx,[ecx+0xae0] -> [esp+0x20] (never read again)
        (void)deadSlot;
        void* const obj = h2::rdp(eng, 0xAE0);                                              // mov esi,[eax+0xae0]
        const uint32_t objBits = Vf404_Bits(obj);
        const uint32_t cA = Vf404_Bits(h2::gaddr(0x0068734C));
        const uint32_t cB = Vf404_Bits(h2::gaddr(0x0068E1E0));
        const uint32_t vt1 = h2::rd<uint32_t>(obj, 0);                                      // mov edx,[esi]
        const uint32_t r1 = Vf404_CallV2(Vf404_Slot(vt1, 0), objBits, Vf404_Bits(eng), vt1, cA, cB);
        const uint32_t vt2 = h2::rd<uint32_t>(obj, 0);                                      // mov eax,[esi]: read again
        const uint32_t r2 = Vf404_CallV2(Vf404_Slot(vt2, 0), objBits, vt2, vt1, cA, cB);
        eax = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(h2::resolveCall(0x004FE9F0))(
            self, r2, r1, 9u, 0u, 0u, 0u, 0x96u);
    }
    eax = (eax & 0xFFFFFF00u) | (flag & 0xFFu);                                             // mov al,[esp+0xc]
    if ((eax & 0xFFu) == 0) {
        const uint32_t vt3 = h2::rd<uint32_t>(self, 0);                                     // mov edx,[edi]
        eax = Vf404_CallV1(Vf404_Slot(vt3, 375), Vf404_Bits(self), eax, vt3, 0u);
    }
    return eax;
}

} // namespace h2::impl
