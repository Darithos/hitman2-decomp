// FUN_00531390 -- 0x00531390 -- sysmemnew.h (inline header): parse up to FOUR comma-separated fields of the string `s` into the dword array `out`: for each field (chars up to the next ',' or the end of
// the string) the value 0x005312B0(field start, field length) is stored at out[i]; counts the fields whose value is not -1.
//
//   uint32_t __fastcall FUN_00531390(const char* s /*ECX*/, uint32_t* out /*EDX*/);   // TRUE REGISTER CONVENTION: ECX and EDX are both inputs, no stack argument, plain RET; EAX = the count (full EAX)
//
//   count = 0;
//   for (i = 0; i < 4 && *s != 0; ++i) {
//       p = strchr(s, ',');                          // 0x005A0ED0 (_strchr, __cdecl(s, 0x2C), caller cleans 8)
//       if (p == 0) p = s + strlen(s);               // `repne scasb` (strlen) inlined: EDI = s + length
//       v = 0x005312B0(s, p - s);                    // ECX = field start, EDX = field length (a true register-convention callee: RET 0, no stack argument)
//       out[i] = v;  if (v != -1) ++count;
//       s = p;                                       // NOTE: the next field starts AT the comma (p), not after it: the original does not skip the delimiter
//   }
//   return count;
// pad 0x0053139F(1 byte: `nop` alignment filler before the loop, executed once; skipped here). The string scan is strlen written in C++ (the `repne scas` leaves ECX/EDI changes that the original
// overwrites before use). Callers were not inspected; convention from the asm (EDX read at `mov ebp,edx`, ECX at `mov esi,ecx`). Verified in the function lab (tests/lab/FUN_00531390.cpp).
// Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// callee 0x005312B0: ECX = field start, EDX = field length, no stack argument, plain RET.
inline uint32_t FUN_00531390_Field(const char* s, uint32_t len) {
    return reinterpret_cast<uint32_t(__fastcall*)(const char*, uint32_t)>(h2::resolveCall(0x005312B0))(s, len);
}
} // namespace

uint32_t __fastcall FUN_00531390(const char* s, uint32_t* out) {
    uint32_t count = 0u;
    for (uint32_t i = 0u; i < 4u; ++i) {
        if (*s == 0) break;
        const char* p = h2::callCdecl<const char*>(0x005A0ED0, s, 0x2Cu);
        if (p == nullptr) p = s + std::strlen(s);
        const uint32_t v = FUN_00531390_Field(s, static_cast<uint32_t>(p - s));
        out[i] = v;
        if (v != 0xFFFFFFFFu) ++count;
        s = p;
    }
    return count;
}

} // namespace h2::impl
