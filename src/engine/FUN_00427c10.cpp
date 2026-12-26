// FUN_00427c10 -- 0x00427C10 -- geombuffer.cpp (unnamed; called twice from Load at 0x00426E4E / 0x00426F86): builds a bitmap with one bit per 0x70-byte record of the geom buffer,
// lets 0x004261F0 clear the bits it handles, then visits every record whose bit is still set: clears it, hands its root (the end of the +0x50 parent chain) to the visitor
// `v->vf1(root)` and, when the root's +0x54 object is flagged 0x100000, clears the bits of every record that object lists (vf21 iterates them).
//
//   uint32_t __thiscall FUN_00427c10(void* this, void* v);   // RET 4
//
//   n = 0x005AE000([this+0x14]) / 0x70  (thiscall getter: [ecx+0xC]);  nb = (n + 7) / 8;  buf = 0x004DFA10(nb)  (__cdecl allocator, the caller pops);  buf[0..nb) = 0xFF  (rep stosd / stosb)
//   if (n & 7) buf[nb-1] = (1 << (n & 7)) - 1;   0x004261F0(this, buf)  (thiscall RET 4);   base = 0x00472240([this+0x14])  (thiscall getter: [ecx+4])
//   for each byte i of buf with bits b = buf[i] != 0:
//     rec = 0x00472240([this+0x14]) + i * 0x380;  for (mask = 1; mask <= 0x80; mask <<= 1, rec += 0x70)  if (b & mask) {
//       buf[i >> 3] &= ~mask   (the original indexes the byte with i >> 3);   if ([rec+0x3C] & 0x4000000) continue;
//       root = rec; while ([root+0x50]) root = [root+0x50];   v->vf1(root)  (+0x04, 1 arg);
//       x = [root+0x54];  if ((x ? [[x+0xC]+0x23] : 0x200002) & 0x100000)
//         for (cur = [x+8]; cur; [root+0x54]->vf21(&cur) (+0x54, 1 arg: writes the next cur))  { k = (int)(cur - base) / 0x70;  buf[(unsigned)k >> 3] &= ~(1 << (k & 7)); }
//       b = buf[i]  (re-read)
//     }
// The bitmap is not freed here (the original does not).
// EAX AT THE RET (the original's last write, tracked in `eax`): base; a zero byte puts 0 into AL; the getter call puts its result into EAX; a handled bit leaves &buf[i >> 3] (when its
// record is flagged 0x4000000) or i (otherwise). Full 32 bits reproduced.
// Plain C++ (no x87, no EDX); the receivers of vf1 (the caller's visitor) and vf21 are loaded pointers (receiver unknown slots 1 / 21; each call pops its own push).
// pad 00427C9C (4 bytes `lea esp,[esp]`, executed: it falls through into the loop) is not reproduced.
// Verified in tests/lab/FUN_00427c10.cpp. Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00427c10(void* self, void* /*edx*/, uint32_t a1) {
    void* const visitor = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    const uint32_t n = h2::callThis<uint32_t>(0x005AE000, h2::rdp(self, 0x14)) / 0x70;
    const uint32_t nb = (n + 7) >> 3;
    uint8_t* const buf = h2::callCdecl<uint8_t*>(0x004DFA10, nb);
    std::memset(buf, 0xFF, nb);
    if (n & 7) buf[nb - 1] = static_cast<uint8_t>((1u << (n & 7)) - 1);
    h2::callThis<uint32_t>(0x004261F0, self, buf);
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    uint32_t eax = base;

    for (uint32_t i = 0; i != nb; ++i) {
        uint32_t bits = buf[i];
        eax = (eax & 0xFFFFFF00u) | bits;
        if (bits == 0) continue;
        eax = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
        uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(eax + i * 0x380));
        for (uint32_t mask = 1; mask <= 0x80; mask <<= 1, rec += 0x70) {
            if (!(bits & mask)) continue;
            uint8_t* const cell = buf + (i >> 3);
            *cell &= static_cast<uint8_t>(~mask);
            eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cell));
            if (h2::rd<uint32_t>(rec, 0x3C) & 0x4000000u) continue;
            void* root = rec;
            while (h2::rdp(root, 0x50)) root = h2::rdp(root, 0x50);
            h2::vcall<uint32_t>(visitor, 1, root);
            void* const x = h2::rdp(root, 0x54);
            const uint32_t flags = x ? h2::rd<uint32_t>(h2::rdp(x, 0xC), 0x23) : 0x200002u;
            if (flags & 0x100000u) {
                uint32_t cur = h2::rd<uint32_t>(x, 8);
                while (cur != 0) {
                    const uint32_t k = static_cast<uint32_t>(static_cast<int32_t>(cur - base) / 0x70);
                    buf[k >> 3] &= static_cast<uint8_t>(~(1u << (k & 7)));
                    h2::vcall<uint32_t>(h2::rdp(root, 0x54), 21, &cur);
                }
            }
            eax = i;
            bits = buf[i];
        }
    }
    return eax;
}

} // namespace h2::impl
