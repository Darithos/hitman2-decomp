// FUN_00438e80 -- 0x00438E80 -- zcubegrid.cpp helper: copy three 3-float vectors (12 bytes each) into a 36-byte structure: dst[0..2] = *b, dst[3..5] = *c, dst[6..8] = *d; returns dst.
//
//   uint32_t __stdcall FUN_00438e80(void* dst, const void* b, const void* c, const void* d);   // RET 0x10, ECX never read (a __stdcall free function: __fastcall(ecx, edx, ...) form)
//
//   for each of b, c, d in this order: dword 0, dword 1, dword 2 are read and stored one by one (read-then-write per dword, the sources may overlap the destination);
//   EAX at the RET = dst (the first argument, loaded into EAX at entry and never overwritten).
//
// Convention from the asm: no ECX/EDX read, `ret 0x10`, four stack arguments. No caller was looked up (no call sites needed to decide stdcall: RET 0x10 with arguments popped by the callee).
// Verified in the function lab (tests/lab/FUN_00438e80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00438e80(void* /*ecx*/, void* /*edx*/, void* dst, const void* b, const void* c, const void* d) {
    h2::wr<uint32_t>(dst, 0x00, h2::rd<uint32_t>(b, 0x0));
    h2::wr<uint32_t>(dst, 0x04, h2::rd<uint32_t>(b, 0x4));
    h2::wr<uint32_t>(dst, 0x08, h2::rd<uint32_t>(b, 0x8));
    h2::wr<uint32_t>(dst, 0x0C, h2::rd<uint32_t>(c, 0x0));
    h2::wr<uint32_t>(dst, 0x10, h2::rd<uint32_t>(c, 0x4));
    h2::wr<uint32_t>(dst, 0x14, h2::rd<uint32_t>(c, 0x8));
    h2::wr<uint32_t>(dst, 0x18, h2::rd<uint32_t>(d, 0x0));
    h2::wr<uint32_t>(dst, 0x1C, h2::rd<uint32_t>(d, 0x4));
    h2::wr<uint32_t>(dst, 0x20, h2::rd<uint32_t>(d, 0x8));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
}

} // namespace h2::impl
