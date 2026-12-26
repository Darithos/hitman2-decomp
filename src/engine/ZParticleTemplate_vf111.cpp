// ZParticleTemplate vtable slot 111 -- 0x00446200 -- copy-assign: run the base copy hook, and when the source passes the type check copy the plain fields, duplicate the two strings and
// copy the 0x80-byte tail.
//
//   uint32_t __thiscall ZParticleTemplate_vf111(ZParticleTemplate* this, ZParticleTemplate* src);     // RET 4; EAX = see below
//
//   callThis(0x0043C870, this, src);                       // ZGEOM_vf111 (`mov eax,[ecx]; jmp [eax+0x4C]`: this->vf19(src)), result ignored
//   r = src.vf115(0x002000E5);                             // `mov eax,[esi]; push 0x2000E5; mov ecx,esi; call [eax+0x1CC]` : slot 115 = 0x0043E880 in every class (writes all of EAX
//                                                          //  from its first instruction: EAX = [this+0xC], then AL = 0/1; only AL is tested here)
//   if ((r & 0xFF) == 0) return r;                         // EAX = the slot's result, whole
//   [this+0x18..0x28] = [src+0x18..0x28] (5 dwords: 18,1C,20,24,28);  [this+0x30..0x3C] = [src+0x30..0x3C] (4 dwords);
//   s = [src+0x50];  if (s) { n = strlen(s)+1;  p = cdecl 0x004DFA10(n);  [this+0x50] = p;  copy [src+0x50] -> p byte by byte incl. NUL   // [src+0x50] RE-READ after the store (matters when src == this)
//                    } else [this+0x50] = 0;
//   [this+0x40] = [src+0x40];
//   s = [src+0x48];  same for [this+0x48];
//   [this+0x44] = [src+0x44];  eax = [src+0x4C];  [this+0x4C] = eax;  [this+0x54] = [src+0x54];
//   rep movsd, ecx = 0x20: [src+0x58 .. +0xD8) -> [this+0x58 ..)          // forward dword loop (an overlapping src/this smears exactly like the string op)
//   return eax;                                            // = [src+0x4C] as read before the rep movsd (the string loops' bytes in AL are overwritten by this reload)
//
// EAX AT THE RET: slot-115 result (zero path) or the dword [src+0x4C] (copy path). Callee-EAX: slot 115 (0x0043E880) overwrites EAX first (`mov eax,[ecx+0xC]`), so it does not depend on
// the entry EAX (the vtable pointer); 0x0043C870 / 0x004DFA10 results are dead. Verified with tools/audit_callee_eax.py (leaky=False for 0x0043E880, 0x004DFA10, 0x0043C870).
// String instructions: strlen = `repne scasb` (DF clear), copy = the original's own byte loop; forward loops through volatile pointers. Not driven (original would crash too): an
// allocator result of NULL (a store to page 0), unterminated strings, a destination overlapping its own source string (forward copy need not terminate; the src == this case where the
// destination IS the source after the store is driven: copy-onto-itself).
// Unchecked by the lab: the real base hook 0x0043C870 -> vf19 and the real allocator (mocked); the real vf115 (mocked).
// Verified in the function lab (tests/lab/ZParticleTemplate_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// strdup of the NUL-terminated string at [src+field] into the dword at [this+field] (the original's inlined sequence)
inline void dupString(void* self, const void* src, uintptr_t field) {
    uint32_t n = 0xFFFFFFFFu;                                           // repne scasb from ECX = -1
    {
        const volatile uint8_t* q = static_cast<const volatile uint8_t*>(rdp(src, field));
        for (;;) {
            if (n == 0u) break;
            const uint8_t b = *q++;
            --n;
            if (b == 0u) break;
        }
    }
    n = ~n;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n);
    wr<uint32_t>(self, field, p);
    const volatile uint8_t* s = static_cast<const volatile uint8_t*>(rdp(src, field));      // re-read after the store
    volatile uint8_t* d = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(p));
    uint8_t al;
    do {
        al = *s++;
        *d++ = al;
    } while (al != 0u);
}
} // namespace

uint32_t __fastcall ZParticleTemplate_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x0043C870, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x002000E5u);
    if ((r & 0xFFu) == 0u) return r;
    wr<uint32_t>(self, 0x18, rd<uint32_t>(src, 0x18));
    wr<uint32_t>(self, 0x1C, rd<uint32_t>(src, 0x1C));
    wr<uint32_t>(self, 0x20, rd<uint32_t>(src, 0x20));
    wr<uint32_t>(self, 0x24, rd<uint32_t>(src, 0x24));
    wr<uint32_t>(self, 0x28, rd<uint32_t>(src, 0x28));
    wr<uint32_t>(self, 0x30, rd<uint32_t>(src, 0x30));
    wr<uint32_t>(self, 0x34, rd<uint32_t>(src, 0x34));
    wr<uint32_t>(self, 0x38, rd<uint32_t>(src, 0x38));
    wr<uint32_t>(self, 0x3C, rd<uint32_t>(src, 0x3C));
    if (rd<uint32_t>(src, 0x50) != 0u) dupString(self, src, 0x50);
    else wr<uint32_t>(self, 0x50, 0u);
    wr<uint32_t>(self, 0x40, rd<uint32_t>(src, 0x40));
    if (rd<uint32_t>(src, 0x48) != 0u) dupString(self, src, 0x48);
    else wr<uint32_t>(self, 0x48, 0u);
    wr<uint32_t>(self, 0x44, rd<uint32_t>(src, 0x44));
    const uint32_t eax = rd<uint32_t>(src, 0x4C);
    wr<uint32_t>(self, 0x4C, eax);
    wr<uint32_t>(self, 0x54, rd<uint32_t>(src, 0x54));
    const uint8_t* s = static_cast<const uint8_t*>(src) + 0x58;
    uint8_t* d = static_cast<uint8_t*>(self) + 0x58;
    for (uint32_t n = 0x20; n != 0; --n) {                              // rep movsd, DF clear: one dword at a time, forward
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    return eax;
}

} // namespace h2::impl
