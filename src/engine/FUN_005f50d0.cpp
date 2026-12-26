// FUN_005f50d0 -- 0x005F50D0 -- look a key up in a packed table of NUL-terminated strings, each followed by a 4-byte value, and return that value (sound.cpp).
//
//   uint32_t __fastcall FUN_005f50d0(const char* key /*ECX*/, const uint8_t* table /*EDX*/, int limit /*stack*/);   // true register convention: ECX and EDX are inputs; RET 4 pops `limit`
//
//   if (limit <= 0) return 0xFFFFFFFF;                   // signed `jle`
//   off = 0;
//   do {
//       s = table + off;  len = strlen(s);               // `repne scasb`
//       if (strcmp-like(key, s) == 0)                    // call 0x00619070(key, s): __cdecl, 2 arguments (`add esp,8`), full EAX tested
//           return *(uint32_t*)(table + off + len + 1);  // the 4 bytes after the terminator
//       off += len + 1 + 4;
//   } while (off < limit);                               // signed `jl`
//   return 0xFFFFFFFF;                                   // `or eax,-1`
//
// Callers: none by direct call found in the dump (assignment says register inputs EDX/ECX). EAX is fully written on every path (the compared dword or -1). Direct callee 0x00619070 is
// __cdecl (`add esp,8` at the call site; the callee reads no ECX). Verified in the function lab (tests/lab/FUN_005f50d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f50d0(const char* key, const uint8_t* table, int limit) {
    if (limit <= 0) return 0xFFFFFFFFu;
    int off = 0;
    do {
        const uint8_t* s = table + off;
        uint32_t len = 0u;
        while (s[len] != 0) ++len;                       // repne scasb: the terminator is part of the scan
        const int span = static_cast<int>(len) + 1;
        if (h2::callCdecl<uint32_t>(0x00619070, key, reinterpret_cast<const char*>(s)) == 0u)
            return h2::rd<uint32_t>(table, static_cast<uintptr_t>(off + span));
        off += span + 4;
    } while (off < limit);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
