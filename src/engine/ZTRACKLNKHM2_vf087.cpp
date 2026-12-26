// ZTRACKLNKHM2 vtable slot 87 -- 0x0050A3D0 -- message handler: dispatch on the (word) message id against the ten ids the constructor registered at this+0x732..0x744 (and +0xF7), then pass
// the message on to the base handler.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf087(ZTRACKLNKHM2* this, uint32_t msg, uint32_t arg2);        // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
// id = (uint16) msg;   all comparisons read the word from memory at the moment of the compare (they follow calls that may change this):
// if (id == w[this+0x736]) {
//     e = 0x00424330(g_pSysInterface->0x98, [this+0x74A]);                        // __thiscall, 1 arg
//     if (e != 0) {
//         this->vf173(e);                                                         // slot 173 (0x2B4)
//         r = (g_pSysInterface->0x98->0xAE0)->vf0(0x0068734C, 0x0068E104);        // slot 0, thiscall, 2 args (RET 8); EAX at the call = g_pSysInterface (a callee that leaves EAX untouched is
//                                                                                 // slot 0 of an unknown class: one of its 22 targets (0x00403FE0) IS leaky), so the call is made with EAX preloaded
//         0x0050A5F0(ECX = this, EDX = r);                                        // register-argument callee (__fastcall(ecx, edx), RET 0)
//         t = this->vf58(0x0068A3F0);                                             // slot 58 (0xE8), result kept in EDI
//         if (t != 0) {
//             g = 0x00424330(g_pSysInterface->0x98, dword [t+0x76]);              // unaligned dword
//             s = [g+4];  if (s == 0) s = 0x00684A94;
//             if (cdecl 0x00619070(s, 0x0068E0F4) == 0) t->vf34();                // slot 34 (0x88), NO stack argument (RET 0 callee), result ignored
//         }
//         byte [this+0x7A3] &= 0xFB;
//     }
//     p = [g_pSysInterface + 0x189C];                                             // re-read
//     if (p != 0) [this+0x128] = p->vf23(0x0068E0E8);                             // slot 23 (0x5C), 1 arg; the result (full EAX) is stored
// }
// if (id == w[this+0x742]) { if (arg2 != 0) this->vf173(arg2);  return 0; }
// if (id == w[this+0x73E]) { this->vf406(arg2);  return 0; }                      // 0x658
// if (id == w[this+0x740]) { this->vf407();      return 0; }                      // 0x65C
// if (id == w[this+0x734]) { this->vf417();      return 0; }                      // 0x684
// if (id == w[this+0x73A]) { this->vf398(arg2);  return 0; }                      // 0x638
// if (id == w[this+0x738]) { this->vf397(arg2);  return 0; }                      // 0x634
// if (id == w[this+0x744]) { 0x0050B930(this, arg2);  return 0; }                 // __thiscall, RET 4
// edi = arg2;
// if (id == w[this+0xF7] && [this+0x7A9] != 0) {                                  // unaligned word compare
//     slot = arg2;  edi->vf34(0x0068781C, &slot);                                 // slot 34, 2 args: writes the 32-bit out value THROUGH A POINTER TO THE ARGUMENT SLOT of the original
//     if ([[this+0x7A9]+0x48] == slot) [this+0x7A9] = 0;                          // the compare re-reads the (possibly modified) slot
// }
// 0x00464A10(this, msg /*the FULL 32-bit first argument*/, edi /*arg2 as it was before the out-param*/);   // __thiscall, RET 8
// return 0;
//
// EAX AT THE RET: always 0 (xor eax,eax before every ret): a full write, no callee EAX is returned. Callee-EAX audit for the values that ARE used: slot 0 (leaky targets exist, EAX = g_pSysInterface at the call:
// preload thunk), slot 58 of ZTRACKLNKHM2 (0x0043DB70: writes all of EAX), slot 23 (2 targets, none leaky), 0x00424330 / 0x0050A5F0 / 0x0050B930 / 0x00464A10 / 0x00619070 (all write EAX; results tested
// or ignored). slot 417 (0x00404C80) is leaky but its result is ignored.
// The out-parameter of the last slot-34 call is a pointer to the message's argument slot in the original (a stack slot); here a local copy initialised with arg2: nothing else reads the original
// slot after the call (RET 8 pops it) -- but a callee that writes MORE than one dword through that pointer would corrupt the caller's frame in the original and our local in ours (unchecked).
// Unchecked by the lab: the real callees (all mocked), what the slot-34 callee really writes, and the slot-34 call without stack argument (assumed RET 0 as the call site pushes nothing).
// Globals: g_pSysInterface (0x006A8C64) read 4x (->0x98 each time) + ->0x189C.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t K(uintptr_t a) { return A(h2::gaddr(a)); }                 // the address of a string constant in .data
// obj->vf0(a1, a2): `mov edx,[ecx] ; push a2 ; push a1 ; call [edx]` with EAX = eaxIn (g_pSysInterface) at the call
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf087_CallSlot0Eax(void* obj, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t gps() { return A(h2::gp(0x006A8C64)); }
inline uint16_t w(void* self, uint32_t off) { return h2::rd<uint16_t>(self, off); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf087(void* self, void* /*edx*/, uint32_t msg, uint32_t arg2) {
    const uint16_t id = static_cast<uint16_t>(msg);
    if (id == w(self, 0x736)) {
        const uint32_t id74a = rd<uint32_t>(self, 0x74A);
        const uint32_t e = h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), id74a);
        if (e != 0u) {
            h2::vcall<uint32_t>(self, 173, e);
            const uint32_t sys = gps();
            void* const o = rdp(rdp(PW(sys), 0x98), 0xAE0);
            const uint32_t r0 = ZTRACKLNKHM2_vf087_CallSlot0Eax(o, sys, K(0x0068734C), K(0x0068E104));
            reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x0050A5F0))(self, r0);
            void* const t = PW(h2::vcall<uint32_t>(self, 58, K(0x0068A3F0)));
            if (t != nullptr) {
                const uint32_t q = rd<uint32_t>(t, 0x76);
                const uint32_t g = h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), q);
                uint32_t s = rd<uint32_t>(PW(g), 0x4);
                if (s == 0u) s = K(0x00684A94);
                if (h2::callCdecl<uint32_t>(0x00619070, s, K(0x0068E0F4)) == 0u) h2::vcall<uint32_t>(t, 34);
            }
            wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(rd<uint8_t>(self, 0x7A3) & 0xFBu));
        }
        void* const p = rdp(h2::gp(0x006A8C64), 0x189C);
        if (p != nullptr) wr<uint32_t>(self, 0x128, h2::vcall<uint32_t>(p, 23, K(0x0068E0E8)));
    }
    if (id == w(self, 0x742)) {
        if (arg2 != 0u) h2::vcall<uint32_t>(self, 173, arg2);
        return 0u;
    }
    if (id == w(self, 0x73E)) { h2::vcall<uint32_t>(self, 406, arg2); return 0u; }
    if (id == w(self, 0x740)) { h2::vcall<uint32_t>(self, 407); return 0u; }
    if (id == w(self, 0x734)) { h2::vcall<uint32_t>(self, 417); return 0u; }
    if (id == w(self, 0x73A)) { h2::vcall<uint32_t>(self, 398, arg2); return 0u; }
    if (id == w(self, 0x738)) { h2::vcall<uint32_t>(self, 397, arg2); return 0u; }
    if (id == w(self, 0x744)) { h2::callThis<uint32_t>(0x0050B930, self, arg2); return 0u; }
    const uint32_t edi = arg2;
    if (id == w(self, 0xF7) && rd<uint32_t>(self, 0x7A9) != 0u) {
        uint32_t slot = arg2;                                      // the original passes a pointer to its own argument slot
        h2::vcall<uint32_t>(PW(edi), 34, K(0x0068781C), &slot);
        if (rd<uint32_t>(rdp(self, 0x7A9), 0x48) == slot) wr<uint32_t>(self, 0x7A9, 0u);
    }
    h2::callThis<uint32_t>(0x00464A10, self, msg, edi);
    return 0u;
}

} // namespace h2::impl
