// ZENVIRONMENT vtable slot 137 -- 0x0043A3C0 -- fetch a 36-byte record from an engine sub-object, patch its last dword with the argument, hand it back, then call this->vf131(1).
//
//   uint32_t __thiscall ZENVIRONMENT_vf137(ZENVIRONMENT* this, uint32_t a1);       // RET 4; EAX = the result of the last virtual call (this->vf131), see below
//
// this.vf139();                                                  // vtable +0x22C, __thiscall, no args (ECX still = this); result ignored
// uint32_t local[9];                                             // sub esp,0x24: 36 bytes = the whole frame the original reserves
// sys = [0x006A8C64];  o = sys->0x18A0->0x18;                    // g_pSysInterface (global POINTER, used unchecked) -> object -> object
// o.vf25(this->0x08->0x68, local);                               // vtable +0x64, __thiscall, 2 stack args; the callee may fill all 36 bytes
// local[7] = a1;                                                 // mov [esp+0x20],eax (local + 0x1C)
// sys = [0x006A8C64];  o = sys->0x18A0->0x18;                    // RE-READ (the global and the pointer chain)
// o.vf33(this->0x08->0x68, local);                               // vtable +0x84, __thiscall, 2 stack args
// return this.vf131(1);                                          // vtable +0x20C, __thiscall, 1 stack arg; EAX at the call = the vtable pointer ([esi])
// Callee-EAX: the last call is a virtual method of this object's class hierarchy that may return without writing EAX (then the original returns the vtable pointer it had loaded
// into EAX), so it goes through a naked thunk that preloads ECX and EAX like the original; the lab mock sometimes returns its entry EAX (or only AL) to prove it.
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZENVIRONMENT_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZENVIRONMENT_vf137_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZENVIRONMENT_vf137(void* self, void* /*edx*/, uint32_t a1) {
    h2::vcall<uint32_t>(self, 139);
    uint32_t local[9];
    std::memset(local, 0, sizeof local);
    {
        const void* const sys = h2::gp(0x006A8C64);
        const void* const o = h2::rdp(h2::rdp(sys, 0x18A0), 0x18);
        h2::vcall<uint32_t>(o, 25, h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68), local);
    }
    local[7] = a1;
    {
        const void* const sys = h2::gp(0x006A8C64);
        const void* const o = h2::rdp(h2::rdp(sys, 0x18A0), 0x18);
        h2::vcall<uint32_t>(o, 33, h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68), local);
    }
    const uint32_t vtbl = h2::rd<uint32_t>(self, 0);
    return ZENVIRONMENT_vf137_CallEax1(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtbl)), 131 * 4)), ptrBits(self), vtbl, 1u);
}

} // namespace h2::impl
