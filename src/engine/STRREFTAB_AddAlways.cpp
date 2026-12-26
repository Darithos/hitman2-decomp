// STRREFTAB_AddAlways -- 0x005AFD90 -- reftab.cpp: add a string to a string reference table ALWAYS (no duplicate search): allocate a copy of the string through the global allocator object
// (or the CRT malloc when there is none) and hand the copy to the table's add method.
//
//   uint32_t __thiscall STRREFTAB_AddAlways(void* this, const char* str);   // RET 4; EAX = the result of 0x005ADEC0 (the table's append: it ends in `add eax,4`, EAX is always written in full)
//
//   size = strlen(str) + 1;                              // `repne scasb` ; `not ecx ; dec ecx ; mov eax,ecx ; inc eax`
//   a = [[0x006643CC]];                                  // 0x006643CC (.rdata) holds the ADDRESS of the global 0x006A8C58 (the allocator object pointer); both loads, once
//   p = a ? a->vf1(size)                                 // `mov edx,[ecx] ; push eax ; call [edx+4]`: EAX = size at the call (callee-EAX rule: preload thunk), one argument, callee pops it
//         : malloc(size & 0x1FFFFFFF);                   // `and eax,0x1fffffff ; push eax ; call 0x005A0D7B ; add esp,4`: the CRT malloc wrapper (cdecl, one argument, writes EAX)
//   for (s = str, d = p; ; ++s, ++d) { *d = *s; if (*s == 0) break; }                 // byte copy including the terminator (`mov dl,[ecx] ; mov [esi+ecx],dl ; inc ecx ; test dl,dl ; jnz`)
//   return this->0x005ADEC0(p);                          // `push eax ; mov ecx,ebp ; call 0x005ADEC0` (__thiscall, one argument, RET 4)
//
// Slot 1 (4/4) of the allocator object's vtable: the object is a loaded pointer of unknown class, slot = (address read - the vtable the object holds) / 4.
// Global read: 0x006A8C58 (via the .rdata cell 0x006643CC; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/STRREFTAB_AddAlways.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv, one stack argument popped by the callee).
__declspec(naked) uint32_t __stdcall STRAA_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall STRREFTAB_AddAlways(void* self, void* /*edx*/, const char* str) {
    const uint32_t size = static_cast<uint32_t>(std::strlen(str)) + 1u;
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    void* const a = h2::gp(cell);
    uint32_t p;
    if (a) {
        const uint32_t vt = h2::rd<uint32_t>(a, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x04);
        p = STRAA_Call1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)), size, size);
    } else {
        p = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    }
    uint8_t* const d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    const uint8_t* s = reinterpret_cast<const uint8_t*>(str);
    for (uint32_t i = 0;; ++i) {
        const uint8_t ch = s[i];
        d[i] = ch;
        if (ch == 0) break;
    }
    return h2::callThis<uint32_t>(0x005ADEC0, self, p);
}

} // namespace h2::impl
