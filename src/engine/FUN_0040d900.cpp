// FUN_0040d900 -- 0x0040D900 -- actions.cpp: checks a file name a1 against the extension patterns of the object list [this+8] and strips the system's base directory prefix.
//
//   const char* __thiscall FUN_0040d900(void* this, const char* a1);   // RET 4; the hook stub needs nothing from EDX (not read), ECX = this
//
//   it = [this+8]
//   if (it) {
//       ext = strrchr(a1, '.')  [0x005A0E90, cdecl (s, c)] ; if (!ext) return 0
//       if ([this+8]) {                                       (re-read after the call; null skips the whole check)
//           it->vf18(&cur)                                    (slot 18 = +0x48, 1 stack arg RET 4: resets the cursor; cur is a 0xC-byte frame local, never initialised by us)
//           s = [this+8]->vf20(&cur)                          (slot 20 = +0x50, RET 4: next pattern string; cur[0] != 0 = the cursor is still valid)
//           while (cur[0] != 0) {
//               ok = strchr(s, '*')  [0x005A0ED0 cdecl]  ? 0x005B2020(ECX = a1, EDX = s)   (register convention: wildcard match, ECX and EDX are inputs, plain RET)
//                                                        : 0x00619070(ext, s)             (cdecl 2 args, case-insensitive compare)
//               if (!ok) return 0
//               s = [this+8]->vf20(&cur)                      ([this+8] re-read, no null test)
//           }
//       }
//   }
//   pre = 0x005B3060(g_pSysInterface + 0x120)  (thiscall: returns the dword [ecx], the base directory string)
//   if (pre && *pre) { n = strlen(pre) ; if (n <= strlen(a1) && 0x00619100(pre, a1, n) == 0) { c = a1[n] ; a1 += n ; if (c == '\\') a1++ } }
//   return a1
//
// EAX AT THE RET: every path writes all of EAX: `xor eax,eax` (0) or `mov eax,ebx` (the possibly advanced a1 pointer).
// Slots 18 / 20: receiver unknown (the object at [this+8]); both pop 1 argument (the frame address is reused as [esp+0x10] after the calls, so the original only balances with RET 4 callees).
// EDX LIVE: 0x005B2020 reads EDX on entry (EDX = the pattern string s, ECX = a1): called through a __fastcall pointer with (a1, s); no other callee reads EDX; the original reloads EDX after every other call.
// pad 0x0040D95D (3 bytes `lea ecx,[ecx]`, alignment filler before the loop label) is not reproduced (skipped; it is executed once on the way into the loop).
// Frame: the original reserves 0xC bytes (esp+0x10..0x1B) for the cursor; cur[3] has the same room (R2).
// strlen is the original's `repne scasb` loop (direction flag clear). No globals except the pointer g_pSysInterface (0x006A8C64), read after the loop.
// Verified in the function lab (tests/lab/FUN_0040d900.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_0040d900_strlen(const char* s) {
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    return n;
}
inline uint32_t FUN_0040d900_wildcard(const char* ecx, const char* edx) {            // 0x005B2020: ECX = name, EDX = pattern (true register convention), plain RET
    return reinterpret_cast<uint32_t(__fastcall*)(const char*, const char*)>(h2::resolveCall(0x005B2020))(ecx, edx);
}
} // namespace

uint32_t __fastcall FUN_0040d900(void* self, void* /*edx*/, const char* a1) {
    const char* result = a1;
    if (h2::rdp(self, 8) != nullptr) {
        const uint32_t ext = h2::callCdecl<uint32_t>(0x005A0E90, a1, 0x2E);
        if (ext == 0) return 0u;
        if (h2::rdp(self, 8) != nullptr) {
            uint32_t cur[3];
            h2::vcall<uint32_t>(h2::rdp(self, 8), 18, cur);
            uint32_t s = h2::vcall<uint32_t>(h2::rdp(self, 8), 20, cur);
            while (cur[0] != 0) {
                const char* const sp = reinterpret_cast<const char*>(static_cast<uintptr_t>(s));
                uint32_t ok;
                if (h2::callCdecl<uint32_t>(0x005A0ED0, sp, 0x2A) != 0) ok = FUN_0040d900_wildcard(a1, sp);
                else ok = h2::callCdecl<uint32_t>(0x00619070, ext, s);
                if (ok == 0) return 0u;
                s = h2::vcall<uint32_t>(h2::rdp(self, 8), 20, cur);
            }
        }
    }
    void* const sys = h2::gp(0x006A8C64);
    const char* const pre = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B3060, static_cast<const uint8_t*>(sys) + 0x120)));
    if (pre != nullptr && *pre != 0) {
        const uint32_t n = FUN_0040d900_strlen(pre);
        if (n <= FUN_0040d900_strlen(result)) {
            if (h2::callCdecl<uint32_t>(0x00619100, pre, result, n) == 0) {
                const uint8_t c = static_cast<uint8_t>(result[n]);
                result += n;
                if (c == 0x5C) ++result;
            }
        }
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(result));
}

} // namespace h2::impl
