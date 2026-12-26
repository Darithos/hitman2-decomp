// FUN_00403340 -- 0x00403340 -- startup.cpp: retry loop around a runtime-resolved 9-argument call (function pointer in the .bss global 0x006A5400) that fills a 0x74-byte descriptor.
//
//   uint32_t __fastcall FUN_00403340(void* ecx_in, void* edx_in, uint32_t a1);   // true register convention: ECX = ecx_in (`mov ebp,ecx`) and EDX = edx_in (`mov ebx,edx`) are INPUTS; one stack argument, RET 4
//
//   0x00402A40(0x00680C48)  [cdecl, 1 argument]; 0x00402A50()  [plain RET, no ECX, no arguments];
//   S[29 dwords] = 0; S[0] = [edx_in+0xB8]; S[2] = 3; S[6] = [edx_in+0xB4]; S[8] = 3;         // the 0x74-byte local at esp+0x10 (rep stosd 0x1D dwords)
//   prev = 0; n = a1;
//   while (n != 0) {
//       --n;
//       ok = ([0x006A5400])(0x14C, [0x006A584C], ecx_in, &S, edx_in, [0x0063B050], [0x006A5408], [0x006A5414], 0);   // __stdcall, 9 arguments (no cleanup after the call)
//       if (!ok) break;
//       0x00402F30(ecx = S[0]);                                  // plain-RET __thiscall, no arguments
//       if (prev == S[0]) { 0x00402A40(0x00680C34); break; }
//       prev = S[0];
//       if (n == 0) break;
//   }
//   0x00402C70();  return 1;                                      // EAX = 1 (full)
//
// Written as C++ (loop, early exits). Convention note: ECX and EDX are both read before being written, the caller (not checked: no direct caller found) must supply both. EAX = 1 on every path.
// The IAT dword 0x0063B050 is read as a VALUE and passed on. Globals 0x006A5400 (function pointer), 0x006A5408, 0x006A5414, 0x006A584C are read each iteration (re-read after the call, like the original).
// R2: S has the full 0x74 bytes of the original's local. EDX is not read after any call and no direct callee reads EDX on entry (edxall.py).
// Verified in the function lab (tests/lab/FUN_00403340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00403340(void* ecx_in, void* edx_in, uint32_t a1) {
    typedef uint32_t(__stdcall * Fn9)(uint32_t, uint32_t, uint32_t, uint32_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    uint32_t S[0x1D];
    h2::callCdecl<uint32_t>(0x00402A40, 0x00680C48u);
    h2::callCdecl<uint32_t>(0x00402A50);
    for (int k = 0; k < 0x1D; ++k) S[k] = 0;
    S[0] = h2::rd<uint32_t>(edx_in, 0xB8);
    const uint32_t b4 = h2::rd<uint32_t>(edx_in, 0xB4);
    S[2] = 3;
    S[6] = b4;
    S[8] = 3;
    uint32_t prev = 0;
    uint32_t n = a1;
    if (n != 0) {
        for (;;) {
            const uint32_t g14 = h2::g<uint32_t>(0x006A5414);
            const uint32_t g08 = h2::g<uint32_t>(0x006A5408);
            const uint32_t iat = h2::g<uint32_t>(0x0063B050);
            const uint32_t g4c = h2::g<uint32_t>(0x006A584C);
            --n;
            const Fn9 fn = reinterpret_cast<Fn9>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006A5400)));
            const uint32_t ok = fn(0x14Cu, g4c, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ecx_in)), S,
                                   static_cast<uint32_t>(reinterpret_cast<uintptr_t>(edx_in)), iat, g08, g14, 0u);
            if (ok == 0) break;
            h2::callThis<uint32_t>(0x00402F30, reinterpret_cast<const void*>(static_cast<uintptr_t>(S[0])));
            const uint32_t cur = S[0];
            if (prev == cur) {
                h2::callCdecl<uint32_t>(0x00402A40, 0x00680C34u);
                break;
            }
            prev = cur;
            if (n == 0) break;
        }
    }
    h2::callCdecl<uint32_t>(0x00402C70);
    return 1u;
}

} // namespace h2::impl
