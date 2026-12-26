// FUN_005312b0 -- 0x005312B0 -- sysmemnew.h (inline): look a name up in the system interface's two-level name table and return its id.
//
//   uint32_t __fastcall FUN_005312b0(void* name /*ECX*/, uint32_t len /*EDX*/);    // TRUE REGISTER CONVENTION (ECX and EDX both read before written: `mov ebx,edx`, `mov [esp+0x18],ecx`), no stack argument, plain RET
//
//   if (len == 0) len = strlen(name) + 1;                     // `repne scasb` over the name (ECX = name)
//   T = [[g_pSysInterface] + 0x1708];                          // table of 16-byte records: +0 = first id of the record, +8 = pointer to an array of 12-byte entries {char* name, ...}; the record
//   if ([T+8] == 0) return -1;                                 //  list ends at the first record whose +8 is 0
//   for (rec = 0, k = 0; ; ++rec, k += 0x10) {
//       arr = [T + k + 8];  j = 0;
//       if ([arr] != 0) for (e = arr; ; e += 12, ++j) {         // the array ends when the NEXT entry's name pointer is 0
//           s = [e]; if (strlen(s) == len && 0x00619100(s, name, len) == 0) return ([[g]+0x1708 + rec*16] + j) | 0x420000;   // __cdecl, 3 arguments (plain RET, the caller pops 0xC)
//           if ([e + 12] == 0) break;
//       }
//       T = [[g] + 0x1708];  if ([T + k + 0x18] == 0) return -1;    // g_pSysInterface re-read (the original re-reads it after the inner loop)
//   }
// (len compares with the table string's length: when the caller passes 0 the compared value is strlen(name)+1, exactly as the original computes it.)
//
// Written as C++ (loops; the `repne scasb` of the original is a strlen byte loop with the same reads). Globals: 0x006A8C64 (g_pSysInterface, unchecked pointer) read at entry of the table walk,
// after each inner loop and again at the found path. EAX = full -1 or the id. Direct callee 0x00619100: plain-RET cdecl, 3 arguments (name, str, len), result tested only.
// EDX is not read after any call (it is a loop-carried value in a local) and the callee does not read EDX on entry (edxall.py).
// Verified in the function lab (tests/lab/FUN_005312b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_005312b0_strlen(const uint8_t* s) { uint32_t n = 0; while (s[n] != 0) ++n; return n; }
}

uint32_t __fastcall FUN_005312b0(void* name, uint32_t len) {
    const uint8_t* const str = static_cast<const uint8_t*>(name);
    uint32_t rec = 0;
    if (len == 0) len = FUN_005312b0_strlen(str) + 1;
    void* T = h2::rdp(h2::gp(0x006A8C64), 0x1708);
    if (h2::rd<uint32_t>(T, 8) == 0) return 0xFFFFFFFFu;
    uint32_t k = 0;
    for (;;) {
        void* const arr = h2::rdp(T, k + 8);
        uint32_t j = 0;
        if (h2::rd<uint32_t>(arr, 0) != 0) {
            void* e = arr;
            for (;;) {
                const uint8_t* const s = static_cast<const uint8_t*>(h2::rdp(e, 0));
                if (FUN_005312b0_strlen(s) == len) {
                    if (h2::callCdecl<uint32_t>(0x00619100, s, str, len) == 0) {
                        void* const T2 = h2::rdp(h2::gp(0x006A8C64), 0x1708);
                        return (h2::rd<uint32_t>(T2, rec * 16) + j) | 0x420000u;
                    }
                }
                const uint32_t next = h2::rd<uint32_t>(e, 0xC);
                e = static_cast<uint8_t*>(e) + 0xC;
                ++j;
                if (next == 0) break;
            }
        }
        T = h2::rdp(h2::gp(0x006A8C64), 0x1708);
        const uint32_t more = h2::rd<uint32_t>(T, k + 0x18);
        ++rec;
        k += 0x10;
        if (more == 0) break;
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
