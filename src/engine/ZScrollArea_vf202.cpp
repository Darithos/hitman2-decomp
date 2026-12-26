// ZScrollArea vtable slot 202 -- 0x004C21D0 -- if the geometry at +0xA4 is the one `ref` names, scroll by (this->vf217() - __ftol(float at +0xB4)) * scale and return AL = 1.
//
//   uint32_t __thiscall ZScrollArea_vf202(ZScrollArea* this, uint32_t ref, float scale);        // RET 8; EAX = see below (callers read AL, we keep all 32 bits)
//
// g = this[0xA4];  if (g == 0) return 0;                                                       // EAX = 0 (`mov eax,[esi+0xa4] ; test ; jz` then `xor al,al`)
// r = 0x00424310([g_pSysInterface+0x98], g);                                                    // GeomPtrToRef (__thiscall, RET 4: `mov ecx,[ecx+4]; jmp 0x004283E0` -> 0x00428370, EAX written on every path)
// if (r != ref) return r & 0xFFFFFF00;                                                          // `xor al,al`: the callee's EAX with AL cleared
// e = __ftol(float [this+0xB4]);                                                                // 0x005A145C: value in ST0 (`fld`), plain RET, EAX = low dword (the helper does the FLD)
// d = this->vf217() - e;                                                                        // vtable +0x364 (ZScrollArea_vf217 0x004C1920: plain RET, takes no stack argument); EAX at the call = e
// this->vf212((float)d * scale, 1);                                                             // vtable +0x350 (vf212 0x004C1B70: RET 8): the second argument is the `push 1` that the plain-RET vf217
//                                                                                               // call leaves on the stack; the first is the product (fild d ; fmul scale ; fstp [esp]) in x87 precision
// return (EAX_of_that_call & 0xFFFFFF00) | 1;                                                   // `mov al,1` after the call
// The original overwrites its own first stack argument slot with d (for the FILD); that slot belongs to the caller and is not observable.
//
// Callee-EAX: the vf212 call's EAX reaches the RET (bits 8..31) and vf212 can leave EAX unwritten (its `FNSTSW AX` paths, a call result ...): the call goes through a naked thunk
// (ZScrollArea_vf202_Vf212) that does the FILD/FMUL/FSTP in x87 and preloads ECX = this and EAX = d (the last EAX write: `sub eax,ebx`). vf217's EAX (d = it - e) likewise: its thunk
// (ZScrollArea_vf202_Vf217) preloads ECX = this and EAX = e (the __ftol result).
// Global read: 0x006A8C64 (pointer, once, unchecked). Verified in the function lab (tests/lab/ZScrollArea_vf202.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// fld dword [p] ; call fn (0x005A145C = __ftol: value in ST0, result in EAX)
__declspec(naked) uint32_t __stdcall ZScrollArea_vf202_Ftol(uintptr_t fn, const void* p) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 4]
        fld  dword ptr [ecx]
        call edx
        ret  8
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments (plain RET) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZScrollArea_vf202_Vf217(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// fild dword [d] ; fmul dword [scale] ; push one ; sub esp,4 ; fstp dword [esp] ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- vf212: __thiscall, TWO stack arguments (float, one), RET 8
__declspec(naked) uint32_t __stdcall ZScrollArea_vf202_Vf212(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t d, uint32_t scaleBits, uint32_t one) {
    __asm {
        fild  dword ptr [esp + 16]      // d
        fmul  dword ptr [esp + 20]      // scale (memory operand, the raw bits as the original's stack slot)
        push  dword ptr [esp + 24]      // one   (the second argument; each push moves ESP by 4)
        sub   esp, 4
        fstp  dword ptr [esp]           // the product: the first argument
        mov   ecx, [esp + 16]           // ecxv
        mov   eax, [esp + 20]           // eaxIn
        call  dword ptr [esp + 12]      // fn
        ret   24
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf202(void* self, void* /*edx*/, uint32_t ref, uint32_t scaleBits) {
    const uint32_t g = rd<uint32_t>(self, 0xA4);
    if (g == 0) return 0u;
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), g);
    if (r != ref) return r & 0xFFFFFF00u;
    const uint32_t e = ZScrollArea_vf202_Ftol(h2::resolveCall(0x005A145C), static_cast<const uint8_t*>(self) + 0xB4);
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t fn217 = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x364);
    const uint32_t d = ZScrollArea_vf202_Vf217(fn217, me, e) - e;
    const uint32_t fn212 = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x350);
    const uint32_t res = ZScrollArea_vf202_Vf212(fn212, me, d, d, scaleBits, 1u);
    return (res & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
