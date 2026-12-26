// FUN_005b1590 -- 0x005B1590 -- (ccom.cpp, CCom Load) clear the object, then read records from a load stream into its pool and record list until a size of -1.
//
//   uint32_t __thiscall FUN_005b1590(CCom* this, ZLoadGame* stream);       // RET 4; EAX = 0xFFFFFFFF on every path
//
//   this.vt[0xC/4 = 3]() (CCom vtable 0x0063B2C0 slot 3 = 0x005B1360, plain RET, clear) ;  stream.vt[0x18/4 = 6](&n, 4) ;
//   while (n != -1) { asz = (n + 7) & ~3 ;  off = 0x005B07F0(this + 0x40B4, asz, 1) ;  rec = this[0x4004] + off ;  *rec = asz ;  stream.vt[6](rec + 4, n) ;  r = [0x006643E0] (holds 0x0042BDE0 = ZLoadGame::operator>>(int*),
//                      __thiscall, RET 4) ;  r(stream, &idx) ;  (rec + 4)[1] = 0x006997D0 + idx * 20 ;  (this + 0x4008).vt[0x4/4 = 1](rec + 4) ;  stream.vt[6](&n, 4) ; }
//   return -1.
// The original reads the index into its own argument slot (`lea ecx,[esp+0x18]`); here `idx` is a local. 0x005B07F0: __thiscall, 2 stack arguments, RET 8, ECX = this + 0x40B4 (read from the asm).
// Stream slot 6 pops 8 (2 stack arguments): inferred from operator>>(int*) 0x0042BDE0, which pushes (4, &value) before the same `call [eax+0x18]` and balances its stack (receiver unknown slot 6).
// this.vt[3] pops 0 (CCom vtable 0x0063B2C0: 0x005B1360 plain RET; the abstract base 0x0063B380 has a purecall stub there). EAX AT THE RET: `cmp eax,-1 ; jz/jnz` leaves EAX == -1 on both exits: constant 0xFFFFFFFF.
// `mov edi,edi` at 0x005B15BE is alignment filler (pad 005B15BE(2 bytes), skipped). Verified in tests/lab/FUN_005b1590.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b1590(void* self, void* /*edx*/, void* stream) {
    h2::vcall<uint32_t>(self, 3);                                                   // clear (slot 0xC / 4)
    uint32_t n;                                                                     // the original's local at esp+0xC (the pushed ECX slot)
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(&n), 4u);                     // slot 0x18 / 4: read(buf, count)
    if (n != 0xFFFFFFFFu) {
        uint32_t idx;                                                               // the original's overwritten argument slot
        do {
            const uint32_t asz = (n + 7u) & 0xFFFFFFFCu;
            const uint32_t off = h2::callThis<uint32_t>(0x005B07F0, static_cast<const uint8_t*>(self) + 0x40B4, asz, 1u);
            const uint32_t slot = h2::rd<uint32_t>(self, 0x4004) + off;
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(slot)), 0, asz);
            void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(slot + 4));
            h2::vcall<uint32_t>(stream, 6, rec, n);
            const uint32_t rop = h2::g<uint32_t>(0x006643E0);
            reinterpret_cast<uint32_t(__thiscall*)(void*, void*)>(static_cast<uintptr_t>(rop))(stream, static_cast<void*>(&idx));
            h2::wr<uint32_t>(rec, 4, 0x006997D0u + idx * 20u);
            h2::vcall<uint32_t>(static_cast<uint8_t*>(self) + 0x4008, 1, rec);
            h2::vcall<uint32_t>(stream, 6, static_cast<void*>(&n), 4u);
        } while (n != 0xFFFFFFFFu);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
