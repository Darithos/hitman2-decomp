// ZParticleController vtable slot 128 -- 0x00446B40 -- register a pointer in the controller's table of 128 (pointer, dword) pairs (8 bytes each) at this+0x2801C and return its index.
//
//   uint32_t __thiscall ZParticleController_vf128(ZParticleController* this, uint32_t ptr, uint32_t a2);        // RET 8; a2 is unused
//
// for (i = 0; i < 0x80; ++i) {                       // slot i = this + 0x2801C + 8*i
//     v = *(uint32_t*)slot;
//     if (v == 0)   { *(uint32_t*)slot = ptr; return i; }       // first free slot: store the pointer, EAX = i
//     if (v == ptr) { return i; }                                // already registered: EAX = i
// }                                                              // (an empty slot is tested BEFORE the match, so ptr == 0 is stored into the first free slot)
// table full and no match: h = [0x006A8C88];                     // g_pInt3Handler, a global function pointer
//                          if (h) EAX = h();                    // `call eax` with EAX = h, no arguments; EAX stays whatever the handler leaves
//                          else   INT3, then fall through with EAX = 0 (= h); the original does not return early after the INT3.
// EAX AT THE RET: i on the two normal paths (INC EAX counter; a full write); on the full-table path the handler's EAX -- the handler may return without writing EAX, then EAX is still h
// (the callee-EAX rule), so the call goes through a naked helper that has EAX = h at the call; with h == 0 the helper executes the INT3 and returns EAX = 0.
// Global read: 0x006A8C88 (once, only on the full-table path). The helper is the only code that executes the CALL / the INT3 (a plain C++ call could not choose EAX).
// Unchecked by the lab: what the real handler does with ECX/EDX/flags and the stack (the original calls it like a plain cdecl/stdcall function without arguments and ignores the cleanup).
// Verified in the function lab (tests/lab/ZParticleController_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,h ; test eax,eax ; jz int3 ; call eax ; ret   |   int3: INT3 ; ret   -- EAX = h (the original's EAX) at the call and at the INT3, EAX of the callee / h afterwards.
__declspec(naked) uint32_t __stdcall ZParticleController_vf128_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZParticleController_vf128(void* self, void* /*edx*/, uint32_t ptr, uint32_t /*a2*/) {
    uint32_t off = 0x2801Cu;
    for (uint32_t i = 0; i < 0x80u; ++i, off += 8u) {
        const uint32_t v = h2::rd<uint32_t>(self, off);
        if (v == 0u) {
            h2::wr<uint32_t>(self, off, ptr);
            return i;
        }
        if (v == ptr) return i;
    }
    return ZParticleController_vf128_Int3Handler(h2::g<uint32_t>(0x006A8C88));
}

} // namespace h2::impl
