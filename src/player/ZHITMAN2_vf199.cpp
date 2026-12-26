// ZHITMAN2 vtable slot 199 -- 0x00521090 -- reset a byte flag for three special action names, then forward to ZPlayer_vf199 (0x0045C2F0).
//
//   uint32_t __thiscall ZHITMAN2_vf199(ZHITMAN2* this, const char* name, uint32_t arg2);       // RET 8; EAX: see below
//
// if (this->0x440 & 0x40000) return <caller's EAX on entry>;      // bare `RET 8`, EAX never written -> entryEax
// if (the first 9 bytes of name == "Stabbing\0" || the first 11 == "Cut_Throat\0" || the first 17 == "Place_Bomb_Under\0")   // REPE CMPSB against the .data strings
//     this->0x1174 = 0;                                           // byte store
// return 0x0045C2F0(this, name, arg2);                            // tail `jmp` (direct, not a computed jump): __thiscall, 2 stack args, RET 8
// Callee-EAX: 0x0045C2F0 begins with `mov eax,[esp+8]` and writes EAX on every path (returns arg2 or the result of its virtual call), so a plain call keeps the result.
// Globals: only the ADDRESSES 0x68FCEC / 0x68FCCC / 0x68F9FC of three string constants (compared bytewise; the compare stops at the first differing byte like REPE CMPSB).
// Verified in the function lab (tests/lab/ZHITMAN2_vf199.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// REPE CMPSB of `n` bytes: equal when all n bytes match (never reads past the first difference).
bool ZHITMAN2_vf199_eq(uintptr_t constAddr, const uint8_t* s, unsigned n) {
    const uint8_t* p = static_cast<const uint8_t*>(h2::gaddr(constAddr));
    for (unsigned i = 0; i < n; ++i)
        if (p[i] != s[i]) return false;
    return true;
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf199(void* self, uint32_t entryEax, const char* name, uint32_t arg2) {
    if (h2::rd<uint32_t>(self, 0x440) & 0x40000u) return entryEax;
    const uint8_t* s = reinterpret_cast<const uint8_t*>(name);
    if (ZHITMAN2_vf199_eq(0x0068FCEC, s, 9) || ZHITMAN2_vf199_eq(0x0068FCCC, s, 11) || ZHITMAN2_vf199_eq(0x0068F9FC, s, 17))
        h2::wr<uint8_t>(self, 0x1174, 0);
    return h2::callThis<uint32_t>(0x0045C2F0, self, name, arg2);
}

} // namespace h2::impl
