// ZLNKOBJ vtable slot 174 -- 0x0047C9F0 -- copy a string into a 1000-byte stack buffer, cut it at the first '#', then call this.vf9() and return its result with AL cleared.
//
//   uint32_t __thiscall ZLNKOBJ_vf174(ZLNKOBJ* this, const char* name, uint32_t unused);   // RET 8 (two stack arguments; the second is never read)
//
// char buf[1000];  strcpy(buf, name);  char* p = strchr(buf, '#');  if (p) *p = 0;             // strchr = the CRT's 0x005A0ED0 (cdecl); the copy is unbounded, as in the original
// r = this.vf9();  return r & 0xFFFFFF00;                                                   // `xor al,al` after the call: bits 8..31 of vf9's EAX survive, AL = 0
// The buffer is dead after the cut (nothing reads it), but the strchr call and its arguments are observable and are reproduced. Verified in tests/lab/ZLNKOBJ_vf174.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf174(void* self, void* /*edx*/, const char* name, uint32_t /*unused*/) {
    char buf[1000];                                         // sub esp,0x3E8
    const char* s = name;
    char* d = buf;
    char ch;
    do {                                                    // byte copy including the terminating NUL
        ch = *s++;
        *d++ = ch;
    } while (ch != '\0');
    char* const hash = h2::callCdecl<char*>(0x005A0ED0, static_cast<char*>(buf), 0x23);
    if (hash != nullptr) *hash = '\0';
    const uint32_t r = h2::vcall<uint32_t>(self, 9);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
