// FUN_005b7c10 -- 0x005B7C10 -- iozip.cpp: stores a copy of the string a1 in a ring of 20 string slots (the slot pointers at this+0xFB7+4*i, current index [this+0x10D3], last-stored index [this+0x10D7]).
//   old = slot[idx];  if (old) { A = *[0x006643CC] (the allocator object: the .rdata dword holds the address 0x006A8C58 of the global that stores it);  A ? A->vf3(old) (+0xC, 1 arg: free) : 0x005A0D12(old) (cdecl, 1 arg) }
//   n = strlen(a1) + 1;   A = *[0x006643CC] (re-read);   p = A ? A->vf1(n) (+4, 1 arg: alloc) : 0x005A0D7B(n & 0x1FFFFFFF) (cdecl, 1 arg);   slot[idx] = p;   copy a1 (with its NUL) to slot[idx] (re-read);
//   idx = idx + 1;  [this+0x10D3] = idx;   if (idx >= 20) [this+0x10D3] = 0;   [this+0x10D7] = [this+0x10D3];   return the new [this+0x10D3]
//
//   uint32_t __thiscall FUN_005b7c10(void* this, const char* a1);   // RET 4
//   EAX: the new index (a full `mov eax,ecx` / `mov eax,[..]`). Packed odd-offset fields. The slot index is assumed < 20 on entry (the original does not check it).
//   Globals: 0x006A8C58 (the allocator object pointer, reached through the .rdata dword 0x006643CC; read twice, as in the original). receiver unknown slots 3 / 1 (the allocator class is not identified). No EDX use across the
//   calls (C++); direct calls through h2::callCdecl. pad: none. The strlen and the copy are written as byte loops.
// Verified in the function lab (tests/lab/FUN_005b7c10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* allocator() { return h2::rdp(h2::gp(0x006643CC), 0); }     // [[0x006643CC]]: the .rdata dword holds the address of the pointer global
}

uint32_t __fastcall FUN_005b7c10(void* self, void* /*edx*/, const char* a1) {
    const uint32_t old = h2::rd<uint32_t>(self, 0xFB7 + 4 * h2::rd<uint32_t>(self, 0x10D3));
    if (old != 0) {
        void* const a = allocator();
        if (a != nullptr) h2::vcall<uint32_t>(a, 3, old);
        else h2::callCdecl<uint32_t>(0x005A0D12, old);
    }
    uint32_t n = 0;
    while (a1[n] != 0) ++n;
    ++n;
    uint32_t p;
    void* const a2 = allocator();
    if (a2 != nullptr) p = h2::vcall<uint32_t>(a2, 1, n);
    else p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    h2::wr<uint32_t>(self, 0xFB7 + 4 * h2::rd<uint32_t>(self, 0x10D3), p);
    char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0xFB7 + 4 * h2::rd<uint32_t>(self, 0x10D3))));
    uint32_t i = 0;
    char ch;
    do { ch = a1[i]; dst[i] = ch; ++i; } while (ch != 0);
    uint32_t idx = h2::rd<uint32_t>(self, 0x10D3) + 1;
    h2::wr<uint32_t>(self, 0x10D3, idx);
    if (static_cast<int32_t>(idx) >= 0x14) {
        h2::wr<uint32_t>(self, 0x10D3, 0u);
        idx = h2::rd<uint32_t>(self, 0x10D3);
    }
    h2::wr<uint32_t>(self, 0x10D7, h2::rd<uint32_t>(self, 0x10D3));
    return idx;
}

} // namespace h2::impl
