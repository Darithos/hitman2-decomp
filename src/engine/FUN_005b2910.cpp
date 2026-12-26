// FUN_005b2910 -- 0x005B2910 -- (zstring.cpp) set a small-string-optimised string object to a copy of the C string a1: the object keeps its character pointer at this+0 and an inline buffer at
// this+4 (0x7C bytes). A string of strlen+1 <= 0x7C bytes uses the inline buffer; a longer one is allocated through the allocator object at [[0x006643CC]] (slot 1, `call [vt+4]`, one stack
// argument = strlen+1) or, when that global pointer is null, through the cdecl 0x005A0D7B (argument (strlen+1) & 0x1FFFFFFF, RET plain, caller `add esp,4`). Then copies the string with its
// terminating NUL to the buffer and stores the pointer in this+0.
//
//   uint32_t __thiscall FUN_005b2910(void* this, const char* str);    // RET 4
//   EAX = (buffer pointer & 0xFFFFFF00): the byte loop ends on `mov al,[ecx] ; test al,al` with AL = 0, so AL is 0 and bits 8..31 are the buffer pointer EAX held (the allocator result in
//   full / this+4). The slot-1 call keeps the callee-EAX rule: EAX at the call = strlen+1 (naked preload thunk); a pointer result is dereferenced afterwards, so the lab can only return pool blocks.
//
// Two `repne scasb` (strlen) scans of a1 are done as in the original. `0x006643CC` is an .rdata constant (= 0x006A8C58, the address of the global allocator pointer); the global pointer
// 0x006A8C58 is read with h2::gp (unchecked for the slot call, tested for null before it).
// Verified in the function lab (tests/lab/FUN_005b2910.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push eax(n) ; call [edx+4]   -- ECX = allocator object, EAX = strlen+1 at the call
__declspec(naked) uint32_t __stdcall FUN_005b2910_Call1(void* /*alloc*/, uint32_t /*eaxIn*/, uint32_t /*n*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b2910(void* self, void* /*edx*/, const char* str) {
    uint32_t len = 0;                                   // repne scasb: strlen
    while (str[len] != 0) ++len;
    uint32_t buf;
    if (len + 1u > 0x7Cu) {
        uint32_t n = 0;                                 // second scan (the original repeats it)
        while (str[n] != 0) ++n;
        n += 1u;
        void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (alloc != nullptr) {
            buf = FUN_005b2910_Call1(alloc, n, n);
        } else {
            buf = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
        }
    } else {
        buf = (uint32_t)(uintptr_t)self + 4u;
    }
    h2::wr<uint32_t>(self, 0, buf);
    uint8_t* dst = reinterpret_cast<uint8_t*>(buf);
    const char* src = str;
    uint8_t al;
    do {
        al = (uint8_t)*src++;
        *dst++ = al;
    } while (al != 0);
    return buf & 0xFFFFFF00u;
}

} // namespace h2::impl
