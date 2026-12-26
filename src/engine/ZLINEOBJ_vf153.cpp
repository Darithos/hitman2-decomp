// ZLINEOBJ vtable slot 153 -- 0x004C0890 -- word-wrap the object's text (this->0x128) to the pixel width this->0x12C * font scale and hand the wrapped string to 0x004BB7D0
// (set text). Uses three stack ZString objects of 0x80 bytes (data pointer at +0, inline buffer at +4): 0x005B2900 ctor(), 0x005B2980 ctor(const char*), 0x005B2C70
// operator+=, 0x005B28D0 dtor, 0x005B3060 c_str().
//
//   uint32_t __thiscall ZLINEOBJ_vf153(ZLINEOBJ* this);   // RET (no stack arguments)
//
//   if (!this->0x12C || !(cur = this->0x128)) return 0x004BB7D0(this, (char*)0x006A537C);
//   ZString out;                                                                    // [esp+0x24]
//   x = 0x00422270(g_pSysInterface->0x98); id = 0; x->vf34((char*)0x0068AD68, &id);
//   y = 0x00424330(g_pSysInterface->0x98, id);                                      // the global is read again
//   width = __ftol(y->0x94 (float) * (int)this->0x12C)                                // FLD; FILD; FMUL ST,ST1; call 0x005A145C; FSTP ST0 (in __asm)
//   while (strlen(cur)) {
//     p = cur; rem = width;
//     if (rem >= 0) for (;;) { last = p; c = *p; if (!c) break; if (c == '\n' || c == '\r') { ++p; break; }
//                              rem -= this->vf154(&p); if (rem < 0) break; }        // vf154 advances p and returns the glyph width
//     n = last - cur;
//     if (n <= 0 && cur[n] != '\n' && cur[n] != '\r') { r = out.~ZString(); return r & ~0xFF; }   // `xor al,al`
//     if (this->vf155(cur, n + 1) > width) {                                         // back up to a blank / tab / newline / NUL, at most 0x19 chars
//       for (k = 0, q = cur + n; k < n && *q && *q != '\n' && *q != '\t' && *q != ' '; ++k, --q) if (k + 1 > 0x19) { k = 0x1A; break; }
//       if (k <= 0x19 && k < n) n -= k;
//     }
//     buf = alloc(n + 1) (0x004DFA10); memcpy(buf, cur, n); buf[n] = 0;
//     out += ZString(buf); free(buf) (0x004029D0);
//     if (cur[n] is '\n' '\r' '\t' ' ') { out += ZString((char*)0x00680B74); cur += (cur[n + 1] == '\n') ? n + 2 : n + 1; } else cur += n;
//     if (!cur) break;                                                             // never true for a real pointer (0x004C0B19 is unreachable)
//   }
//   r = 0x004BB7D0(this, out.c_str()); d = out.~ZString(); return (d & ~0xFF) | (r & 0xFF);   // `mov bl,al ... mov al,bl`
//
// EAX AT THE RETs: the full 0x004BB7D0 result on the first exit (that callee begins with `mov eax,fs:[0]`, so it always writes EAX); otherwise the upper 24 bits are the EAX
// the ZString destructor 0x005B28D0 leaves (its first instruction is `mov eax,[ecx]`: the data pointer, or the free call's result), with AL = 0 (no line fits) or the
// low byte of 0x004BB7D0. With an inline buffer the destructor's EAX is a stack address of the caller's frame, which a reimplementation cannot reproduce bit for bit.
// `last` is an uninitialised frame dword ([esp+0x20]) in the original when width < 0 (this->0x12C or the scale negative): that path reads garbage there; here it is `cur`.
// The MSVC 6 exception frame (fs:[0], destructor states) is not reproduced.
// Verified in the function lab (tests/lab/ZLINEOBJ_vf153.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// __ftol(y->0x94 * this->0x12C) as the original's x87 sequence (the product rounds in the live precision before the truncation).
int32_t ScaledWidth(const void* y, const void* self) {
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    int32_t r;
    __asm {
        mov  eax, y
        mov  ecx, self
        fld  dword ptr [eax + 94h]
        fild dword ptr [ecx + 12Ch]
        fmul st, st(1)
        call dword ptr [ftol]
        fstp st(0)
        mov  r, eax
    }
    return r;
}
inline bool IsNl(char c) { return c == '\n' || c == '\r'; }
} // namespace

uint32_t __fastcall ZLINEOBJ_vf153(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x12C) == 0u) return h2::callThis<uint32_t>(0x004BB7D0, self, h2::gaddr(0x006A537C));
    const char* cur = reinterpret_cast<const char*>(rdp(self, 0x128));
    if (cur == nullptr) return h2::callThis<uint32_t>(0x004BB7D0, self, h2::gaddr(0x006A537C));
    alignas(4) uint8_t out[0x80];                              // [esp+0x24]
    alignas(4) uint8_t tmp[0x80];                              // [esp+0xa4]
    alignas(4) uint8_t sep[0x80];                              // [esp+0x124]
    h2::callThis<uint32_t>(0x005B2900, out);
    void* const x = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, rdp(h2::gp(0x006A8C64), 0x98))));
    uint32_t id = 0u;                                          // [esp+0x14]
    h2::vcall<uint32_t>(x, 34, h2::gaddr(0x0068AD68), &id);
    const void* const y = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), id)));
    const int32_t width = ScaledWidth(y, self);
    const char* last = cur;                                    // [esp+0x20] (uninitialised in the original until the first scan)
    for (;;) {
        if (std::strlen(cur) == 0u) break;
        const char* p = cur;                                   // [esp+0x14]
        uint32_t rem = static_cast<uint32_t>(width);
        if (width >= 0) {
            for (;;) {
                const char c = *p;
                last = p;
                if (c == 0) break;
                if (IsNl(c)) { ++p; break; }
                rem -= h2::vcall<uint32_t>(self, 154, &p);
                if (static_cast<int32_t>(rem) < 0) break;
            }
        }
        int32_t n = static_cast<int32_t>(last - cur);
        if (n <= 0 && !IsNl(cur[n])) {
            const uint32_t d = h2::callThis<uint32_t>(0x005B28D0, out);
            return d & 0xFFFFFF00u;
        }
        if (static_cast<int32_t>(h2::vcall<uint32_t>(self, 155, cur, static_cast<uint32_t>(n + 1))) > width) {
            int32_t k = 0;
            const char* q = cur + n;
            for (;;) {
                if (k >= n) break;
                const char c = *q;
                if (c == 0 || c == '\n' || c == '\t' || c == ' ') break;
                ++k;
                --q;
                if (k > 0x19) break;
            }
            if (k <= 0x19 && k < n) n -= k;
        }
        char* const buf = reinterpret_cast<char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x004DFA10, static_cast<uint32_t>(n + 1))));
        std::memcpy(buf, cur, static_cast<size_t>(n));
        buf[n] = 0;
        h2::callThis<uint32_t>(0x005B2980, tmp, buf);
        h2::callThis<uint32_t>(0x005B2C70, out, tmp);
        h2::callThis<uint32_t>(0x005B28D0, tmp);
        h2::callCdecl<uint32_t>(0x004029D0, buf);
        const char c = cur[n];
        if (c == '\n' || c == '\r' || c == '\t' || c == ' ') {
            h2::callThis<uint32_t>(0x005B2980, sep, h2::gaddr(0x00680B74));
            h2::callThis<uint32_t>(0x005B2C70, out, sep);
            h2::callThis<uint32_t>(0x005B28D0, sep);
            cur = (cur[n + 1] == '\n') ? cur + n + 2 : cur + n + 1;
        } else {
            cur = cur + n;
        }
        if (cur == nullptr) break;
    }
    const uint32_t cs = h2::callThis<uint32_t>(0x005B3060, out);
    const uint32_t r = h2::callThis<uint32_t>(0x004BB7D0, self, cs);
    const uint32_t d = h2::callThis<uint32_t>(0x005B28D0, out);
    return (d & 0xFFFFFF00u) | (r & 0xFFu);
}

} // namespace h2::impl
