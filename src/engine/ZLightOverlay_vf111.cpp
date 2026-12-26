// ZLightOverlay vtable slot 111 -- 0x0047AE90 -- copy an overlay: call the global handler [0x006A8C88] (g_pInt3Handler), run the base copy ZGEOM_vf111 (0x0043C870 -> this->vf19(src)),
// and when src->vf115(0x2000FC) reports true copy 19 dwords src+0x24 -> this+0x24 and the three dwords at +0x20, +0x1C, +0x18.
//
//   uint32_t __thiscall ZLightOverlay_vf111(ZLightOverlay* this, ZLightOverlay* src);      // RET 4
//
// h = [0x006A8C88]  (read once, first)
// if (h) h(); else INT3;                    // `call eax` with ECX = this, EDX = the caller's EDX, EAX = h; after an INT3 (a debugger resumed it) the function carries on like after the call
// callThis(0x0043C870, this, src);           // __thiscall, 1 stack arg (jmp [vtbl+0x4C]); result ignored (EAX is overwritten by the next load)
// r = src->vf115(0x2000FC)                   // `mov eax,[ebx]; push 0x2000FC; mov ecx,ebx; call [eax+0x1CC]`; only AL is tested
// if (AL(r) == 0) return r;                  // EAX AT THE RET: the callee's full EAX (jz to the pops; nothing writes EAX afterwards)
// forward `rep movsd` (ecx = 0x13) src+0x24 -> this+0x24, ONE DWORD AT A TIME (overlapping src/this smears as the string op does);
// [this+0x20] = [src+0x20]; [this+0x1C] = [src+0x1C]; eax = [src+0x18]; [this+0x18] = eax; return eax;     // the loads and stores interleave in exactly this order
//
// EAX AT THE RET: AL == 0 path = full result of vf115; copy path = the dword [src+0x18] read AFTER the copy (a full write: the stores into this+0x18.. come after that read; when this and src overlap the
// read sees the smeared bytes). Callee-EAX audit: slot 115 (0x1CC) has ONE target in every class of data/vtables_raw.json, ZGEOM_vf115 0x0043E880: it loads EAX from [ecx+0xC] first and then writes only AL
// (`xor al,al` / `mov al,1`), so its upper bits are the (non-leaky: fully overwritten) chain pointer / 0; it never leaves the entry EAX (= the vtable pointer) in the result, hence a plain return of the
// call is the original's EAX and no naked preload thunk is needed. 0x0043C870's result is dead.
// Unchecked by the lab: the real handler (a mock; the handler is called through a naked helper that loads ECX = this, EDX = edx, EAX = h like the original, but the handler's visible stack below
// the return address (the original has saved EBX/EBP/the return address there) differs and is NOT reproduced; a handler that reads [esp+4] sees different data), the INT3 path runs under a vectored
// breakpoint handler of the test, and the real vf19 / vf115 (mocked).
// Verified in the function lab (tests/lab/ZLightOverlay_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ECX = self, EDX = edx, EAX = h; h != 0: call h (no arguments, result ignored by the caller); h == 0: INT3.
__declspec(naked) void __stdcall ZLightOverlay_vf111_Handler(void* self, uint32_t edx, uint32_t h) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        test eax, eax
        jz   L_int3
        call eax
        ret  12
    L_int3:
        int  3
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLightOverlay_vf111(void* self, void* edx, void* src) {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    ZLightOverlay_vf111_Handler(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(edx)), h);
    h2::callThis<uint32_t>(0x0043C870, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x002000FCu);
    if ((r & 0xFFu) == 0) return r;
    volatile uint32_t* s = reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(src) + 0x24);
    volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(self) + 0x24);
    for (uint32_t n = 0x13; n != 0; --n) {                                  // rep movsd, DF clear
        const uint32_t v = *s;
        *d = v;
        s = reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(s) + 4);
        d = reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(d) + 4);
    }
    volatile uint32_t* vs = reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(src));
    volatile uint32_t* vd = reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(self));
    const uint32_t c20 = *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vs) + 0x20);
    *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vd) + 0x20) = c20;
    const uint32_t c1c = *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vs) + 0x1C);
    *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vd) + 0x1C) = c1c;
    const uint32_t c18 = *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vs) + 0x18);
    *reinterpret_cast<volatile uint32_t*>(reinterpret_cast<volatile uint8_t*>(vd) + 0x18) = c18;
    return c18;
}

} // namespace h2::impl
