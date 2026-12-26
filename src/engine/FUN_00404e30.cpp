// FUN_00404e30 -- 0x00404E30 -- configreader.cpp (module guess): read the dword at [g_pSysInterface+0x1814] (0x005B3060: `mov eax,[ecx]; ret`) and hand it to this object's own
// virtual slot 16.
//
//   uint32_t __thiscall FUN_00404e30(void* this);    // plain RET, no stack argument; EAX = the result of the virtual call
//
//   sys = [0x006A8C64];  vt = [this];                         // read in this order, before the direct call
//   v = 0x005B3060(sys + 0x1814);                             // __thiscall, no stack argument, writes all of EAX (`mov eax,[ecx]`)
//   return vt[16](this, v);                                   // call [edi+0x40]: __thiscall, 1 stack argument
//
// Slot 16: this function is slot 17 of the tables 0x0063B5B0 and 0x0063B630 (dwords 0x0063B5F4 / 0x0063B674); slot 16 of both is 0x00404E50 (RET 4). Pop count 1 dword from the
// original's frame: after the call it does `pop edi ; pop esi ; ret`, which restores the two saved registers only if the callee popped the pushed dword.
// Callee-EAX rule: the virtual call's EAX reaches our EAX; in the original EAX at the call is v (the pushed value). The call goes through a naked preload thunk that enters the slot with
// ECX = this, EAX = v (FUN_00404e30_VCallEax); the vtable pointer is read before the direct call as in the original (0x005B3060 writes nothing).
// EDX at the virtual call: the original's EDX is the caller's (0x005B3060 does not touch it); ours is the thunk's scratch (0x00404E50 writes EDX before reading it).
// Global read: 0x006A8C64 (pointer, used unchecked).
// Verified in the function lab (tests/lab/FUN_00404e30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = self, EAX = arg, push arg, call [vt+0x40]: the slot pops its argument (RET 4).
__declspec(naked) uint32_t __stdcall FUN_00404e30_VCallEax(void* /*self*/, void* /*vt*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 40h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00404e30(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const vt = h2::rdp(self, 0);
    const uint32_t v = h2::callThis<uint32_t>(0x005B3060, static_cast<uint8_t*>(sys) + 0x1814);
    return FUN_00404e30_VCallEax(self, vt, v);
}

} // namespace h2::impl
