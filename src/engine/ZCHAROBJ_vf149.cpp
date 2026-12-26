// ZCHAROBJ vtable slot 149 -- 0x004BB7D0 -- set the character's name string (this+0x9C) and refresh the derived state.
//
//   uint32_t __thiscall ZCHAROBJ_vf149(ZCHAROBJ* this, const char* name);      // RET 4
//
//   cur = [this+0x9C];
//   if (cur) {                                                       // an old name is stored
//       if (0x00619070(cur, name) == 0) return 1;                    // __cdecl _strcmpi(cur, name) (push name; push cur; call; add esp,8); equal -> done, EAX = 1 in full (the compared 0 + `mov al,1`)
//       0x004141A0([g_pSysInterface 0x006A8C64], [this+0x9C]);       // __thiscall RET 4, ECX = the global's VALUE (read just before the call, no dereference here); the field is RE-READ
//       [this+0x9C] = 0;
//   }
//   if (name == NULL || *name == 0) {                                 // empty / null name
//       this->vf133();                                                // `call [edx+0x214]`, __thiscall, no args, result unused
//       0x005B2980(&strB, 0x006A537C);                                // string ctor, __thiscall RET 4 (strB = a 0x80-byte string object on the stack; 0x006A537C is the address of a global string constant)
//       0x005B2B60(this+0xA0, &strB);                                 // string assign, __thiscall RET 4
//       eax = 0x005B28D0(&strB);                                      // string dtor, __thiscall, no args
//       return (eax & 0xFFFFFF00) | 1;                                // `mov al,1`: only AL is written, bits 8..31 are the dtor's EAX
//   }
//   n = strlen(name) + 1;                                             // `repne scasb` (explicit forward byte loop)
//   [this+0x9C] = p = 0x004140C0([g_pSysInterface], n);               // __thiscall RET 4, ECX = the global's value (read AFTER the strlen), the result is stored and used as the destination
//   copy `name` including the NUL to p (forward byte loop: read byte, write byte, stop after copying a 0: like the original an overlap with dst below src works, dst above src smears)
//   0x005B2980(&strA, 0x006A537C); 0x005B2B60(this+0xA0, &strA); 0x005B28D0(&strA);        // as above with the other 0x80-byte local
//   return 0x004BB3E0(this);                                          // `mov ecx,esi; call` then jmp to the epilogue: EAX = that call's result in full
//
// Locals (R2): the original has `sub esp,0x100`: strA = the low 0x80 bytes (path non-empty name), strB = the next 0x80 bytes (path empty name); the local array below has the same layout.
// The mocks write 0x80 bytes into each string object.
// EAX at the RET: 1 (equal names) | (dtor EAX & ~0xFF) | 1 (empty name) | the result of 0x004BB3E0. The callees' EAX (callee-EAX rule): 0x005B28D0 starts with `mov eax,[ecx]`
// (writes all of EAX on every path), 0x004BB3E0 starts `mov eax,0x9C64` and ends with `xor al,al` / `mov al,1` (bits 8..31 come from its own work, never from the entry EAX:
// tools/audit_callee_eax.py reports it not leaky), so plain calls return exactly what the original returns; no preload thunk is needed.
// NOT reproduced (not observable unless an exception propagates out of a callee): the MSVC 6 SEH frame (push -1 / push 0x00631106 / fs:[0] chain and the trylevel stores 1 / 0 / -1).
// Unchecked by the lab (all callees are mocked): the real string classes' behaviour on the locals beyond 0x80 bytes, the real allocator's result (assumed writable for n bytes).
// Verified in the function lab (tests/lab/ZCHAROBJ_vf149.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_vf149(void* self, void* /*edx*/, const char* name) {
    alignas(4) uint8_t frame[0x100];                      // the original's `sub esp,0x100`: strA = frame[0..0x7F], strB = frame[0x80..0xFF]
    void* const strA = frame;
    void* const strB = frame + 0x80;
    void* const nameField = static_cast<uint8_t*>(self) + 0xA0;
    const uint32_t cur = rd<uint32_t>(self, 0x9C);
    if (cur != 0u) {
        if (h2::callCdecl<uint32_t>(0x00619070, cur, name) == 0u) return 1u;
        const uint32_t old = rd<uint32_t>(self, 0x9C);
        h2::callThis<uint32_t>(0x004141A0, h2::gp(0x006A8C64), old);
        wr<uint32_t>(self, 0x9C, 0u);
    }
    if (name == nullptr || *reinterpret_cast<const volatile char*>(name) == 0) {
        h2::vcall<uint32_t>(self, 133);
        h2::callThis<uint32_t>(0x005B2980, strB, h2::gaddr(0x006A537C));
        h2::callThis<uint32_t>(0x005B2B60, nameField, strB);
        const uint32_t eax = h2::callThis<uint32_t>(0x005B28D0, strB);
        return (eax & 0xFFFFFF00u) | 1u;
    }
    uint32_t n = 0;
    {
        const volatile char* p = name;
        char ch;
        do {                                              // repne scasb with AL = 0: ECX = ~(-1 - count) = strlen + 1
            ch = *p++;
            ++n;
        } while (ch != 0);
    }
    void* const buf = h2::callThis<void*>(0x004140C0, h2::gp(0x006A8C64), n);
    wr<uint32_t>(self, 0x9C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)));
    {
        const volatile uint8_t* s = reinterpret_cast<const volatile uint8_t*>(name);
        volatile uint8_t* d = static_cast<volatile uint8_t*>(buf);
        uint8_t ch;
        do {
            ch = *s++;
            *d++ = ch;
        } while (ch != 0);
    }
    h2::callThis<uint32_t>(0x005B2980, strA, h2::gaddr(0x006A537C));
    h2::callThis<uint32_t>(0x005B2B60, nameField, strA);
    h2::callThis<uint32_t>(0x005B28D0, strA);
    return h2::callThis<uint32_t>(0x004BB3E0, self);
}

} // namespace h2::impl
