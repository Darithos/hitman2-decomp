// FUN_004cc1a0 -- 0x004CC1A0 -- clothbundle.cpp: search the list object at this+0x72 for the first element whose first dword equals `key`; returns the element pointer or 0.
//
//   uint32_t __thiscall FUN_004cc1a0(void* this, uint32_t key);   // RET 4; EAX = the element pointer (the vf21 result, full EAX) or 0 (xor eax,eax)
//
//   m = [this+0x72]; if (!m) return 0;
//   m.vf18(&it);                       // call [vt+0x48], one stack arg (the 12-byte iterator frame), result ignored; the original reserves 12 bytes (sub esp,0xC)
//   r = [this+0x72].vf21(&it);         // call [vt+0x54] (m re-read from this+0x72 after the first call); loop: if !r return 0; if [r]==key return r; r = [this+0x72].vf21(&it)
//
// Callee-EAX: EAX at every vf18 / vf21 call is the vtable pointer (`mov eax,[ecx]`); a virtual callee can return without writing EAX, so both calls go through naked preload thunks.
// The original's loop starts with `lea ecx,[ecx]` (3 bytes of alignment filler at 0x004CC1CD, executed; skipped here).
// Verified in the function lab (tests/lab/FUN_004cc1a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,m ; mov eax,[ecx] ; push it ; call [eax+0x48]
__declspec(naked) uint32_t __stdcall CC1A0_Call18(void* /*m*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x48]
        ret  8
    }
}
// mov ecx,m ; mov eax,[ecx] ; push it ; call [eax+0x54]
__declspec(naked) uint32_t __stdcall CC1A0_Call21(void* /*m*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x54]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004cc1a0(void* self, void* /*edx*/, uint32_t key) {
    uint32_t it[3];
    void* m = h2::rdp(self, 0x72);
    if (m == nullptr) return 0u;
    CC1A0_Call18(m, it);
    m = h2::rdp(self, 0x72);
    uint32_t r = CC1A0_Call21(m, it);
    while (r != 0u) {
        if (h2::rd<uint32_t>(reinterpret_cast<void*>(r), 0) == key) return r;
        m = h2::rdp(self, 0x72);
        r = CC1A0_Call21(m, it);
    }
    return 0u;
}

} // namespace h2::impl
