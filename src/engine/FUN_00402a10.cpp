// FUN_00402a10 -- 0x00402A10 -- find the last path separator of a string: scan back from the last character for '\\' (0x5C), '/' (0x2F) or ':' (0x3A); returns a pointer to it, or s - 1 when there is none.
//
//   const char* __fastcall(ish) FUN_00402a10(const char* s);        // the string arrives in ECX (read first), plain RET, no stack argument; EAX = the pointer (all of EAX: `lea eax,[ecx+edx-1]` / `dec eax`)
//
//   len = strlen(s) (`repne scasb`);  p = s + len - 1;
//   if (p < s) return p;                                            // unsigned compare: the empty string returns s - 1 without reading
//   do { c = *p; if (c == '\\' || c == '/' || c == ':') return p; --p; } while (p >= s);   // unsigned compare
//   return p;                                                       // s - 1
// Verified in the function lab (tests/lab/FUN_00402a10.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00402a10(const void* self, void* /*edx*/) {
    const uint8_t* const s = static_cast<const uint8_t*>(self);
    uintptr_t len = 0;
    while (s[len] != 0) ++len;
    const uint8_t* p = s + len - 1;
    if (p < s) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    do {
        const uint8_t c = *p;
        if (c == 0x5Cu || c == 0x2Fu || c == 0x3Au) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
        --p;
    } while (p >= s);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
