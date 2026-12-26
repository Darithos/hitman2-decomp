// FUN_005d5c80 -- 0x005D5C80 -- scriptdll.cpp: fill a 10000-byte stack buffer through the function pointer stored at 0x00664438 (called __thiscall on the object pointer at the
// UNALIGNED field [this+0x15], one stack argument = the buffer, the callee pops it), then assign that C string to the byte-string object `str` {+0 begin, +4 end, +8 capacity end}.
//
//   uint32_t __thiscall FUN_005d5c80(void* this, String* str);   // RET 4; ECX = this (read first: `mov ecx,[ecx+0x15]`)
//
//   char buf[10000];  ([0x00664438])(ecx = [this+0x15], buf);
//   s = buf; len = strlen(s) (repne scasb); send = s + len; size = end - begin;
//   if (len <= size) { rep movs len bytes s -> begin; ne = [str] + len; oe = [str+4];
//                      if (ne == oe) return len;
//                      0x005A1EF0(ne, oe, 1) (memmove of the NUL, __cdecl); [str+4] += ne - oe; return [str+4]; }
//   rep movs size bytes s -> begin; sz = [str+4] - [str]; p = s + sz; if (p == send) return sz;
//   rem = send - p;
//   if (sz + rem <= [str+8] - [str] - 1) {                     // room: append in place
//       0x005A1EF0([str+4] + 1, p + 1, send - (p + 1)); ((char*)[str+4])[rem] = 0; *(char*)[str+4] = *p; [str+4] += rem; return [str+4]; }
//   newcap = max(sz, rem) + sz + 1; nb = 0x005D6320(newcap) (allocation, RET 4, ECX = str);
//   d = 0x005D67F0(ecx = [str], edx = [str+4], nb) (copy of the old bytes: TRUE register inputs ECX / EDX + 1 stack arg, RET 4, returns the end);
//   0x005A1EF0(d, p, rem); d += rem; *d = 0;
//   if ([str]) 0x005D6340([str], [str+8] - [str]) (free, RET 8, ECX = str);
//   [str+4] = d; [str] = nb; [str+8] = nb + newcap; return nb + newcap;
//
// EAX = the last value the original computed in EAX on each path (shown above), in full. Written as C++ (the same inlined std::string::assign(const char*) as the verified
// FUN_005e5ae0 / FUN_005df630). The buffer is 10000 bytes, the room the original's frame gives it (`mov eax,0x271C ; call _chkstk`: 0x271C bytes = 3 locals + the buffer at
// [esp+0x1C]; the CRT stack probe 0x005A1750 is MSVC's own __chkstk here). The pointer at 0x00664438 (.bss, filled at run time) is read through h2::g; it is called as __thiscall
// with one stack argument (the original does not pop it after the call: the callee does, `mov ebx,[esp+0x2730]` reads the argument at the callee-popped depth). Its result is unused.
// The two `rep movsd ; rep movsb` copies use __movsd / __movsb (forward order). 0x005D67F0 reads ECX and EDX as inputs: called as __fastcall through h2::resolveCall.
// Verified in the function lab (tests/lab/FUN_005d5c80.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5c80(void* self, void* /*edx*/, void* str) {
    typedef uint32_t(__fastcall * CopyFn)(uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__fastcall * FillFn)(uint32_t, uint32_t, char*);
    auto P = [](uint32_t v) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v)); };
    auto movs = [](uint32_t dst, uint32_t src, uint32_t n) {
        __movsd(reinterpret_cast<unsigned long*>(static_cast<uintptr_t>(dst)), reinterpret_cast<const unsigned long*>(static_cast<uintptr_t>(src)), n >> 2);
        __movsb(reinterpret_cast<unsigned char*>(static_cast<uintptr_t>(dst + (n & ~3u))), reinterpret_cast<const unsigned char*>(static_cast<uintptr_t>(src + (n & ~3u))), n & 3u);
    };
    char buf[10000];
    const uint32_t obj = h2::rd<uint32_t>(self, 0x15);
    reinterpret_cast<FillFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x00664438)))(obj, 0, buf);
    const uint32_t src = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
    uint32_t len = 0;
    while (reinterpret_cast<volatile const char*>(buf)[len] != 0) ++len;
    const uint32_t send = src + len;
    const uint32_t begin = h2::rd<uint32_t>(str, 0);
    const uint32_t size = h2::rd<uint32_t>(str, 4) - begin;
    if (len <= size) {
        movs(begin, src, len);
        const uint32_t ne = h2::rd<uint32_t>(str, 0) + len;
        const uint32_t oe = h2::rd<uint32_t>(str, 4);
        if (ne == oe) return len;
        h2::callCdecl<void>(0x005A1EF0, ne, oe, 1u);
        const uint32_t e = h2::rd<uint32_t>(str, 4) + (ne - oe);
        h2::wr<uint32_t>(str, 4, e);
        return e;
    }
    movs(begin, src, size);
    const uint32_t e = h2::rd<uint32_t>(str, 4);
    const uint32_t b = h2::rd<uint32_t>(str, 0);
    const uint32_t sz = e - b;
    const uint32_t p = sz + src;
    if (p == send) return sz;
    const uint32_t room = h2::rd<uint32_t>(str, 8) - b - 1;
    const uint32_t rem = send - p;
    if (rem + sz <= room) {
        const uint32_t p1 = p + 1;
        h2::callCdecl<void>(0x005A1EF0, h2::rd<uint32_t>(str, 4) + 1, p1, send - p1);
        P(h2::rd<uint32_t>(str, 4))[rem] = 0;
        *P(h2::rd<uint32_t>(str, 4)) = *P(p);
        const uint32_t ne = h2::rd<uint32_t>(str, 4) + rem;
        h2::wr<uint32_t>(str, 4, ne);
        return ne;
    }
    const uint32_t m = (sz < rem) ? rem : sz;
    const uint32_t newcap = m + sz + 1;
    const uint32_t nb = h2::callThis<uint32_t>(0x005D6320, str, newcap);
    const uint32_t oend = h2::rd<uint32_t>(str, 4);
    const uint32_t obeg = h2::rd<uint32_t>(str, 0);
    uint32_t d = reinterpret_cast<CopyFn>(h2::resolveCall(0x005D67F0))(obeg, oend, nb);
    h2::callCdecl<void>(0x005A1EF0, d, p, rem);
    d += send - p;
    *P(d) = 0;
    const uint32_t ob = h2::rd<uint32_t>(str, 0);
    if (ob != 0) h2::callThis<void>(0x005D6340, str, ob, h2::rd<uint32_t>(str, 8) - ob);
    h2::wr<uint32_t>(str, 4, d);
    h2::wr<uint32_t>(str, 0, nb);
    h2::wr<uint32_t>(str, 8, nb + newcap);
    return nb + newcap;
}

} // namespace h2::impl
