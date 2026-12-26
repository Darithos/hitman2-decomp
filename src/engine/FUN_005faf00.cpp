// FUN_005faf00 -- 0x005FAF00 -- vtable slot 8 (0x00662284) of the class with vtable 0x00662264; called from FUN_005fb160 (0x005FB168: `push eax ; mov esi,ecx ; call`): copy a NUL-terminated string
// to this+0x182 and return the pointer just past the source's terminator.
//
//   uint32_t __thiscall FUN_005faf00(void* this, const char* src);   // RET 4; EAX = src + strlen(src) + 1
//
//   d = this + 0x182 ;  s = src ;
//   do { c = *s ; d[s - src] = c ; ++s ; } while (c != 0) ;          // byte by byte, forward, source read before each store (an overlapping source/destination behaves exactly like the original)
//   return s ;                                                       // EAX = s (`inc eax` after every byte, the terminator included)
//
// Decided from the asm (`ret 4`, `[esp+4]` = source pointer, ECX = this) and the caller FUN_005fb160 (`push eax ; mov esi,ecx ; call`: ECX = this, one stack argument).
// Verified in the function lab (tests/lab/FUN_005faf00.cpp: separate source buffers and overlaps with the destination), full EAX compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005faf00(void* self, void* /*edx*/, const char* src) {
    volatile uint8_t* const d = static_cast<uint8_t*>(self) + 0x182;
    const volatile uint8_t* s = reinterpret_cast<const volatile uint8_t*>(src);
    uint8_t c;
    uint32_t i = 0;
    do {
        c = s[i];
        d[i] = c;
        ++i;
    } while (c != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src)) + i;
}

} // namespace h2::impl
