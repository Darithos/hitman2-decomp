// ZTRACKLNKHM2 vtable slot 405 -- 0x0050C030 -- leave the "linked" state: drop flag 0x10 of the byte at this+0x7A3 (re-registering the string id first), and when the argument byte is 0 look the
// current track object up again, call its vf344(0) / this.vf405(1) when it is still ours, and finish with this.vf375(1).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf405(ZTRACKLNKHM2* this, uint32_t flag);          // RET 4; EAX = see below (callers read it)
//
// eax = entry EAX;
// if (this->0x7A3 & 0x10) {
//     sys = [0x006A8C64] (1st read; g_pSysInterface, global POINTER, used unchecked);  obj = (sys->0x98)->0xAE0;
//     id = obj.vf0(0x0068734C, 0x0068E1E0);          // vtable +0, 2 stack args (RET 8); EAX at the call = sys; EDX = vtable
//     eax = 0x0050A5F0(this /*ECX*/, id /*EDX*/);    // __fastcall-like, no stack args; result left in EAX
//     this->0x7A3 &= 0xEF;
// }
// al = (uint8_t) flag;  eax = (eax & 0xFFFFFF00) | al;     // `mov al,[esp+8]`: only AL is written
// if (al != 0) return eax;
// eng = ([0x006A8C64] /* 2nd read */)->0x98;  q = 0x00422270(eng /*ECX*/);   // returns eng+0x1C4B (used as a pointer); __thiscall, no args
// uint32_t slot = 0;  q.vf34(0x00684EB4, &slot);     // vtable +0x88, 2 stack args; the out slot is the original's argument slot (4 bytes)
// obj = 0x00424330(([0x006A8C64] /* 3rd read */)->0x98, slot);      // eax = obj
// if (obj) {
//     h = 0x00424310(([0x006A8C64] /* 4th read */)->0x98, this);      // eax = h
//     if (obj->0x43C == h) { obj.vf344(0);  eax = this.vf405(1); }      // vtable +0x560 / +0x654 (= this very function); EAX at the vf405 call = the vtable pointer of this
// }
// return this.vf375(1);                                                  // vtable +0x5DC, 1 stack arg; EAX at the call = eax as left above (0 when obj == 0)
//
// EAX AT THE RET: (entryEax / 0x0050A5F0 result with AL replaced by flag) when flag != 0, otherwise the result of vf375, which is 0x00465510 (can return without writing EAX: preloaded
// with the EAX the original has at the call). vf405 (this function) is leaky too and its result flows into that EAX, so both calls go through naked preload thunks (ECX / EAX / EDX like the
// original) and the lab mocks are naked EAX pass-throughs. The slot-0 results (string ids) go to EDX of 0x0050A5F0 (callee 0x00403FE0 of some classes leaks EAX): preload thunk, EAX = sys.
// Callee-EAX: 0x0050A5F0 / 0x00422270 / 0x00424330 / 0x00424310 write the full EAX on all paths.
// Global read: 0x006A8C64 (pointer, read up to four times). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf405.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv, eax = eaxv, edx = edxv, ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall Vf405_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall Vf405_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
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
inline uint32_t Vf405_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf405_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf405(void* self, uint32_t entryEax, uint32_t flag) {
    uint32_t eax = entryEax;
    if ((h2::rd<uint8_t>(self, 0x7A3) & 0x10u) != 0) {
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        void* const obj = h2::rdp(eng, 0xAE0);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);                                 // mov edx,[ecx]
        const uint32_t id = Vf405_CallV2(Vf405_Slot(vt, 0), Vf405_Bits(obj), Vf405_Bits(sys), vt,
                                         Vf405_Bits(h2::gaddr(0x0068734C)), Vf405_Bits(h2::gaddr(0x0068E1E0)));
        eax = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x0050A5F0))(self, id);
        h2::wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x7A3) & 0xEFu));
    }
    const uint8_t al = static_cast<uint8_t>(flag);
    eax = (eax & 0xFFFFFF00u) | al;                                                   // mov al,[esp+8]
    if (al != 0) return eax;
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const q = h2::callThis<void*>(0x00422270, eng1);
    uint32_t slot = 0;                                                                // the original's argument slot, reused as the out parameter
    h2::vcall<uint32_t>(q, 34, h2::gaddr(0x00684EB4), &slot);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng2, slot);
    eax = Vf405_Bits(obj);
    if (obj) {
        void* const eng3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t h = h2::callThis<uint32_t>(0x00424310, eng3, Vf405_Bits(self));
        eax = h;
        if (h2::rd<uint32_t>(obj, 0x43C) == h) {
            h2::vcall<uint32_t>(obj, 344, 0u);
            const uint32_t vtA = h2::rd<uint32_t>(self, 0);                           // mov eax,[esi]
            eax = Vf405_CallV1(Vf405_Slot(vtA, 405), Vf405_Bits(self), vtA, 0u, 1u);
        }
    }
    const uint32_t vtB = h2::rd<uint32_t>(self, 0);                                   // mov edx,[esi]
    return Vf405_CallV1(Vf405_Slot(vtB, 375), Vf405_Bits(self), eax, vtB, 1u);
}

} // namespace h2::impl
