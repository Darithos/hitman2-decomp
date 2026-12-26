// ZTRACKLNKHM2 vtable slot 407 -- 0x0050C1E0 -- reset the track state: clear four entries of the sub-object at this+0x6C, clear this->0x76A / 0x762, re-register the string id through 0x0050A5F0 and finish with vf404(1).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf407(ZTRACKLNKHM2* this);          // RET (no stack args); EAX = the result of vf404
//
// for (k in 0xA, 0xB, 0xE, 0xF) 0x00613960(this->0x6C /*ECX, read each time*/, k);      // __thiscall, 1 stack arg (RET 4), result unused
// vt = this->vtable;  this->0x76A = 0;  this.vt[203](1, 1, 1);                           // vtable +0x32C, 3 stack args (RET 0xC), result unused (the vtable pointer is read BEFORE the store)
// this->0x762 = 0;
// sys = [0x006A8C64];  eng = sys->0x98;  o = eng->0xAE0;                                  // g_pSysInterface (global POINTER, used unchecked), read once
// id = o.vf0(0x0068734C, 0x0068E1E8);                                                    // vtable +0 of o, 2 stack args (RET 8); EAX at the call = the vtable pointer of o, EDX = eng
// eax = 0x0050A5F0(this /*ECX*/, id /*EDX*/);                                            // __fastcall-like, no stack args; result left in EAX
// return this.vf404(1);                                                                  // vtable +0x650 (= ZTRACKLNKHM2_vf404, 0x0050BFA0), 1 stack arg (RET 4); EAX at the call = eax above
//
// EAX AT THE RET: the result of vf404 = 0x0050BFA0, which can return without writing all of EAX (`mov al,[esp+0xc]`, or the caller's EAX when the flag bit is already set): the call goes
// through a naked preload thunk (ECX = this, EAX = the 0x0050A5F0 result, EDX = vtable pointer) and the lab mock is a naked EAX pass-through. The slot-0 call (string-id lookup, 0x00403FE0
// leaks EAX) also goes through the thunk (its result feeds EDX). 0x00613960 can leak EAX but its results are unused (EAX is overwritten by `mov eax,[esi]`). 0x0050A5F0 writes the full EAX.
// Global read: 0x006A8C64 (pointer, once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf407.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv, eax = eaxv, edx = edxv, ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall Vf407_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall Vf407_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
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
inline uint32_t Vf407_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf407_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf407(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00613960, h2::rdp(self, 0x6C), 0x0Au);
    h2::callThis<uint32_t>(0x00613960, h2::rdp(self, 0x6C), 0x0Bu);
    h2::callThis<uint32_t>(0x00613960, h2::rdp(self, 0x6C), 0x0Eu);
    h2::callThis<uint32_t>(0x00613960, h2::rdp(self, 0x6C), 0x0Fu);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                    // mov eax,[esi]
    h2::wr<uint32_t>(self, 0x76A, 0u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(Vf407_Slot(vt, 203))(self, 1u, 1u, 1u);
    h2::wr<uint32_t>(self, 0x762, 0u);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::rdp(eng, 0xAE0);
    const uint32_t vtO = h2::rd<uint32_t>(o, 0);                                      // mov eax,[ecx]
    const uint32_t id = Vf407_CallV2(Vf407_Slot(vtO, 0), Vf407_Bits(o), vtO, Vf407_Bits(eng), Vf407_Bits(h2::gaddr(0x0068734C)), Vf407_Bits(h2::gaddr(0x0068E1E8)));
    const uint32_t eax = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x0050A5F0))(self, id);
    const uint32_t vtS = h2::rd<uint32_t>(self, 0);                                   // mov edx,[esi]
    return Vf407_CallV1(Vf407_Slot(vtS, 404), Vf407_Bits(self), eax, vtS, 1u);
}

} // namespace h2::impl
