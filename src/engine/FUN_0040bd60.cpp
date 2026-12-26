// FUN_0040bd60 -- 0x0040BD60 -- actions.cpp: per-frame update of five input-axis "edge" trackers (a counter-like object g = [0x006A589C], its sub-object s = [g+4] holds five state bytes at +0x3BC).
//
//   uint32_t __thiscall FUN_0040bd60(void);       // plain RET, no stack argument, ECX not read (the hook stub passes ECX through; unused)
//
//   g = [0x006A589C] ; if (!g) return;                       (EAX untouched: the caller's EAX, entryEax)
//   if ([0x00683454] == 1) {                                  (first call after start-up: just latch the values)
//       for i in 0..4: [0x006A5874 + 4*i] = byte s[0x3BC + i] ; [0x00683454] = 0 ; return (EAX = 5)
//   }
//   for i in 0..4:
//       b = byte s[0x3BC+i] ; [0x006A5860+4*i] = 0
//       if (byte [0x006A5888+i] == 0) { if ((int)(b - [0x006A5874+4*i]) > (int)byte [0x0068344C+i]) { [0x006A5888+i] = 1 ; [0x006A5860+4*i] = 1 ; [0x006A5894+i] = byte s[0x3BC+i] } }
//       else if (byte s[0x3BC+i] < byte [0x006A5894+i]) { [0x006A5888+i] = 0 ; [0x006A5860+4*i] = 0xFFFFFFFF }      (unsigned byte compare)
//       [0x006A5874+4*i] = byte s[0x3BC+i]
//   return (EAX = 5 after the loop)
//
// EAX AT THE RET: the caller's EAX when g is null (nothing writes EAX), else the loop counter 5. entryEax = the hook stub's copy of the caller's EAX.
// [g+4] is re-read from memory at every use (the original does), and every table byte / dword is accessed with the original's width.
// pad 0x0040BD7C (4 bytes `lea esp,[esp]`, alignment filler before the first loop label) is not reproduced (skipped).
// EDX / ECX / EBX / ESI: the original clobbers EDX (= g) and ECX; EBX and ESI are saved and restored. No caller reads EDX after the call (MSVC scratch register).
// Verified in the function lab (tests/lab/FUN_0040bd60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040bd60(void* /*ecx*/, uint32_t entryEax) {
    void* const g = h2::gp(0x006A589C);
    if (g == nullptr) return entryEax;
    if (h2::g<uint32_t>(0x00683454) == 1u) {
        for (uint32_t i = 0; i < 5; ++i) {
            const uint32_t b = h2::rd<uint8_t>(h2::rdp(g, 4), 0x3BC + i);
            h2::gset<uint32_t>(0x006A5874 + 4 * i, b);
        }
        h2::gset<uint32_t>(0x00683454, 0u);
        return 5u;
    }
    for (uint32_t i = 0; i < 5; ++i) {
        const uint32_t b = h2::rd<uint8_t>(h2::rdp(g, 4), 0x3BC + i);
        const uint32_t diff = b - h2::g<uint32_t>(0x006A5874 + 4 * i);
        const uint8_t active = h2::g<uint8_t>(0x006A5888 + i);
        h2::gset<uint32_t>(0x006A5860 + 4 * i, 0u);
        if (active == 0) {
            const uint32_t limit = h2::g<uint8_t>(0x0068344C + i);
            if (static_cast<int32_t>(diff) > static_cast<int32_t>(limit)) {
                h2::gset<uint8_t>(0x006A5888 + i, 1);
                h2::gset<uint32_t>(0x006A5860 + 4 * i, 1u);
                const uint8_t b2 = h2::rd<uint8_t>(h2::rdp(g, 4), 0x3BC + i);
                h2::gset<uint8_t>(0x006A5894 + i, b2);
            }
        } else {
            const uint8_t b2 = h2::rd<uint8_t>(h2::rdp(g, 4), 0x3BC + i);
            if (b2 < h2::g<uint8_t>(0x006A5894 + i)) {
                h2::gset<uint8_t>(0x006A5888 + i, 0);
                h2::gset<uint32_t>(0x006A5860 + 4 * i, 0xFFFFFFFFu);
            }
        }
        const uint32_t b3 = h2::rd<uint8_t>(h2::rdp(g, 4), 0x3BC + i);
        h2::gset<uint32_t>(0x006A5874 + 4 * i, b3);
    }
    return 5u;
}

} // namespace h2::impl
