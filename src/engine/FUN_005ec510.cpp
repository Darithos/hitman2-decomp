// FUN_005ec510 -- 0x005EC510 -- sound.cpp: the inverse of FUN_005ec480: copy 22 dwords from a packed source record into a destination record
// (src+0..src+0x28 -> dst+8..dst+0x30 contiguous, src+0x38 -> dst+0x34, src+0x3C -> dst+0x38, src+0x4C..src+0x6C -> dst+0x3C..dst+0x5C contiguous).
//
//   uint32_t __stdcall FUN_005ec510(void* dst, const void* src);   // RET 8; no ECX / EDX read (a free stdcall function), caller 005ec103 (FUN_005ebec0)
//
//   EAX AT THE RET = the last dword read, src[0x6C] (EAX is fully written by `mov eax,[eax+0x6c]`). Reads and writes are done pair by pair in the original's order.
// Declared __fastcall(ecx, edx, dst, src) (rule (n)). Verified in the function lab (tests/lab/FUN_005ec510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec510(uint32_t /*ecx*/, uint32_t /*edx*/, void* dst, void* src) {
    uint32_t v;
    v = h2::rd<uint32_t>(src, 0x00); h2::wr<uint32_t>(dst, 0x08, v);
    v = h2::rd<uint32_t>(src, 0x04); h2::wr<uint32_t>(dst, 0x0C, v);
    v = h2::rd<uint32_t>(src, 0x08); h2::wr<uint32_t>(dst, 0x10, v);
    v = h2::rd<uint32_t>(src, 0x0C); h2::wr<uint32_t>(dst, 0x14, v);
    v = h2::rd<uint32_t>(src, 0x10); h2::wr<uint32_t>(dst, 0x18, v);
    v = h2::rd<uint32_t>(src, 0x14); h2::wr<uint32_t>(dst, 0x1C, v);
    v = h2::rd<uint32_t>(src, 0x18); h2::wr<uint32_t>(dst, 0x20, v);
    v = h2::rd<uint32_t>(src, 0x1C); h2::wr<uint32_t>(dst, 0x24, v);
    v = h2::rd<uint32_t>(src, 0x20); h2::wr<uint32_t>(dst, 0x28, v);
    v = h2::rd<uint32_t>(src, 0x24); h2::wr<uint32_t>(dst, 0x2C, v);
    v = h2::rd<uint32_t>(src, 0x28); h2::wr<uint32_t>(dst, 0x30, v);
    v = h2::rd<uint32_t>(src, 0x38); h2::wr<uint32_t>(dst, 0x34, v);
    v = h2::rd<uint32_t>(src, 0x3C); h2::wr<uint32_t>(dst, 0x38, v);
    v = h2::rd<uint32_t>(src, 0x4C); h2::wr<uint32_t>(dst, 0x3C, v);
    v = h2::rd<uint32_t>(src, 0x50); h2::wr<uint32_t>(dst, 0x40, v);
    v = h2::rd<uint32_t>(src, 0x54); h2::wr<uint32_t>(dst, 0x44, v);
    v = h2::rd<uint32_t>(src, 0x58); h2::wr<uint32_t>(dst, 0x48, v);
    v = h2::rd<uint32_t>(src, 0x5C); h2::wr<uint32_t>(dst, 0x4C, v);
    v = h2::rd<uint32_t>(src, 0x60); h2::wr<uint32_t>(dst, 0x50, v);
    v = h2::rd<uint32_t>(src, 0x64); h2::wr<uint32_t>(dst, 0x54, v);
    v = h2::rd<uint32_t>(src, 0x68); h2::wr<uint32_t>(dst, 0x58, v);
    v = h2::rd<uint32_t>(src, 0x6C); h2::wr<uint32_t>(dst, 0x5C, v);
    return v;
}

} // namespace h2::impl
