// FUN_0041b5b0 -- 0x0041B5B0 -- sysmemps2new.cpp method: fills a record `rec` with a heap copy of the file-name part of the path `path`, registers it and returns `rec`.
//
//   uint32_t __thiscall FUN_0041b5b0(void* this, void* rec, const char* path, uint32_t tag);        // RET 0xC; EAX = rec (a1, the pointer argument, in full)
//
//   this->vtable[57]();                                            // ECX = this, no argument (vtable offset 0xE4; receiver class unknown: `receiver unknown slot 57`)
//   p = 0x005A0E90(path, '\\');                                    // strrchr, cdecl (`add esp,8`)
//   name = p ? p + 1 : path;
//   n = strlen(name) + 1;                                          // repne scasb
//   copy = 0x005A0D7B(n);                                          // malloc, cdecl (`add esp,4`)
//   [rec - 0x18] = copy;  copy[0..n) = name[0..n);                 // byte loop copying up to and including the NUL
//   [rec - 0x14] = tag;
//   0x0041ACA0(this /*ECX*/, rec);                                 // thiscall, RET 4
//   this->vtable[56]();                                            // vtable offset 0xE0, receiver class unknown: `receiver unknown slot 56`
//   return rec;
//
// Written in C++ (a loop-free-of-subtleties body): the string ops are plain loops, EAX = `mov eax,ebp` = the rec argument, the results of the vtable calls are not used. Mixed-pop check:
// no push is left unpopped around either virtual call (both have zero pushes), so the per-call wrappers are exact for any receiver the ORIGINAL itself balances on.
// Verified in the function lab (tests/lab/FUN_0041b5b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041b5b0(void* self, void* /*edx*/, void* rec, const char* path, uint32_t tag) {
    h2::vcall<uint32_t>(self, 57);                                                  // vtable 0xE4
    const char* name = h2::callCdecl<const char*>(0x005A0E90, path, 0x5Cu);         // strrchr(path, '\\')
    name = name ? name + 1 : path;
    uint32_t n = 0;                                                                 // strlen(name) + 1 (repne scasb)
    while (name[n] != '\0') ++n;
    ++n;
    char* copy = h2::callCdecl<char*>(0x005A0D7B, n);                               // malloc(n)
    uint8_t* const r = static_cast<uint8_t*>(rec);
    *reinterpret_cast<char**>(r - 0x18) = copy;
    {
        const char* s = name;
        char* d = copy;
        char ch;
        do {
            ch = *s++;
            *d++ = ch;
        } while (ch != '\0');
    }
    *reinterpret_cast<uint32_t*>(r - 0x14) = tag;
    h2::callThis<uint32_t>(0x0041ACA0, self, rec);
    h2::vcall<uint32_t>(self, 56);                                                  // vtable 0xE0
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
}

} // namespace h2::impl
