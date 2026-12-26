// ZGEOM vtable slot 104 -- 0x0043C880 -- compare the flag byte (bits 24..30 of the dword at +0x23) of this->0xC and other->0xC: if they differ ask `other` to destroy itself, else
// run 0x005BC5E0 on the two +8 fields and (when `arg` is non-zero) call other.vf110(arg).
//
//   uint32_t __thiscall ZGEOM_vf104(ZGEOM* this, ZGEOM* other, uint32_t arg);         // RET 8; EAX see below
//
// if (((other->0xC)[0x23] ^ (this->0xC)[0x23]) & 0x7F000000) {         (unaligned dword reads at +0x23)
//     r = other.vf127(1);   return (r & 0xFFFFFF00) | 1;               (`mov al,1` after the call: only AL is written)
// }
// 0x005BC5E0(other->8, this->8);                                       (__thiscall on other->8, one stack arg = this->8)
// if (arg == 0) return 0;                                              (EAX = arg = 0)
// r = other.vf110(arg);   return r & 0xFFFFFF00;                       (`xor al,al` after the call)
//
// EAX AT THE vf110 CALL (callee-leak fix): the original reaches the call with `mov eax,[esp+0xC]` (= arg) and nothing else written to EAX. A vf110 that returns without writing
// EAX hands that back (the common default stub 0x0047E340 of ZGEOM / ZHELPER / ZSTDOBJ is a bare `ret 4`, 0x0050FE30 of ZEditorGroup / ZSHAPE / ZParticleController ... also leaks),
// so the function's result is then arg & 0xFFFFFF00, not whatever EAX the compiler held. The vf110 call therefore goes through a naked thunk (ZGEOM_vf104_CallThisEax1) that
// loads ECX, EAX = arg and the stack argument like the original. (The vf127 call has EAX = the xor/test result; every slot-127 target known writes EAX, audit-clean: left as a plain vcall.)
//
// Verified in the function lab (tests/lab/ZGEOM_vf104.cpp), full EAX compared on all three paths; the slot-110 mock is a naked EAX pass-through that sometimes returns without
// writing EAX / writes only AL. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGEOM_vf104_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGEOM_vf104(void* self, void* /*edx*/, void* other, uint32_t arg) {
    void* const sc = rdp(self, 0x0C);
    void* const oc = rdp(other, 0x0C);
    const uint32_t x = rd<uint32_t>(oc, 0x23) ^ rd<uint32_t>(sc, 0x23);
    if ((x & 0x7F000000u) != 0) {
        const uint32_t r = h2::vcall<uint32_t>(other, 127, 1u);
        return (r & 0xFFFFFF00u) | 1u;
    }
    h2::callThis<uint32_t>(0x005BC5E0, rdp(other, 8), rd<uint32_t>(self, 8));
    if (arg == 0) return 0u;
    const uint32_t r = ZGEOM_vf104_CallThisEax1(rd<uint32_t>(rdp(other, 0), 110u * 4u), u32(other), arg, arg);   // vtable read right before the call, like the original
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
