// ZHM2Camera1stp_Save -- 0x004ECD10 -- save-game writer of the first-person camera: base Save, then streams fields into the ZSaveGame `s` (operator<< overloads 0x0042BDC0 int/float/dword,
// 0x0042BE80 12-byte vector, 0x0042BE00 bool).
//
//   uint32_t __thiscall ZHM2Camera1stp_Save(ZHM2Camera1stp* this, ZSaveGame* s);   // RET 4; EAX = (EAX of the last operator<< call & 0xFFFFFF00) | 1  (mov al,1)
//
// callThis(0x004EAB30, this, s);                                   // base Save, RET 4
// s << this->0x1A1;  s << this->0x1A5;  s << this->0x1A9;         // 0x0042BDC0 (RET 4)
// s << (float[3]*)(this + 0x1AD);                                 // 0x0042BE80 (RET 4, pointer)
// s << this->0x1DD;                                               // 0x0042BDC0
// s << 0x00424310([g_pSysInterface+0x98], this->0x1E2);           // GeomPtrToRef (ECX = engine object, 1 stack arg; plain jmp thunk of RET 4), the result is streamed
// s << (uint32_t)(uint8_t)this->0x1E1;                            // 0x0042BE00 (RET 4)
// s << this->0x1E6;                                               // 0x0042BDC0 -> EAX
//
// Callee-EAX: every operator<< returns its own ECX (`mov eax,esi ; ret 4` on its only path), so the result is always the stream pointer; the code uses the result of the LAST call, as the original
// leaves it in EAX (the lab mock returns random values, so a plain return of 1 would fail). Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked).
// Verified in the function lab (tests/lab/ZHM2Camera1stp_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2Camera1stp_Save(void* self, void* /*edx*/, void* s) {
    h2::callThis<uint32_t>(0x004EAB30, self, s);
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x1A1));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x1A5));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x1A9));
    h2::callThis<uint32_t>(0x0042BE80, s, static_cast<uint8_t*>(self) + 0x1AD);
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x1DD));
    const uint32_t ptrRef = h2::rd<uint32_t>(self, 0x1E2);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, ptrRef);
    h2::callThis<uint32_t>(0x0042BDC0, s, ref);
    h2::callThis<uint32_t>(0x0042BE00, s, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1E1)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, 0x1E6));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
