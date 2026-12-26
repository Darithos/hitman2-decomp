// FUN_00571be0 -- 0x00571BE0 (48 bytes) -- tracklnk_hm2_if: a callback: get an object from this->0x1C's slot 311; if there is one and its slot 115 accepts
// the flags 0x0010042A (AL != 0), run 0x00503FC0 on it.
//
//   uint32_t __thiscall FUN_00571be0(void* this, uint32_t unused);   // RET 4 (the argument is never read); reads ECX first. Referenced by a pointer immediate
//                                                                   // (`push 0x00571BE0` at 0x005705A5: registered as a callback; no direct caller).
//
//   o = this->0x1C ; s = o->vf311() ;             // `call [eax+0x4DC]`: slot 311 = 0x4DC/4 of o's vtable (receiver unknown: a loaded field)
//   if (!s) return 0 ;                            // EAX = s = 0
//   r = s->vf115(0x0010042A) ;                    // `call [edx+0x1CC]`: slot 115 = 0x1CC/4 of s's vtable (receiver unknown)
//   if (!(uint8_t)r) return r ;                   // EAX = r (all of it: only AL was tested)
//   return 0x00503FC0(s) ;                        // __thiscall, no argument, RET; it writes EAX (`xor eax,eax`) before its first branch, so a plain call keeps it
// Pop counts (frame evidence, rule (az)): slot 311 is called with no push and nothing but register moves and `pop esi ; ret 4` follow on its paths, so it
// pops 0; slot 115 gets one push and on its r==0 path only `pop esi ; ret 4` follow, so it pops 1 dword (4 bytes).
// Callee-EAX: both virtual results reach EAX, so both calls go through naked preload thunks: slot 311 entered with EAX = o's vtable pointer (the original's
// `mov eax,[ecx]`), slot 115 with EAX = s (the original's EAX is still slot 311's result) and EDX = s's vtable pointer (`mov edx,[esi]`).
// No globals. Verified in the function lab (tests/lab/FUN_00571be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall slot 311 (no stack argument) entered with EAX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F571BE0_Vf311(void* /*self*/, void* /*edx*/) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x4DC]
    }
}
// __thiscall slot 115 (1 stack argument, the slot pops it) entered with EAX = eaxIn and EDX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F571BE0_Vf115(void* /*self*/, uint32_t /*eaxIn*/, uint32_t) {
    __asm {
        mov eax, edx
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 0x1CC]
    }
}
} // namespace

uint32_t __fastcall FUN_00571be0(void* self, void* /*edx*/, uint32_t /*unused*/) {
    void* const o = h2::rdp(self, 0x1C);
    const uint32_t s = F571BE0_Vf311(o, nullptr);
    if (s == 0) return 0u;
    void* const sp = reinterpret_cast<void*>(static_cast<uintptr_t>(s));
    const uint32_t r = F571BE0_Vf115(sp, s, 0x0010042Au);
    if (static_cast<uint8_t>(r) == 0) return r;
    return h2::callThis<uint32_t>(0x00503FC0, sp);
}

} // namespace h2::impl
