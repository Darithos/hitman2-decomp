// ZLNKWHANDS vtable slot 291 -- 0x00481BA0 -- store a rectangle (a2..a5) in the sub-object at +0x293 and apply the value a1 (float) to it, unless this+0x40D is set.
//
//   uint32_t __thiscall ZLNKWHANDS_vf291(ZLNKWHANDS* this, float a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = see below (callers may read it)
//
//   b = *(uint8_t*)(this + 0x40D);  if (b != 0) return (entryEax & 0xFFFFFF00) | b;       // `mov al,[esi+0x40D] ; test al,al ; jnz exit`: only AL written -> the CALLER's EAX in bits 8..31
//   vt = *(void***)this;                                                                  // EDI: read ONCE, used for the next two calls
//   r230 = vt[230](this);   r190 = vt[190](this, r230);   if (r190 & 0x100) a1 = 0;      // `test ah,1` (bit 8) zeroes the stack argument a1 itself
//   p = this.vf311();   if (p) { float v[3] = {0,0,0}; p.vf193(v); }                      // vtable re-read; v = the 12-byte local of the original (only the address is passed)
//   callThis(0x0046FC90, this + 0x293, a2, a3, a4, a5);                                  // RET 16; the original builds the 16-byte block (a2,a3,a4,a5) on the stack; result dead
//   x87: fld a1 ; fcomp [0x0063B7F0] (0.0f) ; fnstsw ax ; test ah,0x44 ; jp ...          // reproduced with the same FLD / FCOMP / FNSTSW in an __asm block
//   equal (jnp):   r = callThis(0x0046FBC0, this + 0x293, 0, 1);  return this.vf288() with EAX preloaded = r      // vtable re-read ; plain RET
//   otherwise:     r = callThis(0x0046FE30, this + 0x293);  if (r & 0xFF) return r;  return callThis(0x0046FBC0, this + 0x293, a1, 1);
//
// EAX AT THE RET (callee-EAX rule). Four exits:
//   * the early exit above: (entryEax & 0xFFFFFF00) | b  -> the function takes `uint32_t entryEax` as its second parameter (the hook stub copies the caller's EAX into it);
//   * vf288 (0x00481CA0, same target for ZLNKWHANDS / ZPlayer / ZActor): it does NOT write all of EAX (early `ret` after `call 0x0046FE10` leaves EAX with AL = 0, the other exit is `mov al,1`), so
//     the call goes through a naked thunk that preloads ECX and EAX = the 0x0046FBC0 result, which is what the original has in EAX at that call;
//   * 0x0046FE30 (`mov eax,[ecx+0x35] ; test eax,eax ; setl al ; ret`) writes ALL of EAX: its result is returned as it is when AL != 0;
//   * 0x0046FBC0 (RET 8) begins with `mov eax,[esp+0xC]` after its first call, so it writes all of EAX on every path, independent of entry EAX.
// The x87 status word (AX of FNSTSW) is overwritten by the callees before the RET on every path, so it never reaches EAX; the compare is still executed on the live FPU (a1 may be
// NaN / denormal; the sticky exception bits are those of the real FCOMP).
// Slots 230 (0x00470500), 190 (0x0047D160) and 311 (0x00481080) write all of EAX on every path (read in the asm), and their results are used as full values.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf291.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee, no stack arguments, that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf291_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// FLD dword [a1] ; FCOMP dword [0x0063B7F0] ; FNSTSW AX  -> the x87 status word
uint32_t ZLNKWHANDS_vf291_Fcomp(const uint32_t* a1) {
    uint32_t sw;
    __asm {
        mov   ecx, a1
        fld   dword ptr [ecx]
        mov   edx, 0x0063B7F0
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf291(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    const uint8_t flag = rd<uint8_t>(self, 0x40D);
    if (flag != 0) return (entryEax & 0xFFFFFF00u) | flag;

    void* const* const vt = reinterpret_cast<void* const*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));     // EDI
    const uint32_t r230 = reinterpret_cast<uint32_t(__thiscall*)(void*)>(vt[230])(self);
    const uint32_t r190 = reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(vt[190])(self, r230);
    if (r190 & 0x100u) a1 = 0u;

    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 311)));
    if (p != nullptr) {
        uint32_t v[3] = {0u, 0u, 0u};
        h2::vcall<uint32_t>(p, 193, u32(v));
    }

    h2::callThis<uint32_t>(0x0046FC90, o + 0x293, a2, a3, a4, a5);

    const uint32_t sw = ZLNKWHANDS_vf291_Fcomp(&a1);
    const uint32_t cc = (sw >> 8) & 0x44u;                      // test ah,0x44 ; jp: parity even jumps, so the fall-through is exactly the equal case (C3 set, C2 clear)
    if (cc == 0x40u || cc == 0x04u) {
        const uint32_t r = h2::callThis<uint32_t>(0x0046FBC0, o + 0x293, 0u, 1u);
        const uint32_t m288 = rd<uint32_t>(rdp(self, 0), 288u * 4u);
        return ZLNKWHANDS_vf291_CallEax0(m288, u32(self), r);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x0046FE30, o + 0x293);
    if ((r & 0xFFu) != 0u) return r;
    return h2::callThis<uint32_t>(0x0046FBC0, o + 0x293, a1, 1u);
}

} // namespace h2::impl
