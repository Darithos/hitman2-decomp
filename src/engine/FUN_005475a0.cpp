// FUN_005475a0 -- 0x005475A0 -- save a record (inventory details) to a save stream: object ids through the engine object, then bools and a float block.
//
//   uint32_t __thiscall FUN_005475a0(void* this, void* stream);     // RET 4; EAX = (last callee result & 0xFFFFFF00) | 1 (see below)
//
//   (the vtable-only caller is the save machinery; no direct caller; convention read from the asm: ECX = this, one stack argument popped by RET 4)
//   eng()      = [[g_pSysInterface 0x006A8C64] + 0x98]              (re-read from the global before EVERY id lookup)
//   ID(p)      = 0x00424310(eng(), p)    ZEngineDataBase::GeomPtrToRef, __thiscall, RET 4
//   I(v)       = 0x0042BDC0(stream, v)   ZSaveGame::operator<<(int),    __thiscall, RET 4, returns the stream (mov eax,esi)
//   B(v)       = 0x0042BE00(stream, v)   ZSaveGame::operator<<(bool),   __thiscall, RET 4 (the byte is pushed zero-extended: xor ecx,ecx; mov cl,[..])
//   F(p)       = 0x0042BEC0(stream, p)   ZSaveGame::operator<<(float*), __thiscall, RET 4, the stream writes 0x24 bytes behind the pointer
//
//   I(ID([this+0x5B])); I(ID([this+0x5F])); I(ID([this+0x63])); F(this+0x67);
//   B([this+0x58]); B([this+0x59]); B([this+0x5A]);
//   for (i = 0; i < 8; ++i) { I(ID([this+0x20+4*i])); if (i < 6) I(ID([this+0x40+4*i])); }
//   I(ID([this+0x8B]));
//   return true;
//
// Each `this` field is read right before its own lookup (the ECX / EDX loaded from this precede the global read in the original). The original ends `mov al,1`: only AL is
// written, bits 8..31 are what the last call left in EAX. That call is 0x0042BDC0, whose last instruction before RET writes all of EAX (`mov eax,esi`, the stream), so EAX is
// (result of the last I() & 0xFFFFFF00) | 1; returned as uint32_t. Direct callees only (no virtual call), so no preload thunk.
// Verified in the function lab (tests/lab/FUN_005475a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005475a0(void* self, void* /*edx*/, void* stream) {
    uint32_t last = 0;
    auto ID = [](uint32_t p) -> uint32_t {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        return h2::callThis<uint32_t>(0x00424310, eng, p);
    };
    auto I = [&](uint32_t v) { last = h2::callThis<uint32_t>(0x0042BDC0, stream, v); };
    auto B = [&](uint32_t v) { h2::callThis<uint32_t>(0x0042BE00, stream, v); };

    I(ID(h2::rd<uint32_t>(self, 0x5B)));
    I(ID(h2::rd<uint32_t>(self, 0x5F)));
    I(ID(h2::rd<uint32_t>(self, 0x63)));
    h2::callThis<uint32_t>(0x0042BEC0, stream, reinterpret_cast<uintptr_t>(self) + 0x67u);
    B(h2::rd<uint8_t>(self, 0x58));
    B(h2::rd<uint8_t>(self, 0x59));
    B(h2::rd<uint8_t>(self, 0x5A));
    for (int i = 0; i < 8; ++i) {
        I(ID(h2::rd<uint32_t>(self, 0x20 + 4 * i)));
        if (i < 6) I(ID(h2::rd<uint32_t>(self, 0x40 + 4 * i)));
    }
    I(ID(h2::rd<uint32_t>(self, 0x8B)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
