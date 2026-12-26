// ZTRACKLNKHM2 vtable slot 415 -- 0x0050B1F0 -- when flag 8 of the byte at this+0x7A3 is set: build a string id (two constants through the object at engine+0xAE0), hand it to 0x0050A5F0, clear the flag.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf415(ZTRACKLNKHM2* this);                          // plain RET; EAX = the result of 0x0050A5F0, or the CALLER's EAX on entry
//
// if (!(this->0x7A3 & 8)) return <caller's EAX on entry>;           // EAX is never written on this path -> `entryEax`
// sys = [0x006A8C64]; eng = sys->0x98; obj = eng->0xAE0;            // g_pSysInterface (global POINTER, unchecked); obj of an unknown class
// id = obj.vf0(0x0068734C, 0x0068E104);              // vtable +0, 2 stack args (RET 8): addresses of two .data constants (gaddr)
// r = 0x0050A5F0(this /*ECX*/, id /*EDX*/);                          // register-argument callee (ECX = this, EDX = id), plain RET, no stack args
// this->0x7A3 &= 0xF7;  return r;                                    // the byte is read again after the calls
// Callee-EAX: the vf0 call result goes to EDX (preload thunk: EAX = sys, EDX = vtable like the original; the lab mock is a naked EAX pass-through). 0x0050A5F0 overwrites EAX
// with `mov eax,[0x6a8c64]` before anything else, so its result does not depend on the caller's EAX; its own return is the EAX of its last virtual call (vtable slot 70 of this),
// which I call for real in the game (the lab mocks 0x0050A5F0 with a full-EAX result). It is called as __fastcall(ecx, edx) with no stack arguments (plain RET).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf415.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, two stack arguments (callee pops 8): C++ order a, b = top of stack first
__declspec(naked) uint32_t __stdcall Vf415_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]       // b
        push dword ptr [esp + 24]       // a
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf415(void* self, uint32_t entryEax) {
    if ((h2::rd<uint8_t>(self, 0x7A3) & 0x08u) == 0) return entryEax;
    void* const sys = h2::gp(0x006A8C64);                                                   // mov eax,[0x6a8c64]
    void* const eng = h2::rdp(sys, 0x98);
    void* const obj = h2::rdp(eng, 0xAE0);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);                                           // mov edx,[ecx]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0);
    const uint32_t id = Vf415_CallV2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)), vt,
                                     static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068734C))), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E104))));
    const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x0050A5F0))(self, id);
    h2::wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x7A3) & 0xF7u));
    return r;
}

} // namespace h2::impl
