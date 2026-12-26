// CSelectListDraw_RemoveEntry -- 0x0055B7F0 -- removes the entry equal to `entry` (same id dword and case-insensitively equal name) from a list of 0x48-byte records at this+0x9A (count at
// this+0x96), shifts the following records and the parallel dword table at this+0x249A down, fixes the selection / scroll state, then calls the update virtual (slot 47).
//
//   uint32_t __thiscall CSelectListDraw_RemoveEntry(void* this, void* entry);   // RET 4; EAX = the slot-47 result (full)
//
//   for (i = 0, e = this+0x9A; count != 0; ) { if (0x00619070(entry+4, e+4) == 0 && [entry] == [e]) goto found ; ++i ; e += 0x48 ; if (i == [this+0x96]) break }   (strcmpi: cdecl, 2 args, RET 0)
//   found: n = count - i - 1 ; if (n != 0) { move n*0x48 bytes from record i+1 to record i (rep movsd/movsb, forward, dst < src) ; move n dwords of the table at this+0x249A+4*i from +4 }
//          --[this+0x96] ; a = [this+0x26AA] ; [this+0x2769] = 1
//          a state machine over the cursors [0x26AA] (a) / [0x26A2] / [0x26A6] / [0x275A]: a < i -> nothing; a > i -> [0x26AA] = a-1; a == i -> decrement [0x26A6] or [0x26A2] (or set [0x26A6] = count-1) and maybe [0x26AA] = a-1
//   end:   if ([this+0x96] == 0) { [this+0x2768] = [this+0x2764] (byte) ; [this+0x26AA] = 0 ; [this+0x26A2] = 0 }
//          return this.vf47()                                           (slot 0xBC/4 = 47, no args, receiver = this; entered with EAX = 0: preload thunk)
//
// The two `rep movs` blocks are written as forward dword loops (volatile): dst < src in both, so they equal a memmove. Callee-EAX: vf47's result is returned and it is entered with EAX = 0.
// Verified in the function lab (tests/lab/CSelectListDraw_RemoveEntry.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; call [edx+0xBC]       (slot 47, no stack args)
__declspec(naked) uint32_t __stdcall CSelectListDraw_RE_V47Eax(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        call dword ptr [edx + 0xBC]
        ret  8
    }
}
inline void CSelectListDraw_RE_MoveDown(uint8_t* dst, const uint8_t* src, uint32_t dwords) {   // rep movsd, forward
    volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(dst);
    const volatile uint32_t* s = reinterpret_cast<const volatile uint32_t*>(src);
    for (uint32_t i = 0; i < dwords; ++i) d[i] = s[i];
}
} // namespace

uint32_t __fastcall CSelectListDraw_RemoveEntry(void* self, void* /*edx*/, void* entry) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    uint32_t idx = 0;
    if (h2::rd<uint32_t>(self, 0x96) != 0) {
        uint8_t* e = base + 0x9A;
        bool found = false;
        for (;;) {
            const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, (uint32_t)(uintptr_t)entry + 4u, (uint32_t)(uintptr_t)e + 4u);
            if (r == 0 && h2::rd<uint32_t>(entry, 0) == h2::rd<uint32_t>(e, 0)) { found = true; break; }
            const uint32_t c2 = h2::rd<uint32_t>(self, 0x96);
            ++idx;
            e += 0x48;
            if (idx == c2) break;
        }
        if (found) {
            const uint32_t n = h2::rd<uint32_t>(self, 0x96) - idx - 1u;
            if (n != 0) {
                uint8_t* const rec = base + idx * 0x48u + 0x96u;
                CSelectListDraw_RE_MoveDown(rec + 4, rec + 0x4C, n * 0x48u / 4u);
                CSelectListDraw_RE_MoveDown(base + idx * 4u + 0x249Au, base + idx * 4u + 0x249Eu, n);
            }
            h2::wr<uint32_t>(self, 0x96, h2::rd<uint32_t>(self, 0x96) - 1u);
            const uint32_t a = h2::rd<uint32_t>(self, 0x26AA);
            h2::wr<uint8_t>(self, 0x2769, 1);
            bool doDec = false;                                   // goto 0x0055B8D4: [0x26AA] = a - 1
            if (a > idx) {
                doDec = true;
            } else if (a == idx) {
                const uint32_t cnt2 = h2::rd<uint32_t>(self, 0x96);
                if (cnt2 != 0 && (int32_t)a > 0) {
                    bool path919 = false;
                    if (a != cnt2) {
                        path919 = true;
                    } else {
                        const int32_t lim = (int32_t)h2::rd<uint32_t>(self, 0x275A);
                        if ((int32_t)cnt2 < lim) {
                            path919 = true;
                        } else {
                            const uint32_t s = h2::rd<uint32_t>(self, 0x26A2);
                            if (s != (uint32_t)(lim - 1)) {
                                path919 = true;
                            } else {
                                const uint32_t d = h2::rd<uint32_t>(self, 0x26A6);
                                if (d != 0) h2::wr<uint32_t>(self, 0x26A6, d - 1u);
                                else h2::wr<uint32_t>(self, 0x26A6, cnt2 - 1u);
                                doDec = true;
                            }
                        }
                    }
                    if (path919) {
                        const uint32_t k = h2::rd<uint32_t>(self, 0x26A2);
                        if (k == 0) doDec = true;
                        else h2::wr<uint32_t>(self, 0x26A2, k - 1u);
                    }
                }
            }
            if (doDec) h2::wr<uint32_t>(self, 0x26AA, a - 1u);
        }
    }
    if (h2::rd<uint32_t>(self, 0x96) == 0) {
        h2::wr<uint8_t>(self, 0x2768, h2::rd<uint8_t>(self, 0x2764));
        h2::wr<uint32_t>(self, 0x26AA, 0u);
        h2::wr<uint32_t>(self, 0x26A2, 0u);
    }
    return CSelectListDraw_RE_V47Eax(self, 0u);
}

} // namespace h2::impl
