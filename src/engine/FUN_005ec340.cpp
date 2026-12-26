// FUN_005ec340 -- 0x005EC340 -- (runtime_signature) fill a 0x44-byte record at [this+0x48ab] and advance the cursor by the record's size field.
//
//   uint32_t __thiscall FUN_005ec340(void* this);   // plain RET, no stack args, ECX = this
//   rec = [this+0x48ab];                            // unaligned
//   rec[+4] = 0x44; rec[+0] = 0x20;
//   0x005C2080 as __fastcall(ECX = rec+8, EDX = this+0xd);   // register convention (ECX, EDX inputs), RET 0, result dead
//   rec[+0x2c] = [this+0x31]; rec[+0x30] = [this+0x35]; rec[+0x34] = [this+0x39]; rec[+0x38] = rec[+0x3c] = rec[+0x40] = 0;
//   [this+0x48ab] = [this+0x48ab] + rec'[+4];       // rec' = [this+0x48ab] re-read after the call
//   return rec';                                    // EAX = the re-read [this+0x48ab] (before the store)
//
// Verified in the function lab (tests/lab/FUN_005ec340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec340(void* self, void* /*edx*/) {
    const uint32_t rec = h2::rd<uint32_t>(self, 0x48ab);
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 4, 0x44u);
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0, 0x20u);
    typedef void(__fastcall * Fn)(void*, void*);
    ((Fn)h2::resolveCall(0x005C2080))((void*)(uintptr_t)(rec + 8), (void*)((uint8_t*)self + 0xd));
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x2c, h2::rd<uint32_t>(self, 0x31));
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x30, h2::rd<uint32_t>(self, 0x35));
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x34, h2::rd<uint32_t>(self, 0x39));
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x40, 0u);
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x3c, 0u);
    h2::wr<uint32_t>((void*)(uintptr_t)rec, 0x38, 0u);
    const uint32_t cur = h2::rd<uint32_t>(self, 0x48ab);
    h2::wr<uint32_t>(self, 0x48ab, h2::rd<uint32_t>((void*)(uintptr_t)cur, 4) + cur);
    return cur;
}

} // namespace h2::impl
