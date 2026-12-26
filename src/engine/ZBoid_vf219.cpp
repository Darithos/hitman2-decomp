// ZBoid vtable slot 219 -- 0x004F67B0 -- set or clear the second "attached geometry" record (+0x241..+0x25D) and keep the counter (+0x1C9) / size sum (+0x1CD) in step.
//
//   uint32_t __thiscall ZBoid_vf219(ZBoid* this, uint32_t ref, uint32_t a2, uint32_t a3, uint32_t size);          // RET 0x10; EAX: see below
//
// if (size == 0) {                                                   // clear
//     old = this->0x241;  if (old != 0) { --this->0x1C9; this->0x1CD -= old; }
//     this->0x245 = 0; this->0x241 = 0;  return old;                  // EAX = old
// }
// old = this->0x241;  if (old == 0) ++this->0x1C9; else this->0x1CD -= old;
// this->0x1CD += size;  this->0x241 = size;
// obj = 0x00424330([0x006A8C64]->0x98 /*ECX*/, ref);                 // __thiscall, 1 stack arg (RET 4), result dereferenced unchecked
// this->0x251 = a3; this->0x245 = obj; this->0x255 = 0; this->0x24D = a2; this->0x259 = 1;
// n = (obj->0x18).vf5();                                             // vtable +0x14, no stack args; this->0x25D = n
// if (n > 0 (signed)) {
//     t = (this->0x245 /*re-read*/ ->0x18).vf12(this->0x255 /*re-read*/);   // vtable +0x30, 1 stack arg
//     r = 0x00424330([0x006A8C64]->0x98 /*re-read*/, t);  this->0x249 = r;  return r;     // EAX = the call result
// }
// --this->0x1C9;  this->0x241 = 0;  this->0x1CD -= cur (cur = the value of +0x241 read before it was cleared);  return the new +0x1CD;     // EAX = the new [0x1CD]
// The fields sit at odd offsets (packed struct): all accesses go through rd/wr; this->0x245 / 0x255 are re-read from memory after the virtual call exactly as the original does.
// Callee-EAX: the returned EAX is the result of the second 0x00424330 call: it writes the full EAX on every path (0, or [obj+0x54]; audit: not leaky), so a plain call is exact. The
// results of vf5 / vf12 are tested / passed on as full registers; the audit finds no leaky slot-5 / slot-12 target.
// Global read: 0x006A8C64 (pointer, two reads). Verified in the function lab (tests/lab/ZBoid_vf219.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf219(void* self, void* /*edx*/, uint32_t ref, uint32_t a2, uint32_t a3, uint32_t size) {
    if (size == 0) {
        const uint32_t old = h2::rd<uint32_t>(self, 0x241);
        if (old != 0) {
            const uint32_t cnt = h2::rd<uint32_t>(self, 0x1C9);
            const uint32_t sum = h2::rd<uint32_t>(self, 0x1CD);
            h2::wr<uint32_t>(self, 0x1C9, cnt - 1u);
            h2::wr<uint32_t>(self, 0x1CD, sum - old);
        }
        h2::wr<uint32_t>(self, 0x245, 0u);
        h2::wr<uint32_t>(self, 0x241, 0u);
        return old;
    }
    const uint32_t old = h2::rd<uint32_t>(self, 0x241);
    if (old == 0) h2::wr<uint32_t>(self, 0x1C9, h2::rd<uint32_t>(self, 0x1C9) + 1u);
    else          h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) - old);
    const uint32_t sum = h2::rd<uint32_t>(self, 0x1CD) + size;
    h2::wr<uint32_t>(self, 0x241, size);
    h2::wr<uint32_t>(self, 0x1CD, sum);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, ref);
    h2::wr<uint32_t>(self, 0x251, a3);
    h2::wr<uint32_t>(self, 0x245, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    h2::wr<uint32_t>(self, 0x255, 0u);
    h2::wr<uint32_t>(self, 0x24D, a2);
    h2::wr<uint32_t>(self, 0x259, 1u);
    const uint32_t n = h2::vcall<uint32_t>(h2::rdp(obj, 0x18), 5);
    h2::wr<uint32_t>(self, 0x25D, n);
    if (static_cast<int32_t>(n) > 0) {
        void* const holder = h2::rdp(h2::rdp(self, 0x245), 0x18);
        const uint32_t arg = h2::rd<uint32_t>(self, 0x255);
        const uint32_t t = h2::vcall<uint32_t>(holder, 12, arg);
        void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng2, t);
        h2::wr<uint32_t>(self, 0x249, r);
        return r;
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x1C9) - 1u;
    const uint32_t cur = h2::rd<uint32_t>(self, 0x241);
    const uint32_t tot = h2::rd<uint32_t>(self, 0x1CD) - cur;
    h2::wr<uint32_t>(self, 0x241, 0u);
    h2::wr<uint32_t>(self, 0x1C9, cnt);
    h2::wr<uint32_t>(self, 0x1CD, tot);
    return tot;
}

} // namespace h2::impl
