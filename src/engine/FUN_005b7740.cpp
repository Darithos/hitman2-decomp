// FUN_005b7740 -- 0x005B7740 -- iozip.cpp: sets the search name of a zip file list and returns the first table entry whose name starts with it.
//   old = [this+0xC];  if (old) { A = *[0x006643CC] (the allocator object: the .rdata dword holds the address 0x006A8C58 of the pointer global);  A ? A->vf3(old) (+0xC, 1 arg) : 0x005A0D12(old) (cdecl, 1 arg);  [this+0xC] = 0 }
//   if (a1 == 0) return 0;
//   n = strlen(a1) + 1;  A = *[0x006643CC] (re-read);   p = A ? A->vf1(n) (+4, 1 arg) : 0x005A0D7B(n & 0x1FFFFFFF) (cdecl, 1 arg);   [this+0xC] = p;   copy a1 (with its NUL) to p;
//   if ([this+8] != 0) { [this+0x10] = 0;  do { e = ([this+4])[[this+0x10]];  s = [this+0xC];  if (0x006191A0(s, e, strlen(s)) == 0) return e;       // cdecl, 3 args (`add esp,0xC`): 0 = prefix equal
//                                           ++[this+0x10] } while ((uint32)[this+0x10] < [this+8]) }   // both re-read after the call;  (the index [this+0x10] is also zeroed when [this+8] == 0: `mov [esi+0x10],ebx` precedes the `jbe`)
//   return 0
//
//   uint32_t __thiscall FUN_005b7740(void* this, const char* a1);   // RET 4
//   EAX: the table entry pointer (`mov eax,ebx`) or 0: full writes. receiver unknown slots 3 / 1 (the allocator class is not identified). Globals: 0x006A8C58 via the .rdata dword 0x006643CC (read twice).
//   Direct calls through h2::callCdecl (EDX not live). pad: none. strlen / copy written as byte loops.
// Verified in the function lab (tests/lab/FUN_005b7740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* allocator() { return h2::rdp(h2::gp(0x006643CC), 0); }
}

uint32_t __fastcall FUN_005b7740(void* self, void* /*edx*/, const char* a1) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x0C);
    if (old != 0) {
        void* const a = allocator();
        if (a != nullptr) h2::vcall<uint32_t>(a, 3, old);
        else h2::callCdecl<uint32_t>(0x005A0D12, old);
        h2::wr<uint32_t>(self, 0x0C, 0u);
    }
    if (a1 == nullptr) return 0u;
    uint32_t n = 0;
    while (a1[n] != 0) ++n;
    ++n;
    uint32_t p;
    void* const a2 = allocator();
    if (a2 != nullptr) p = h2::vcall<uint32_t>(a2, 1, n);
    else p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    h2::wr<uint32_t>(self, 0x0C, p);
    char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(p));
    uint32_t i = 0;
    char ch;
    do { ch = a1[i]; dst[i] = ch; ++i; } while (ch != 0);
    const uint32_t cnt0 = h2::rd<uint32_t>(self, 0x08);
    h2::wr<uint32_t>(self, 0x10, 0u);
    if (cnt0 == 0) return 0u;
    for (;;) {
        const uint32_t idx = h2::rd<uint32_t>(self, 0x10);
        const uint32_t e = h2::rd<uint32_t>(h2::rdp(self, 0x04), 4 * idx);
        const char* const s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x0C)));
        uint32_t len = 0;
        while (s[len] != 0) ++len;
        if (h2::callCdecl<uint32_t>(0x006191A0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)), e, len) == 0) return e;
        const uint32_t next = h2::rd<uint32_t>(self, 0x10) + 1;
        const uint32_t cnt = h2::rd<uint32_t>(self, 0x08);
        h2::wr<uint32_t>(self, 0x10, next);
        if (!(next < cnt)) return 0u;
    }
}

} // namespace h2::impl
