// FUN_00412b70 -- 0x00412B70 -- sysinputhaptics.cpp: (re)opens the haptics stream a1 for this effect object: deletes the old helper object [this+0xC6], opens the stream through a1, configures it through its slots and finishes with 0x00412CC0; returns AL = 1 on success.
//   [this+0xC6]->vf0(0) (+0, thiscall, 1 arg: the scalar deleting destructor);   [this+0x12] = 0;   Every call below goes through a vtable slot of an object passed as the FIRST STACK ARGUMENT (__stdcall methods; ECX = the vtable pointer, unread):
//   r = a1->vf3 (+0x0C: a1, this+0xAE, &[this+0x12], 0);  if (r < 0) fail;   s = [this+0x12];  if (!s) return 0;   r = s->vf11 (+0x2C: s, 0x0065FE0C);  if (r < 0) fail;
//   r = s->vf13 (+0x34: s, [g_pSysInterface + 0x7D8], 5);  if (r < 0) fail;   [this+0x16] = 0x2C;   s->vf3 (+0x0C: s, this+0x16)  (result ignored);   [this+0xA2] = min([this+0x22] >> 1, 2);
//   r = s->vf4 (+0x10: s, 0x00411F70, s, 3);  if (r < 0) fail;   [this+0xAA] = min([this+0x26], 0x10) (signed);   r = 0x00412CC0(this) (thiscall, RET 0);  if (r) fail;   [this+0x10] = 1;   return 1
//   fail = (r & ~0xFF)  (`xor al,al` over the failing step's result).
//
//   uint32_t __thiscall FUN_00412b70(void* this, void* a1);   // RET 4
//   EAX AT THE RET: the failing step's result with AL cleared, 0 when [this+0x12] stays null (EAX = the null pointer), or 1 on success (EAX was 0 after the final `test eax,eax`): all 32 bits exact.
//   Global: g_pSysInterface 0x006A8C64 (field +0x7D8). receiver unknown slots (this+0xC6 object: 0; a1: 3; the stream: 11 / 13 / 3 / 4). Direct call 0x00412CC0 via h2::callThis (ECX = this; the callee reads ECX first, EDX is not live in the original).
// Verified in the function lab (tests/lab/FUN_00412b70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00412b70(void* self, void* /*edx*/, void* a1) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(h2::rdp(t, 0xC6), 0, 0u);
    h2::wr<uint32_t>(t, 0x12, 0);
    int32_t r = h2::callStd<int32_t>(h2::rd<uint32_t>(h2::rdp(a1, 0), 0x0C), a1, t + 0xAE, t + 0x12, 0u);
    if (r < 0) return static_cast<uint32_t>(r) & ~0xFFu;
    void* s = h2::rdp(t, 0x12);
    if (s == nullptr) return 0;
    r = h2::callStd<int32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x2C), s, 0x0065FE0Cu);
    if (r < 0) return static_cast<uint32_t>(r) & ~0xFFu;
    const uint32_t v = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x7D8);
    s = h2::rdp(t, 0x12);
    r = h2::callStd<int32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x34), s, v, 5u);
    if (r < 0) return static_cast<uint32_t>(r) & ~0xFFu;
    s = h2::rdp(t, 0x12);
    h2::wr<uint32_t>(t, 0x16, 0x2C);
    h2::callStd<int32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x0C), s, t + 0x16);
    const uint32_t half = h2::rd<uint32_t>(t, 0x22) >> 1;
    h2::wr<uint32_t>(t, 0xA2, static_cast<int32_t>(half) > 2 ? 2u : half);
    s = h2::rdp(t, 0x12);
    r = h2::callStd<int32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x10), s, 0x00411F70u, s, 3u);
    if (r < 0) return static_cast<uint32_t>(r) & ~0xFFu;
    const int32_t lim = h2::rd<int32_t>(t, 0x26);
    h2::wr<uint32_t>(t, 0xAA, lim > 0x10 ? 0x10u : static_cast<uint32_t>(lim));
    const uint32_t q = h2::callThis<uint32_t>(0x00412CC0, self);
    if (q != 0) return q & ~0xFFu;
    h2::wr<uint8_t>(t, 0x10, 1);
    return 1;
}

} // namespace h2::impl
