// Resource_SetKey -- 0x0042A710 -- locale.cpp: store a resource path in two 256-byte buffers of the object, with repeated '/' collapsed to one, and append the extension string at 0x00684AE8
// (".wav") to the second buffer.
//
//   uint32_t __thiscall Resource_SetKey(void* this, const char* path);   // RET 4; ECX read (`mov edi,ecx`); EAX = 0x00684AE8 + strlen(ext) + 1 (the source pointer after the copy loop `inc eax ; test cl,cl`)
//
//   skip the leading '/' characters of `path` (index a = first non-'/', only when path[0] == '/');
//   for (s = 0; ; ++s) {                                       // body at 0x0042A730
//       c = path[a];
//       if (c == '/') { this[4+s] = this[0x104+s] = '/' ; if (path[a+1] == '/') { do ++a; while (path[a+1] == '/'); } }    // a ends on the last slash of the run
//       else          { this[0x104+s] = c ; this[4+s] = c ; }
//       c = path[++a] ; if (c == 0) break; }                   // note: the NUL is tested one character AFTER the stored one (a path that ends in '/' or is empty reads one byte past the NUL)
//   strcpy(this + 0x104 + s, (const char*)0x00684AE8) ;        // the NUL included; the first buffer (this+4) is NOT terminated here
//
// The original has two alignment fillers inside the size (pad 0042A72E(2 bytes, skipped) and 0042A779(7 bytes, skipped)). The extension string is read from the image (0x00684AE8, .data, an `address-of` in
// the globals scan, never written by the function).
// Verified in the function lab (tests/lab/Resource_SetKey.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall Resource_SetKey(void* self, void* /*edx*/, const uint8_t* path) {
    uint8_t* const d = static_cast<uint8_t*>(self);
    uint32_t a = 0;
    uint32_t s = 0;
    uint8_t c = path[0];
    if (c == '/') {
        do { c = path[a + 1]; ++a; } while (c == '/');
    }
    for (;;) {
        c = path[a];
        if (c == '/') {
            d[4 + s] = '/';
            d[0x104 + s] = '/';
            if (path[a + 1] == '/') {
                do { c = path[a + 2]; ++a; } while (c == '/');
            }
        } else {
            d[0x104 + s] = c;
            d[4 + s] = c;
        }
        c = path[a + 1];
        ++a;
        ++s;
        if (c == 0) break;
    }
    const uint8_t* src = static_cast<const uint8_t*>(h2::gaddr(0x00684AE8));
    uint8_t* dst = d + 0x104 + s;
    uint8_t ch;
    do {
        ch = *src;
        *dst = ch;
        ++src;
        ++dst;
    } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
}

} // namespace h2::impl
