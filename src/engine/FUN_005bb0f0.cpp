// FUN_005bb0f0 -- 0x005BB0F0 -- map the word handle kept at this+0x5C to a pointer through the geometry manager (m.vf23(handle)); 0 when the handle is 0.
//
//   uint32_t __thiscall FUN_005bb0f0(void* this);        // plain RET, no stack argument; EAX = the callee's result (full EAX) or 0
//
//   h = (uint16_t)this->0x5C;                            // `xor eax,eax ; mov ax,[ecx+0x5c] ; test ax,ax`: EAX = the zero-extended word
//   if (h == 0) return 0;                                // `xor eax,eax`
//   sys = [[0x006643D8]];  edb = [sys + 0x98];  m = [edb + 4];                  // 0x006643D8: .rdata cell holding 0x006A8C64; m = the geometry manager (vtable 0x0063F598)
//   return m.vf23(h);                                    // `mov edx,[ecx] ; push eax ; call [edx+0x5C]`: __thiscall, ONE stack argument, popped by the callee (RET 4), result = EAX
//
// CALLEE-EAX: EAX at the call is h (non-zero). The slot-23 target of the manager class (vtable 0x0063F598) is 0x004295B0 (`mov ax,[esp+4] ; test ax,ax ; je Z ; mov ecx,[ecx+0x51] ; movzx eax,ax ;
// shl eax,5 ; lea eax,[eax+ecx-0x20] ; ret 4` / `xor eax,eax ; ret 4`): it writes the full EAX on both paths. The receiver is a loaded pointer, so the call goes through a naked thunk that loads ECX, EAX
// (= h) and EDX (= the vtable) exactly like the original (a target that leaves EAX alone would then hand h back).
// The original ends in a plain `RET` right after a call that pops its own argument, so the slot target must be `RET 4` (0x004295B0 is).
// Callers (FUN_005BA620, Hide, MakeInactive ...) call it with ECX = the object and nothing pushed: __thiscall, no stack arguments.
// Globals: 0x006643D8 is .rdata (constant, read with g<>); g_pSysInterface 0x006A8C64 is read once (pointer fixture in the lab test).
// Verified in the function lab (tests/lab/FUN_005bb0f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005bb0f0_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005bb0f0(void* self, void* /*edx*/) {
    const uint32_t h = h2::rd<uint16_t>(self, 0x5C);
    if (h == 0u) return 0u;
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    const uint32_t vt = h2::rd<uint32_t>(m, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x5C);
    return FUN_005bb0f0_CallThis1(fn, P(m), h, vt, h);
}

} // namespace h2::impl
