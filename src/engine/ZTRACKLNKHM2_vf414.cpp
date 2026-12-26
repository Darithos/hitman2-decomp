// ZTRACKLNKHM2 vtable slot 414 -- 0x0050B140 -- once (flag 0x04 set, flag 0x08 clear in the byte at this+0x7A3) register a string-id based entry through 0x004FE9F0 and set flag 0x08.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf414(ZTRACKLNKHM2* this);            // RET; EAX = see below (callers read it)
//
// al = this->0x7A3;
// if (!(al & 4) || (al & 8)) return;                                     // EAX = (caller EAX & 0xFFFFFF00) | al   (only AL was written)
// eng = ([0x006A8C64])->0x98;                                            // g_pSysInterface (global POINTER, used unchecked): 1st read
// r = 0x00424330(eng /*ECX*/, this->0x746);                              // __thiscall, 1 stack arg; the result is only tested
// if (r != 0) {
//     eng = ([0x006A8C64])->0x98;                                        // 2nd read of the global
//     (dead load: [eng+0xAE0] -> a stack slot never read);  obj = eng->0xAE0;                           // the pointer is read twice, only the second read is used
//     r5 = 0x00424310(eng /*ECX*/, this);                                // __thiscall, 1 stack arg
//     w  = (uint16_t) this->0x732;                                       // xor eax,eax ; mov ax,[edi+0x732]
//     r1 = obj.vf0(0x0068734C, 0x0068E104);                              // vtable +0 of obj, 2 stack args (RET 8); EAX at the call = w
//     r2 = obj.vf0(0x0068734C, 0x0068E104);                              // the vtable pointer of obj is READ AGAIN; EAX at the call = that vtable pointer
//     0x004FE9F0(this /*ECX*/, r2 /*EDX*/, r1, 4, w, r5, 0x28, 0xC8);   // __fastcall-like (ecx, edx, 6 stack args, RET 0x18)
// }                                                                      // (r == 0 skips straight to the next line)
// this->0x7A3 |= 8;                                                      // read-modify-write of the byte
// return EAX;                                                            // r == 0: 0 ; otherwise the result of 0x004FE9F0
//
// EAX AT THE RET: (entryEax & ~0xFF) | al on the two early exits; 0 when 0x00424330 returns 0; else the result of 0x004FE9F0. Callee-EAX: 0x00424330 and 0x004FE9F0 write the full EAX on every
// path (tools/audit_callee_eax.py); the slot-0 callee (string-id lookup) is an object of any class and 0x00403FE0 can return without writing EAX, so both calls go through the naked preload
// thunks that load ECX / EAX / EDX like the original (same pair as src/engine/ZTRACKLNKHM2_vf404.cpp); the lab mocks are naked EAX pass-throughs.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf414.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// two stack arguments (RET 8): C++ order a, b = top of stack first; ecx = ecxv, eax = eaxv, edx = edxv at the call
__declspec(naked) uint32_t __stdcall Vf414_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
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
inline uint32_t Vf414_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf414_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf414(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 0x7A3);
    const uint32_t eaxAl = (entryEax & 0xFFFFFF00u) | al;                      // mov al,[edi+0x7a3]
    if ((al & 4u) == 0) return eaxAl;
    if ((al & 8u) != 0) return eaxAl;
    uint32_t eax;
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng1, h2::rd<uint32_t>(self, 0x746));
    if (r == 0) {
        eax = 0u;
    } else {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        volatile uint32_t deadSlot = h2::rd<uint32_t>(eng, 0xAE0);              // mov ecx,[edx+0xae0] -> [esp+0x10] (never read again)
        (void)deadSlot;
        void* const obj = h2::rdp(eng, 0xAE0);                                  // mov esi,[edx+0xae0]
        const uint32_t r5 = h2::callThis<uint32_t>(0x00424310, eng, Vf414_Bits(self));
        const uint32_t objBits = Vf414_Bits(obj);
        const uint32_t cA = Vf414_Bits(h2::gaddr(0x0068734C));
        const uint32_t cB = Vf414_Bits(h2::gaddr(0x0068E104));
        const uint32_t vt1 = h2::rd<uint32_t>(obj, 0);                          // mov edx,[esi]
        const uint32_t w = h2::rd<uint16_t>(self, 0x732);                       // xor eax,eax ; mov ax,[edi+0x732]
        const uint32_t r1 = Vf414_CallV2(Vf414_Slot(vt1, 0), objBits, w, vt1, cA, cB);
        const uint32_t vt2 = h2::rd<uint32_t>(obj, 0);                          // mov eax,[esi]: read again
        const uint32_t r2 = Vf414_CallV2(Vf414_Slot(vt2, 0), objBits, vt2, vt1, cA, cB);
        eax = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(h2::resolveCall(0x004FE9F0))(
            self, r2, r1, 4u, w, r5, 0x28u, 0xC8u);
    }
    h2::wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x7A3) | 8u));
    return eax;
}

} // namespace h2::impl
