// FUN_0056fd10 -- 0x0056FD10 -- levelcontrol_if.cpp (called twice from MapActionStrings): splits a string at commas into at most 4 pieces and turns each piece into a value with 0x0056FD70.
// `str` = ECX, `out` = EDX (array of 4 dwords, written one entry per processed piece); returns the number of pieces whose value is not -1.
//
//   uint32_t __fastcall FUN_0056fd10(const char* str /*ECX*/, uint32_t* out /*EDX*/);    // true register convention: ECX and EDX are inputs, no stack argument, plain RET
//   loop (at most 4 rounds, ends early at the string's terminating 0):
//     end = 0x005A0ED0(str, ',')            (__cdecl, 2 stack arguments popped by the caller: a strchr)
//     if (end == 0) end = str + strlen(str)  (the original's `repne scasb`)
//     v = 0x0056FD70(ECX = str, EDX = end - str)      (__thiscall-like with a second register argument, plain RET)
//     out[i] = v ; if (v != -1) ++count ; str = end
//   EAX AT THE RET: the count, written in full (`mov eax,[esp+0x10]`); the callees' EAX never reaches it.
//
// Note: `str = end` leaves str ON the comma (not after it), exactly as the original does: the next round's strchr finds that same comma again. Reproduced as it is.
// pad 0x0056FD1F(1 byte `nop` alignment filler in front of the loop head, executed once): not reproduced by this C++ version (skipped).
// Callee 0x0056FD70 reads ECX and EDX (a register convention: `cmp`/`sub` on both before any write per its dump); its EAX is used as a value only. No globals.
// The string op (`repne scasb`) is a plain strlen loop here. Verified in tests/lab/FUN_0056fd10.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0056fd10(const char* str, uint32_t* out) {
    uint32_t count = 0;
    uintptr_t cur = reinterpret_cast<uintptr_t>(str);
    uint32_t i = 0;
    while (h2::rd<uint8_t>(reinterpret_cast<const void*>(cur), 0) != 0) {
        uintptr_t end = h2::callCdecl<uint32_t>(0x005A0ED0, static_cast<uint32_t>(cur), 0x2Cu);       // 0x005A0ED0(str, ',')
        if (end == 0) {                                                                              // repne scasb: end = str + strlen(str)
            uintptr_t n = 0;
            while (h2::rd<uint8_t>(reinterpret_cast<const void*>(cur), n) != 0) ++n;
            end = cur + n;
        }
        const uint32_t v = reinterpret_cast<uint32_t(__fastcall*)(const void*, uint32_t)>(h2::resolveCall(0x0056FD70))(reinterpret_cast<const void*>(cur), static_cast<uint32_t>(end - cur));
        h2::wr<uint32_t>(out, static_cast<uintptr_t>(i) * 4, v);
        if (v != 0xFFFFFFFFu) ++count;
        ++i;
        cur = end;
        if (static_cast<int32_t>(i) >= 4) break;
    }
    return count;
}

} // namespace h2::impl
