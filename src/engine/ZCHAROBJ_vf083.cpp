// ZCHAROBJ vtable slot 83 -- 0x004BAE10 -- after the base update, hand the string at this+0xA0 to one of two virtual setters, depending on whether it starts with '%'.
//
//   uint32_t __thiscall ZCHAROBJ_vf083(ZCHAROBJ* this);       // plain RET (no stack arguments); EAX = see below
//
// 0x0043E670(this)                            (__thiscall, no stack args; result ignored: the next call overwrites EAX)
// s = this + 0xA0                             (an engine string object: its first dword points at the characters)
// if (0x005B2B40(s) == 0) return 0;           (__thiscall: the string's length; zero = empty string; the TEST sets ZF only if all of EAX is 0, so EAX = 0 exactly)
// p = 0x005B3060(s)                           (__thiscall: the character pointer = `mov eax,[ecx]`)
// c = *(uint8_t*)p;  vt = *(uint32_t*)this;   (the byte is read FIRST, then the vtable pointer; vt is kept across the next call, like the original keeps it in EBX)
// q = 0x005B3060(s)                           (called again, in both branches)
// if (c == '%') return vt[0x254/4](this, q + 1);        (slot 149)
// else          return vt[0x258/4](this, 0x006A537C, q);  (slot 150; the first stack argument is the constant 0x006A537C, the second is q)
//
// EAX AT THE RET: 0 for an empty string, otherwise the virtual method's result, untouched (`call [ebx+0x254]` / `call [ebx+0x258]` are the last instructions before the pops).
// The receiver is `this`, so only ZCHAROBJ and its subclasses matter (ZExtCharObj, ZLINEOBJ); slot 149 is 0x004BB7D0 / 0x004C0810 and slot 150 is 0x004BB2E0 for all of them
// (data/vtables_raw.json). None of them reads its entry EAX (0x004BB7D0 starts `mov eax, fs:[0]`, 0x004C0810 `mov eax,[ebx+0x128]`, 0x004BB2E0 `mov eax,[esp+8]`) and
// tools/audit_callee_eax.py finds none of the three leaky, so the plain C++ virtual call returns exactly the original's EAX; the partial writes inside them (`mov al,1`) keep
// bits that come from their own earlier calls, which run for real in the game.
// Verified in the function lab (tests/lab/ZCHAROBJ_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_vf083(void* self, void* /*edx*/) {
    h2::callThis<void>(0x0043E670, self);
    const void* const str = static_cast<const uint8_t*>(self) + 0xA0;
    if (h2::callThis<uint32_t>(0x005B2B40, str) == 0) return 0u;
    const uint32_t p = h2::callThis<uint32_t>(0x005B3060, str);
    const uint8_t first = rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
    const uint32_t vt = rd<uint32_t>(self, 0);                                         // MOV EBX,[ESI]: kept across the next call
    const uint32_t q = h2::callThis<uint32_t>(0x005B3060, str);
    const void* const vtbl = reinterpret_cast<const void*>(static_cast<uintptr_t>(vt));
    if (first == 0x25u) {
        typedef uint32_t(__thiscall * M149)(void*, uint32_t);
        return reinterpret_cast<M149>(static_cast<uintptr_t>(rd<uint32_t>(vtbl, 0x254)))(self, q + 1u);
    }
    typedef uint32_t(__thiscall * M150)(void*, uint32_t, uint32_t);
    return reinterpret_cast<M150>(static_cast<uintptr_t>(rd<uint32_t>(vtbl, 0x258)))(self, 0x006A537Cu, q);
}

} // namespace h2::impl
