// ZHM2NightvisionCamera vtable slot 82 -- 0x004EEF90 -- hand a property (named by the string 0x0068C154, value = the object resolved from this->8) to the object found at
// g_pSysInterface->0x98 + 0x1C4B, through that object's virtual method 24.
//
//   uint32_t __thiscall ZHM2NightvisionCamera_vf082(ZHM2NightvisionCamera* this);          // plain RET; EAX = the result of the virtual call (see below)
//
// ref = this->8;
// P = 0x00422270(sys->0x98 /*ECX*/);                         // __thiscall, no args: `lea eax,[ecx+0x1c4b]; ret` (a full-EAX writer); P is an object with a vtable
// val = 0x00424300(sys->0x98 /*ECX*/, ref);                  // __thiscall, 1 stack arg, the global is READ AGAIN before it; `mov ecx,[ecx+4]; jmp 0x00428370` - writes all of EAX on every path
// return P.vf24(0x0068C154, val, 0x10);                      // vtable +0x60, __thiscall, 3 stack args (RET 12); EAX = the result of this call
//
// Callee-EAX: P is a pointer returned by a call (any class), so a slot-24 method may return without writing EAX (or only AL): the original then returns the EAX it had at the call, which is
// `val` (the result of 0x00424300; ECX = P). The call goes through a naked thunk that preloads ECX and EAX like the original (EDX at the call is leftover of 0x00424300's code and is not
// reproducible; it is not part of the contract); the lab mock is a naked pass-through that sometimes returns its entry EAX unchanged.
// Global reads: 0x006A8C64 (pointer, read twice: before each of the two helper calls). Address of a global passed: 0x0068C154 (gaddr, no access).
// Verified in the function lab (tests/lab/ZHM2NightvisionCamera_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a3 ; push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with THREE stack arguments (RET 12) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHM2NightvisionCamera_vf082_CallVf24(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2   (each push moves ESP by 4: the arguments now start at esp+8)
        push dword ptr [esp + 24]       // a1
        mov  ecx, [esp + 20]            // ecxv
        mov  eax, [esp + 24]            // eaxIn
        call dword ptr [esp + 16]       // fn (the address is read before the return address is pushed)
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZHM2NightvisionCamera_vf082(void* self, void* /*edx*/) {
    const void* const sys1 = h2::gp(0x006A8C64);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x8);
    const void* const eng1 = h2::rdp(sys1, 0x98);
    const void* const p = h2::callThis<const void*>(0x00422270, eng1);
    const void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(p, 0);                  // the original loads the vtable (EBX) before the 0x00424300 call and keeps it
    const uint32_t val = h2::callThis<uint32_t>(0x00424300, eng2, ref);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    return ZHM2NightvisionCamera_vf082_CallVf24(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), val,
                                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068C154))), val, 0x10u);
}

} // namespace h2::impl
