// FUN_005ec480 -- 0x005EC480 -- sound.cpp: copy 26 dwords from a source record into a destination record with a re-ordering/gap layout
// (src+8..src+0x30 -> dst+0..dst+0x28 contiguous, then src+0x34 -> dst+0x38, src+0x38 -> dst+0x3C, src+0x3C..src+0x5C -> dst+0x4C..dst+0x6C contiguous).
//
//   uint32_t __stdcall FUN_005ec480(void* dst, const void* src);   // RET 8; no ECX / EDX read (a free stdcall function), callers 005f33db 005f41e1 005ec0a4 005ec0b5 push two args and call
//
//   EAX AT THE RET = the last dword read, src[0x5C] (EAX is fully written by `mov eax,[eax+0x5c]`). Reads and writes are done pair by pair in the original's order (dst and src may overlap).
// Declared __fastcall(ecx, edx, dst, src) (rule (n): a stdcall free function). Verified in the function lab (tests/lab/FUN_005ec480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec480(uint32_t /*ecx*/, uint32_t /*edx*/, void* dst, void* src) {
    uint32_t v;
    v = h2::rd<uint32_t>(src, 0x08); h2::wr<uint32_t>(dst, 0x00, v);
    v = h2::rd<uint32_t>(src, 0x0C); h2::wr<uint32_t>(dst, 0x04, v);
    v = h2::rd<uint32_t>(src, 0x10); h2::wr<uint32_t>(dst, 0x08, v);
    v = h2::rd<uint32_t>(src, 0x14); h2::wr<uint32_t>(dst, 0x0C, v);
    v = h2::rd<uint32_t>(src, 0x18); h2::wr<uint32_t>(dst, 0x10, v);
    v = h2::rd<uint32_t>(src, 0x1C); h2::wr<uint32_t>(dst, 0x14, v);
    v = h2::rd<uint32_t>(src, 0x20); h2::wr<uint32_t>(dst, 0x18, v);
    v = h2::rd<uint32_t>(src, 0x24); h2::wr<uint32_t>(dst, 0x1C, v);
    v = h2::rd<uint32_t>(src, 0x28); h2::wr<uint32_t>(dst, 0x20, v);
    v = h2::rd<uint32_t>(src, 0x2C); h2::wr<uint32_t>(dst, 0x24, v);
    v = h2::rd<uint32_t>(src, 0x30); h2::wr<uint32_t>(dst, 0x28, v);
    v = h2::rd<uint32_t>(src, 0x34); h2::wr<uint32_t>(dst, 0x38, v);
    v = h2::rd<uint32_t>(src, 0x38); h2::wr<uint32_t>(dst, 0x3C, v);
    v = h2::rd<uint32_t>(src, 0x3C); h2::wr<uint32_t>(dst, 0x4C, v);
    v = h2::rd<uint32_t>(src, 0x40); h2::wr<uint32_t>(dst, 0x50, v);
    v = h2::rd<uint32_t>(src, 0x44); h2::wr<uint32_t>(dst, 0x54, v);
    v = h2::rd<uint32_t>(src, 0x48); h2::wr<uint32_t>(dst, 0x58, v);
    v = h2::rd<uint32_t>(src, 0x4C); h2::wr<uint32_t>(dst, 0x5C, v);
    v = h2::rd<uint32_t>(src, 0x50); h2::wr<uint32_t>(dst, 0x60, v);
    v = h2::rd<uint32_t>(src, 0x54); h2::wr<uint32_t>(dst, 0x64, v);
    v = h2::rd<uint32_t>(src, 0x58); h2::wr<uint32_t>(dst, 0x68, v);
    v = h2::rd<uint32_t>(src, 0x5C); h2::wr<uint32_t>(dst, 0x6C, v);
    return v;
}

} // namespace h2::impl
