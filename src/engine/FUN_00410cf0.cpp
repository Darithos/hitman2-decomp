// FUN_00410cf0 -- 0x00410CF0 -- sysinput.cpp: replace the heap copy of a C string stored at this+8: free the old copy, allocate strlen+1 bytes, store the new block at this+8, copy the string (with its NUL).
//
//   uint32_t __thiscall FUN_00410cf0(void* this, const char* s);   // RET 4 (ECX = this: `mov esi,ecx`); EAX = (new block & 0xFFFFFF00): the copy loop's last `mov al,[ecx]` loads the terminating NUL
//
//   if ([this+8] != 0) 0x004029D0([this+8]);          // __cdecl free, one stack arg (plain RET, caller `add esp,4`); result ignored
//   n = strlen(s) + 1;                                 // `repne scasb` with ECX = -1, then `not ecx`: counts the NUL; s is read AFTER the free
//   p = 0x004DFA10(n);                                 // __cdecl allocator, one stack arg; result ignored by nobody: it is the destination
//   [this+8] = p;
//   do { al = *s++; *p++ = al; } while (al != 0);       // byte copy incl. the NUL; EAX = p_orig with AL = 0 on exit
//   return p_orig & 0xFFFFFF00;
//
// String op `repne scasb` written as a strlen loop; the copy loop is kept as a byte loop (no memcpy: the allocator's block cannot overlap the old string in the lab, and the original is a byte loop).
// Verified in the function lab (tests/lab/FUN_00410cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00410cf0(void* self, void* /*edx*/, const char* s) {
    void* const old = h2::rdp(self, 8);
    if (old != nullptr) h2::callCdecl<uint32_t>(0x004029D0, old);
    uint32_t n = 1;                                   // the NUL counts
    for (const char* q = s; *q != '\0'; ++q) ++n;
    const uint32_t pu = h2::callCdecl<uint32_t>(0x004DFA10, n);
    h2::wr<uint32_t>(self, 8, pu);
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(pu));
    const uint8_t* q = reinterpret_cast<const uint8_t*>(s);
    uint8_t al;
    do {
        al = *q++;
        *d++ = al;
    } while (al != 0);
    return pu & 0xFFFFFF00u;
}

} // namespace h2::impl
