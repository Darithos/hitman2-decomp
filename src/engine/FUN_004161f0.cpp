// FUN_004161f0 -- 0x004161F0 -- cconfiguration.cpp: create the global 16-byte object 0x006A830C (vtable 0x0063BEB4, callback 0x00416240) and register it (or null when the allocation fails) with the object at 0x006A8C7C.
//
//   uint32_t __cdecl FUN_004161f0(void);   // no arguments, no ECX read, plain RET; EAX = the result of vf25 of the object [0x006A8C7C] (call [vt+0x64], one stack arg, popped by the callee)
//
//   p = 0x004DFA10(0x10);                                   // __cdecl allocator, one stack arg (RET plain, `add esp,4` after)
//   if (p) { [p+8]=0; [p]=0x0063BEB4; [p+0xC]=0x00416240; o=[0x006A8C7C]; [0x006A830C]=p; return o.vf25(p); }
//   o=[0x006A8C7C]; [0x006A830C]=0; return o.vf25(0);       // vtable stored by the object at [0x006A8C7C] is not known here: slot = 0x64/4 = 25 of ITS vtable
//
// Callee-EAX (R1): EAX at the virtual call is p on the first path and 0 on the second (`xor eax,eax`); the slot may return without writing EAX, so the call goes through a naked preload thunk.
// Globals: 0x006A8C7C (read, a pointer), 0x006A830C (written). Verified in the function lab (tests/lab/FUN_004161f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push eax ; call [edx+0x64]   (ECX = obj, EAX = arg at the call)
__declspec(naked) uint32_t __stdcall F61f0_Call25(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x64]
        ret  8
    }
}
} // namespace

uint32_t __cdecl FUN_004161f0() {
    void* const p = reinterpret_cast<void*>(h2::callCdecl<uint32_t>(0x004DFA10, 0x10u));
    if (p != nullptr) {
        h2::wr<uint32_t>(p, 0x8, 0u);
        h2::wr<uint32_t>(p, 0x0, 0x0063BEB4u);
        h2::wr<uint32_t>(p, 0xC, 0x00416240u);
        void* const o = h2::gp(0x006A8C7C);
        h2::gset<uint32_t>(0x006A830C, reinterpret_cast<uint32_t>(p));
        return F61f0_Call25(o, reinterpret_cast<uint32_t>(p));
    }
    void* const o = h2::gp(0x006A8C7C);
    h2::gset<uint32_t>(0x006A830C, 0u);
    return F61f0_Call25(o, 0u);
}

} // namespace h2::impl
