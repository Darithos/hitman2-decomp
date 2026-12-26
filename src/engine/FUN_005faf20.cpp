// FUN_005faf20 -- 0x005FAF20 -- enginedatabase.cpp: claim the first free slot of a table of 0x5B-byte records (flag byte at record+0x58 == 0; the table starts at this, record count (signed dword)
// at this+0x17D, enable byte this+0x17C), re-initialise its embedded object with virtual slot 1 and fill the record from the arguments.
//
//   uint32_t __thiscall FUN_005faf20(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; ECX read; EAX = the record's embedded object (record+0x10), or 0 (full EAX) when
//                                                                                                     // the table is disabled, empty or full; a1 is never read
//
//   if (b[this+0x17C] == 0 || (n = (int)[this+0x17D]) <= 0) return 0;
//   for (i = 0; i < n && b[this + 0x58 + i*0x5B] != 0; ++i) ; if (i == n) return 0;          // first free record (do/while with the test after the increment, `jl` signed)
//   rec = this + i*0x5B ; obj = rec + 0x10 ;
//   obj->vf1() ;                                                  // slot 1 (offset 4) of the vtable stored AT obj (the original loads it with `mov eax,[esi+0x10]`), no argument, result unused
//   [rec+0x4B] = [rec+0x18] = a4 ; [rec+0x37] = [rec+0x47] = a3 ; [rec+0x43] = a2 ; b[rec+0x20] = 0 ; [rec+0x3F] = 0 ; b[rec+0x58] = 1 ;
//   return obj ;
//
// The original has `lea ebx,[ebx]` (6 bytes of alignment filler inside the size at 0x005FAF3A: pad 005FAF3A(6 bytes, skipped)). receiver unknown slot 1 (the embedded object's own class); no argument
// is pushed, so any callee that pops arguments would also break the original (wide-list mixed-pop set slot 1 [0..7]).
// Verified in the function lab (tests/lab/FUN_005faf20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005faf20(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (h2::rd<uint8_t>(self, 0x17C) == 0) return 0u;
    const int32_t n = h2::rd<int32_t>(self, 0x17D);
    if (n <= 0) return 0u;
    int32_t i = 0;
    uint32_t off = 0x58u;
    for (;;) {
        if (h2::rd<uint8_t>(self, off) == 0) break;
        ++i;
        off += 0x5Bu;
        if (i >= n) return 0u;
    }
    uint8_t* const rec = static_cast<uint8_t*>(self) + static_cast<uint32_t>(i) * 0x5Bu;
    void* const obj = rec + 0x10;
    h2::vcall<uint32_t>(obj, 1);
    h2::wr<uint32_t>(rec, 0x4B, a4);
    h2::wr<uint32_t>(rec, 0x18, a4);
    h2::wr<uint32_t>(rec, 0x37, a3);
    h2::wr<uint32_t>(rec, 0x47, a3);
    h2::wr<uint8_t>(rec, 0x20, 0);
    h2::wr<uint32_t>(rec, 0x43, a2);
    h2::wr<uint32_t>(rec, 0x3F, 0u);
    h2::wr<uint8_t>(rec, 0x58, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
}

} // namespace h2::impl
