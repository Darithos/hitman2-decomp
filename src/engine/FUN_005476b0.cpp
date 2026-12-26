// FUN_005476b0 -- 0x005476B0 -- invdetails.cpp: load a record (inventory details) from a load stream: object ids resolved to pointers through the engine object, then a float block and three bools.
//
//   uint32_t __thiscall FUN_005476b0(void* this, void* stream);     // RET 4; EAX = (last GeomRefToPtr result & 0xFFFFFF00) | 1
//
//   R(p)   = 0x0042BDE0(stream, p)    ZLoadGame::operator>>(int*),   __thiscall, RET 4, reads one dword into *p
//   RF(p)  = 0x0042BEE0(stream, p)    ZLoadGame::operator>>(float*), __thiscall, RET 4, reads 0x24 bytes into p
//   RB(p)  = 0x0042BE20(stream, p)    ZLoadGame::operator>>(bool*),  __thiscall, RET 4
//   P(id)  = 0x00424330(eng, id)      ZEngineDataBase::GeomRefToPtr, __thiscall, RET 4 (writes all of EAX: `mov eax,[esp+4]` first), eng = [[g_pSysInterface 0x006A8C64]+0x98] read AFTER the stream call
//   R(&v); this[+0x5B] = P(v);  R(&v); this[+0x5F] = P(v);  R(&v); this[+0x63] = P(v);
//   RF(this+0x67);  RB(this+0x58);  RB(this+0x59);  RB(this+0x5A);
//   for (i = 0; i < 8; ++i) { R(&v); this[+0x20+4i] = P(v); if (i < 6) { R(&v); this[+0x40+4i] = P(v); } }
//   R(&v); this[+0x8B] = P(v);
//   return true;
//
// `v` is the function's own ARGUMENT slot in the original (`lea eax,[esp+0x14]` after four pushes = the stream-argument slot, whose value was already copied into ESI): "writes own arg slot" (callee-pop RET 4:
// the plain stub leaves the caller's slot alone); here it is a local whose address goes to the callee (the lab mock writes 4 bytes through it and logs the value, never the stack address).
// The original ends `mov al,1`: only AL is written; bits 8..31 = the last 0x00424330 result: returned as uint32_t. Alignment filler `lea ebx,[ebx]` @0x0054775A (6 bytes, executed once) is not reproduced.
// Direct callees only. Verified in tests/lab/FUN_005476b0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005476b0(void* self, void* /*edx*/, void* stream) {
    uint32_t v = 0;                                            // the original's own argument slot
    uint32_t last = 0;
    auto addrOf = [](const void* p) -> uint32_t { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };
    auto R = [&]() { h2::callThis<uint32_t>(0x0042BDE0, stream, addrOf(&v)); };
    auto P = [&]() -> uint32_t {
        const uint32_t id = v;                                 // mov ecx,[esp+0x14] first, then the global
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        last = h2::callThis<uint32_t>(0x00424330, eng, id);
        return last;
    };
    auto at = [&](uint32_t off) { return addrOf(static_cast<uint8_t*>(self) + off); };

    R(); h2::wr<uint32_t>(self, 0x5B, P());
    R(); h2::wr<uint32_t>(self, 0x5F, P());
    R(); h2::wr<uint32_t>(self, 0x63, P());
    h2::callThis<uint32_t>(0x0042BEE0, stream, at(0x67));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x58));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x59));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x5A));
    for (int i = 0; i < 8; ++i) {
        R(); h2::wr<uint32_t>(self, 0x20 + 4 * i, P());
        if (i < 6) { R(); h2::wr<uint32_t>(self, 0x40 + 4 * i, P()); }
    }
    R(); h2::wr<uint32_t>(self, 0x8B, P());
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
