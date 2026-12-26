// FUN_0041aca0 -- 0x0041ACA0 -- block header check word: `p` points just past a heap block header; if the signed word at [p-8] is negative, rebuild the check
// word [p-0x10] as the XOR of six header words (1 if the XOR is 0); otherwise leave it alone.
//
//   uint32_t __stdcall FUN_0041aca0(void* p);                          // RET 4, no `this` (the first instruction loads ECX from the stack); EAX = see below
//
//   v = [p-8];  if ((int32_t)v >= 0) return v;                         // EAX = v (non-negative)
//   v ^= [p-0xC] ^ [p-0x14] ^ [p-0x18] ^ [p-0x1C] ^ [p-0x20];  if (v == 0) v = 1;  [p-0x10] = v;  return v;        // EAX = the stored value
// Declared with the __stdcall form (__fastcall(ecx, edx, args)), see tools/lab2_task.md. Callers: FUN_0041b430 / 0041b4c0 / 0041b5b0 / 0041b690 / 0041b800 / 0041b8e0 /
// 0041a9d0 / 0041ac70 (all `push x; call`, no `add esp` = __stdcall RET 4).
// Verified in the function lab (tests/lab/FUN_0041aca0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041aca0(void* /*ecx*/, void* /*edx*/, void* p) {
    uint8_t* const b = static_cast<uint8_t*>(p);
    uint32_t v = rd<uint32_t>(b - 8, 0);
    if (static_cast<int32_t>(v) >= 0) return v;
    v ^= rd<uint32_t>(b - 0xC, 0);
    v ^= rd<uint32_t>(b - 0x14, 0);
    v ^= rd<uint32_t>(b - 0x18, 0);
    v ^= rd<uint32_t>(b - 0x1C, 0);
    v ^= rd<uint32_t>(b - 0x20, 0);
    if (v == 0) v = 1;
    wr<uint32_t>(b - 0x10, 0, v);
    return v;
}

} // namespace h2::impl
