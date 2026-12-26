// ZTTFONT vtable slot 149 -- 0x004C3C10 -- find the glyph record for character code a1 in the font's sorted table (bsearch); when it is not found, look up the blank (0x20) instead.
//
//   uint32_t __thiscall ZTTFONT_vf149(ZTTFONT* this, uint32_t a1);        // RET 4; EAX = the found record, or [this+0xA0] (the table base) when even 0x20 is missing
//
// key = a1;                                                        // the original passes the address of its own ARGUMENT slot as the key: here a local copy
// r = cdecl 0x005A277A(&key, dword[this+0xA0], dword[dword[this+0x9C]+8], 0x14, 0x004C43A0);      // bsearch(key, base, count, 20-byte records, compare function 0x004C43A0)
// if (r != 0) return r;
// tmp = ZString (0x80-byte frame of the original, written by the callee);
// s = this.vf113(&tmp, 1);                                        // vtable +0x1C4, __thiscall, 2 stack args (RET 8); returns &tmp (verified: ends MOV EAX,ESI with ESI = arg1)
// callThis 0x005B3060(s);                                         // ZString::c_str (mov eax,[ecx]; ret): result unused (the next instruction overwrites EAX)
// callThis 0x005B28D0(&tmp);                                      // ~ZString
// key = 0x20;                                                     // the original overwrites its argument slot with 0x20
// r = cdecl 0x005A277A(&key, dword[this+0xA0], dword[dword[this+0x9C]+8], 0x14, 0x004C43A0);      // this+0x9C, this+0xA0 are RE-READ here, in the original's order: [+0x9C], [+0xA0], store, [list+8]
// if (r != 0) return r;
// return dword[this+0xA0];                                        // mov eax,[esi+0xA0]
//
// EAX AT THE RET: the bsearch result (non-zero) or the table pointer; 0x005A277A (CRT bsearch) writes EAX on every path (tools/audit_callee_eax.py: not leaky), vf113 = 0x0043C550 neither
// (the ZTTFONT slot 113 target; ZTTFONT has no derived class).
// The ZString local is sized 0x80 bytes from the original's `sub esp,0x80` frame region; the key lives in a local (4 bytes: bsearch only reads it).
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZTTFONT_vf149.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTTFONT_vf149(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t key = a1;
    {
        const void* list = h2::rdp(self, 0x9C);
        const uint32_t count = h2::rd<uint32_t>(list, 8);
        const uint32_t base = h2::rd<uint32_t>(self, 0xA0);
        const uint32_t r = h2::callCdecl<uint32_t>(0x005A277A, &key, base, count, 0x14u, 0x004C43A0u);
        if (r != 0u) return r;
    }
    alignas(4) uint8_t tmp[0x80];
    const uint32_t s = h2::vcall<uint32_t>(self, 113, static_cast<void*>(tmp), 1u);
    h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(s)));
    h2::callThis<uint32_t>(0x005B28D0, tmp);
    const void* list = h2::rdp(self, 0x9C);
    const uint32_t base = h2::rd<uint32_t>(self, 0xA0);
    key = 0x20u;
    const uint32_t count = h2::rd<uint32_t>(list, 8);
    const uint32_t r = h2::callCdecl<uint32_t>(0x005A277A, &key, base, count, 0x14u, 0x004C43A0u);
    if (r != 0u) return r;
    return h2::rd<uint32_t>(self, 0xA0);
}

} // namespace h2::impl
