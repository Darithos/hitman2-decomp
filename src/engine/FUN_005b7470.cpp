// FUN_005b7470 -- 0x005B7470 -- iozip.cpp: a virtual method of the iozip table 0x0065F4B8 (the census found its address in the dword 0x0065F4C8 = slot 4 of
// that table; no direct caller): finds an entry by name with 0x005B7580 (thiscall on the same object, ECX passed through; RET 4) and returns its size field.
//
//   uint32_t __thiscall FUN_005b7470(void* this, const char* name);   // RET 4
//
//   e = FUN_005b7580(this, name);                                   // 0 = not found
//   if (!e) return 0xFFFFFFFF;                                      // `or eax,-1`
//   f = [e+4];
//   if ((int32_t)f >= 0) return [0];                                // `xor eax,eax ; mov eax,[eax]`: the ORIGINAL reads page 0 (faults in the game); kept
//   if (f & 0x40000000) return [e + [e+0x10]*4 + 0x14];
//   return [e+0x10];
//
// EAX: all 32 bits on every path. 0x005B7580's result is only tested and used as a pointer (never returned). ECX is not read here: it passes to 0x005B7580
// (which reads it first, `mov ebx,ecx`). Convention from the bytes: one stack argument, `ret 4`, ECX passed through -> thiscall.
// No global, no SEH frame, no x87. Verified in the function lab (tests/lab/FUN_005b7470.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7470(void* self, void* /*edx*/, const char* name) {
    uint8_t* const e = h2::callThis<uint8_t*>(0x005B7580, self, name);
    if (!e) return 0xFFFFFFFFu;
    const uint32_t f = h2::rd<uint32_t>(e, 4);
    if ((int32_t)f >= 0) return *reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(0));   // the original's own page-0 read
    if (f & 0x40000000u) return h2::rd<uint32_t>(e, 0x14 + 4 * h2::rd<uint32_t>(e, 0x10));
    return h2::rd<uint32_t>(e, 0x10);
}

} // namespace h2::impl
