// FUN_00424f30 -- 0x00424F30 -- enginedatabase.cpp: insert (key, value) into the message hash map M (open addressing; vtable 0x0063F4C0: a used-bit array at +4,
// capacity +8, count +0x10, longest probe run +0x14, (key, value) pairs at +0x18, a running average probe length (float) at +0x1C). The same insertion is
// inlined in ZEngineDataBase::LoadMsgs (0x00420BC0) and RegisterZMsg (0x00420A63 calls this one).
//
//   uint32_t __thiscall FUN_00424f30(void* this, const uint32_t* key, uint32_t value, bool grow);   // RET 0xC
//
//   if (grow && !(this[0x10] < this[8])) 0x005C17E0(this);                         // grow (thiscall, no args)
//   this.vf4(key, &k, &st);                                                         // vf4 = 0x00425090 (RET 0xC)
//   h = 0x005C17F0(this, k);  step = 0x005C1820(this, st);                         // hash (RET 4), step (RET 4, ECX = this but unread)
//   probes = 0;
//   if (bit(h)) for (;;) { if ((uint8_t)this.vf5(this[0x18] + h*8, key)) break;      // vf5 = 0x00424BE0 (RET 8), only AL tested
//                          n = this[8];  h = (h + step) & (n - 1);  ++probes;
//                          if (probes > n) { if (!grow) return (n & 0xFFFFFF00);      // `mov al,[grow] ; xor al,al` over EAX = n
//                                            0x005C17E0(this);  0x00424F30(this, key, value, 1); }   // recursive insert, then the walk goes on
//                          if (!bit(h)) break; }                                    // this[4] re-read
//   if (probes > this[0x14]) this[0x14] = probes;
//   t = this[0x18];  this[0x1C] = (float)(FILD qword probes * [0x0063F4BC] + this[0x1C] * [0x0063F4B8]);   // x87 kept in __asm
//   t[h*8] = *key;  this[0x18][h*8+4] = value;  if (!bit(h)) { set it; ++this[0x10]; }
//   return ((1 << (h & 31)) & 0xFFFFFF00) | 1;                                      // `mov eax,1 ; shl eax,cl` then `mov al,1`
//
// EAX: full, as above (AL = 1 / 0, bits 8..31 = the bit mask / the capacity). No call's result reaches EAX. FRAME (R2): the original reserves 0x10 bytes of
// locals; k and st are its first two dwords (`fr[4]` keeps that layout). The x87 average update keeps the original's FILD / FMUL / FLD / FMUL / FADDP / FSTP.
// Verified in the function lab (tests/lab/FUN_00424f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline bool FUN_00424f30_Bit(const void* M, uint32_t h) {
    const uint32_t w = h2::rd<uint32_t>(h2::rdp(M, 4), (h >> 5) * 4u);
    return (w & (1u << (h & 31u))) != 0;
}
// M[0x1C] = (float)(FILD qword probes * float[0x63F4BC] + float M[0x1C] * float[0x63F4B8])
inline void FUN_00424f30_Avg(void* M, uint32_t probes) {
    uint32_t q[2] = {probes, 0u};
    __asm {
        mov   ecx, M
        fild  qword ptr [q]
        fmul  dword ptr ds:[63F4BCh]
        fld   dword ptr [ecx + 1Ch]
        fmul  dword ptr ds:[63F4B8h]
        faddp st(1), st
        fstp  dword ptr [ecx + 1Ch]
    }
}
} // namespace

uint32_t __fastcall FUN_00424f30(void* self, void* /*edx*/, const uint32_t* key, uint32_t value, uint32_t grow) {
    uint32_t fr[4];
    uint32_t* const k = &fr[0];
    uint32_t* const st = &fr[1];
    const bool g = (uint8_t)grow != 0;
    if (g && !(h2::rd<uint32_t>(self, 0x10) < h2::rd<uint32_t>(self, 8))) h2::callThis<uint32_t>(0x005C17E0, self);
    h2::vcall<uint32_t>(self, 4, key, k, st);
    uint32_t h = h2::callThis<uint32_t>(0x005C17F0, self, *k);
    const uint32_t step = h2::callThis<uint32_t>(0x005C1820, self, *st);
    uint32_t probes = 0;
    if (FUN_00424f30_Bit(self, h)) {
        for (;;) {
            const uint32_t slot = h2::rd<uint32_t>(self, 0x18) + h * 8u;
            if ((uint8_t)h2::vcall<uint32_t>(self, 5, slot, key) != 0) break;
            const uint32_t n = h2::rd<uint32_t>(self, 8);
            h = (h + step) & (n - 1u);
            ++probes;
            if (probes > n) {
                if (!g) return n & 0xFFFFFF00u;
                h2::callThis<uint32_t>(0x005C17E0, self);
                h2::callThis<uint32_t>(0x00424F30, self, key, value, 1u);
            }
            if (!FUN_00424f30_Bit(self, h)) break;
        }
    }
    if (probes > h2::rd<uint32_t>(self, 0x14)) h2::wr<uint32_t>(self, 0x14, probes);
    const uint32_t t = h2::rd<uint32_t>(self, 0x18);
    FUN_00424f30_Avg(self, probes);
    h2::wr<uint32_t>(reinterpret_cast<void*>((uintptr_t)t), h * 8u, *key);
    h2::wr<uint32_t>(h2::rdp(self, 0x18), h * 8u + 4u, value);
    uint8_t* const wp = static_cast<uint8_t*>(h2::rdp(self, 4)) + (h >> 5) * 4u;
    const uint32_t mask = 1u << (h & 31u);
    const uint32_t w = h2::rd<uint32_t>(wp, 0);
    if ((mask & w) == 0) {
        h2::wr<uint32_t>(wp, 0, w | mask);
        h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(self, 0x10) + 1u);
    }
    return (mask & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
