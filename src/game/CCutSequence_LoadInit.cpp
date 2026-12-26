// CCutSequence_LoadInit -- 0x0048FE80 -- CCutSequence::LoadInit(DBREAD&): register three messages with the engine database (words at this+0x7B / 0x7D / 0x7F), then read two floats
// (this+0x72, this+0x76) and one int flag (byte at this+0x7A) from the DBREAD stream.
//
//   uint32_t __thiscall CCutSequence_LoadInit(void* this, void* dbread);      // RET 4
//
// [0x7B] = RegisterZMsg(engine, "0x006886A8", 0, file 0x006886C0, line 0x54);   engine = [g_pSysInterface + 0x98], g_pSysInterface re-read before each of the three calls
// [0x7D] = RegisterZMsg(engine, 0x006829EC,   0, 0x006886C0, 0x55);             (the original stores the 16-bit AX: `mov word ptr [esi+7B],ax`)
// [0x7F] = RegisterZMsg(engine, 0x006886A0,   0, 0x006886C0, 0x56);
// [0x72] = float(dbread);  [0x76] = float(dbread);   (0x005C1240, thiscall on the DBREAD, float in ST0, stored with FSTP float)
// r = int(dbread) (0x005C1330, all of EAX on every path);  [0x7A] = (r != 0);
// EAX AT THE RET: the result of 0x005C1330 with only AL replaced (`test eax,eax ; setnz al`): (r & 0xFFFFFF00) | (r != 0).
//
// Callees: 0x004206E0 RegisterZMsg (RET 0x10, thiscall), 0x005C1240 (RET, float in ST0), 0x005C1330 (RET, `mov eax,edx` before every ret: full EAX). The float results are taken as `float`
// from ST0 and stored with FSTP, as the original does. PS2 twin (CCutSequence::LoadInit, high) agrees; the PS2 offsets differ by 6 (not used).
// Verified in the function lab (tests/lab/CCutSequence_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequence_LoadInit(void* self, void* /*edx*/, void* dbread) {
    uint32_t ax = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x006886A8u, 0u, 0x006886C0u, 0x54u);
    h2::wr<uint16_t>(self, 0x7B, static_cast<uint16_t>(ax));
    ax = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x006829ECu, 0u, 0x006886C0u, 0x55u);
    h2::wr<uint16_t>(self, 0x7D, static_cast<uint16_t>(ax));
    ax = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x006886A0u, 0u, 0x006886C0u, 0x56u);
    h2::wr<uint16_t>(self, 0x7F, static_cast<uint16_t>(ax));
    const float f0 = h2::callThis<float>(0x005C1240, dbread);
    h2::wr<float>(self, 0x72, f0);
    const float f1 = h2::callThis<float>(0x005C1240, dbread);
    h2::wr<float>(self, 0x76, f1);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, dbread);
    const uint32_t nz = (r != 0u) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x7A, static_cast<uint8_t>(nz));
    return (r & 0xFFFFFF00u) | nz;
}

} // namespace h2::impl
