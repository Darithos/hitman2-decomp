// FUN_0056c7c0 -- 0x0056C7C0 -- allocate room for n dwords and copy the dword range [first, last) into it (hm2scriptfactory.cpp; an STL-style allocate + uninitialized_copy).
//
//   uint32_t __stdcall FUN_0056c7c0(uint32_t n, const uint32_t* first, const uint32_t* last);   // RET 12, ECX not read; EAX = the allocation (0 when n == 0)
//
//   dst = 0;
//   if (n != 0) dst = 0x005C9380(n << 2);       // __stdcall, RET 4 (allocator; tail-jumps into the allocator object's virtual alloc or calls malloc): result = EAX, kept to the end
//   if (first != last) { p = first; d = dst; do { if (d != 0) *d = *p; p += 4; d += 4; } while (p != last); }   // `test edx,edx ; jz` skips a null destination
//   return dst;                                  // EAX is never written after the allocation (EBX is the copy register)
//
// For n == 0 EAX = n = 0 (`mov eax,[esp+4] ; test eax,eax ; jz`). Callee-EAX: 0x005C9380 writes EAX on its malloc path; its other path tail-jumps through the allocator object's vtable
// (class unknown), assumed to write EAX like any allocator (see the report).
// Verified in the function lab (tests/lab/FUN_0056c7c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0056c7c0(void* /*ecx*/, void* /*edx*/, uint32_t n, uint32_t first, uint32_t last) {
    uint32_t dst = 0;
    if (n != 0) dst = h2::callStd<uint32_t>(0x005C9380, n << 2);
    if (first != last) {
        uint32_t p = first;
        uint32_t d = dst;
        do {
            if (d != 0) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(d)), 0, h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0));
            p += 4;
            d += 4;
        } while (p != last);
    }
    return dst;
}

} // namespace h2::impl
