// FUN_005e5c40 -- 0x005E5C40 -- glacierhost.cpp: append a NUL-terminated C string to a growable byte string = basic_string<char>::append(const char* s) (MSVC 6 / STLport-like layout:
// this[0] = begin, this[1] = end, this[2] = end of capacity).
//
//   uint32_t __thiscall FUN_005e5c40(String* this, const char* s);   // RET 4; ECX = this (`mov esi,ecx`); EAX = this on EVERY path
//
//   len = strlen(s)  (`repne scasb`) ;  if (len == 0) return this ;
//   size = end - begin ;  cap = capEnd - begin - 1 ;
//   if (len + size <= cap  (unsigned)) {                                  // fits: append in place
//       0x005A1EF0(end + 1, s + 1, len - 1)                              (memmove-like, __cdecl, three stack arguments, the caller pops)
//       end[len] = 0 ;  *end = *s ;  this->end = this->end + len ;
//   } else {                                                              // grow
//       newcap = max(size, len) + size + 1 ;
//       buf = newcap ? 0x005C9380(this, newcap) : 0 ;                    (allocator, __thiscall-looking, RET 4)
//       p = 0x005D6810(first = begin, last = end, dest = buf, buf, 0)    (REGISTER convention: ECX = first, EDX = last, three stack arguments, RET 12; copies [first,last) to dest, returns dest + n)
//       0x005A1EF0(p, s, len) ;  newEnd = p + len ;  *newEnd = 0 ;
//       if (this->begin != 0 && this->capEnd - this->begin != 0) 0x005C93B0(this, this->begin, this->capEnd - this->begin) ;   (free(ptr, bytes), RET 8)
//       this->begin = buf ; this->capEnd = buf + newcap ; this->end = newEnd ;
//   }
//   return this ;
//
// 0x005D6810 takes EDX = the end of the source range as an input (rule (ap) EDX live): it is called through a naked thunk that loads ECX / EDX and pushes the three stack arguments, at the original's stack
// depth (the callee reads only [esp+4] and pops 12). The `repne scasb` of the original is the loop computing strlen (ECX / EDI after it are overwritten before use).
// cov_waiver +0x67..+0x6B (`mov [esp+0x1c],eax ; jmp`): the newcap == 0 path needs max + size + 1 to wrap to 0 and the original then stores at buf(0) + size + len (a wild address): self-faulting.
// Verified in the function lab (tests/lab/FUN_005e5c40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// 0x005D6810(first in ECX, last in EDX, dest, b, c) with RET 12: loads ECX / EDX and pushes the three stack arguments.
__declspec(naked) uint32_t __stdcall FUN_005e5c40_Copy(uintptr_t /*fn*/, uint32_t /*first*/, uint32_t /*last*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call eax
        ret  24
    }
}
inline uint32_t P(const void* o, unsigned off) { return h2::rd<uint32_t>(o, off); }
} // namespace

uint32_t __fastcall FUN_005e5c40(void* self, void* /*edx*/, const char* s) {
    uint32_t len = 0;
    while (s[len] != 0) ++len;                                   // repne scasb
    const uint32_t sp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s));
    if (len == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t begin = P(self, 0);
    const uint32_t size = P(self, 4) - begin;
    const uint32_t cap = P(self, 8) - begin - 1;
    if (len + size <= cap) {
        h2::callCdecl<uint32_t>(0x005A1EF0, P(self, 4) + 1, sp + 1, len - 1);
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(P(self, 4) + len)), 0, 0);
        const uint8_t first = h2::rd<uint8_t>(s, 0);
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(P(self, 4))), 0, first);
        h2::wr<uint32_t>(self, 4, P(self, 4) + len);
    } else {
        const uint32_t m = size < len ? len : size;
        const uint32_t newcap = m + size + 1;
        const uint32_t buf = newcap == 0 ? 0u : h2::callThis<uint32_t>(0x005C9380, self, newcap);
        const uint32_t p = FUN_005e5c40_Copy(h2::resolveCall(0x005D6810), P(self, 0), P(self, 4), buf, buf, 0u);
        h2::callCdecl<uint32_t>(0x005A1EF0, p, sp, len);
        const uint32_t newEnd = p + len;
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(newEnd)), 0, 0);
        const uint32_t b = P(self, 0);
        const uint32_t capBytes = P(self, 8) - b;
        if (b != 0 && capBytes != 0) h2::callThis<uint32_t>(0x005C93B0, self, b, capBytes);
        h2::wr<uint32_t>(self, 0, buf);
        h2::wr<uint32_t>(self, 8, buf + newcap);
        h2::wr<uint32_t>(self, 4, newEnd);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
