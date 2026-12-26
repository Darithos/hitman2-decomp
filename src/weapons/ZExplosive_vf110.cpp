// ZExplosive vtable slot 110 -- 0x00504440 -- load the explosive's properties from a property stream (the record type byte decides how some fields are read).
//
//   uint32_t __thiscall ZExplosive_vf110(ZExplosive* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(stream)                       (__stdcall, one stack argument, a bare `ret 4`: it does nothing; result ignored)
// a = 0x005BF8E0(stream)                   (__thiscall on the stream, no stack args: the current record's type, AL, upper bits = whatever the callee leaves)
// if (AL(a) == 0x0A) 0x005C0250(stream, this+0x3E, 1)        (__thiscall, RET 8: a `jmp 0x005C0330`, reads 1 word)
// b = 0x005BF8E0(stream)
// if (AL(b) == 0x08) {                                       (the original reuses the CALLER-PUSHED ARGUMENT SLOT as the buffer: `lea ecx,[esp+0x10]` is the address of its own stack
//     slot = (uint32_t)stream;                                argument, which starts as the stream pointer (kept in ESI) and keeps it when the callee writes nothing)
//     0x005C0240(stream, &slot, 1)                           (a `jmp 0x005C0460`: reads 1 dword)
//     this->0x3A = 0x00424330([0x006A8C64]->0x98, slot)      (slot RE-READ after the call, then the global, then its field; __thiscall, 1 stack arg)
// }
// 0x005C0250(stream, this+0x40, 1)   0x005C0150(stream, this+0x1E, 1)   0x005C0150(stream, this+0x22, 1)     (0x005C0150 reads floats)
// 0x005C0260(stream, this+0x1A, 1)   (reads a byte flag)             0x005C0150(stream, this+0x26, 1)
// c = 0x005BF8E0(stream)
// if (AL(c) == 0x0B) e = 0x005C0460(stream, this+0x54, 1)    (reads 1 dword)
// return 0x005BF900(stream)                (__thiscall, no stack args, plain RET: skips to the next record; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. On its early-exit paths (first record byte 0xFF / next-record skipping) it returns with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. In the original the EAX at its entry is the result of the preceding call: 0x005C0460 when AL(c) == 0x0B, otherwise the result of the third
// 0x005BF8E0 (`cmp al,0x0B` does not change EAX; `mov ecx,esi` neither). A C++ call cannot choose EAX, so the last call goes through a naked thunk that loads ECX and EAX first
// (ZExplosive_vf110_CallEax0). Both feeding callees write the whole of EAX on every path (0x005BF8E0: `mov eax,[..]` then `or/and al`; 0x005C0460: `movzx eax,byte [..]` / `xor eax,eax`).
// The other callee results (0x0047E340, 0x005C0250, 0x005C0150, 0x005C0260, 0x005C0240, 0x00424330 -> stored) are dead / stored, not returned.
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, only on the AL(b) == 8 path).
// Verified in the function lab (tests/lab/ZExplosive_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZExplosive_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZExplosive_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));   // the caller-pushed argument slot, reused as a buffer by the original
    h2::callStd<void>(0x0047E340, stream);
    const uint32_t a = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((a & 0xFFu) == 0x0Au) h2::callThis<uint32_t>(0x005C0250, stream, o + 0x3E, 1u);
    const uint32_t b = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((b & 0xFFu) == 0x08u) {
        h2::callThis<uint32_t>(0x005C0240, stream, &slot, 1u);
        const uint32_t ref = slot;                                                // re-read after the call, like `mov edx,[esp+0xc]`
        void* const helper = rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper, ref);
        wr<uint32_t>(self, 0x3A, r);
    }
    h2::callThis<uint32_t>(0x005C0250, stream, o + 0x40, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x1E, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x22, 1u);
    h2::callThis<uint32_t>(0x005C0260, stream, o + 0x1A, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x26, 1u);
    const uint32_t c = h2::callThis<uint32_t>(0x005BF8E0, stream);
    uint32_t eax = c;
    if ((c & 0xFFu) == 0x0Bu) eax = h2::callThis<uint32_t>(0x005C0460, stream, o + 0x54, 1u);
    return ZExplosive_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), eax);
}

} // namespace h2::impl
