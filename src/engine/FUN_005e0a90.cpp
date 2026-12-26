// FUN_005e0a90 -- 0x005E0A90 -- opaquetype_string.cpp: table lookup + string copy: asks `table` (virtual slot 23, vtable offset 0x5C, one stack argument = the ADDRESS of the 8-byte block of its own two
// stack arguments, which the callee overwrites with an {index, object} pair) for an index and an object, fetches the C string for the index with 0x005DEC20 (thiscall on the object, one stack
// argument = index, RET 4), sets [this+0x10] = max(12, strlen + 1) (word; when strlen + 1 >= 12 the string is looked up AGAIN with the index re-read from the block), allocates [this+0xC] with
// 0x005D4FD0 (cdecl, one argument = [this+0x10] zero-extended), looks the string up a third time and copies it including the NUL.
//
//   uint32_t __thiscall FUN_005e0a90(void* this, void* table, void* second);   // RET 8; EAX = the source pointer after the copied NUL
//
// The original passes &arg1 (the two arguments are contiguous in the caller's frame) and re-reads both slots after the call (`mov eax,[esp+0x10]` / `mov ebx,[esp+0x14]`): the block `io` below has
// the same two dwords (initial values = the arguments), the callee may write both. The strlen is `repne scasb` (ECX = ~count = len + 1). Slot 23: receiver class unknown; the callee must pop 4.
// The original's third lookup re-reads the index from the block, so `io[0]` is re-read after every call (the block's address escapes: the compiler cannot cache it).
// Verified in the function lab (tests/lab/FUN_005e0a90.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e0a90(void* self, void* /*edx*/, uint32_t table, uint32_t second) {
    volatile uint32_t io[2] = {table, second};
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(table)), 23, (uint32_t)(uintptr_t)io);
    const uint32_t obj = io[1];                                            // mov ebx,[esp+0x14] (after the call)
    const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005DEC20, reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), io[0])));
    if (std::strlen(s) + 1u < 12u) {
        h2::wr<uint16_t>(self, 0x10, 12);
    } else {
        s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005DEC20, reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), io[0])));
        h2::wr<uint16_t>(self, 0x10, (uint16_t)(std::strlen(s) + 1u));
    }
    h2::wr<uint32_t>(self, 0xC, h2::callCdecl<uint32_t>(0x005D4FD0, (uint32_t)h2::rd<uint16_t>(self, 0x10)));
    const char* p = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005DEC20, reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), io[0])));
    char* d = reinterpret_cast<char*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0xC)));
    char ch;
    do {
        ch = *p++;
        *d++ = ch;
    } while (ch != 0);
    return (uint32_t)(uintptr_t)p;
}

} // namespace h2::impl
