// ZBoid vtable slot 218 -- 0x004F6700 -- set or clear one "attached geometry" record: keeps a counter (+0x1C9) and a size sum (+0x1CD) in step with the record at +0x221..+0x234.
//
//   uint32_t __thiscall ZBoid_vf218(ZBoid* this, uint32_t ref, uint32_t size);          // RET 8; EAX: see below
//
// old = this->0x221;
// if (size != 0) {                                                  // set
//     if (old == 0) ++this->0x1C9; else this->0x1CD -= old;
//     this->0x1CD += size;  this->0x221 = size;
//     obj = 0x00424330([0x006A8C64]->0x98 /*ECX*/, ref);            // __thiscall, 1 stack arg (RET 4), result dereferenced unchecked (null would crash the original)
//     this->0x225 = obj;  p = obj->0x8;  this->0x229 = p->0x40;  this->0x22D = p->0x44;  this->0x231 = p->0x48;
//     return p + 0x40;                                              // EAX = [obj+8] + 0x40 (ADD EAX,0x40 after the loads)
// }
// if (old != 0) { --this->0x1C9; this->0x1CD -= old; }              // clear
// this->0x221 = this->0x225 = this->0x229 = this->0x22D = this->0x231 = 0;
// return old;                                                       // EAX = the value loaded from +0x221 at entry (never overwritten on this path)
// Fields sit at odd offsets (packed struct): all accesses go through rd/wr.
// Callee-EAX: 0x00424330 (`mov ecx,[ecx+4]; jmp 0x00428470`) writes the full EAX on every path; its result is only a pointer that is dereferenced, EAX is overwritten by the next load.
// Global read: 0x006A8C64 (pointer, read once, set path only). Verified in the function lab (tests/lab/ZBoid_vf218.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf218(void* self, void* /*edx*/, uint32_t ref, uint32_t size) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x221);
    if (size == 0) {
        if (old != 0) {
            h2::wr<uint32_t>(self, 0x1C9, h2::rd<uint32_t>(self, 0x1C9) - 1u);
            h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) - old);
        }
        h2::wr<uint32_t>(self, 0x221, 0u);
        h2::wr<uint32_t>(self, 0x225, 0u);
        h2::wr<uint32_t>(self, 0x229, 0u);
        h2::wr<uint32_t>(self, 0x22D, 0u);
        h2::wr<uint32_t>(self, 0x231, 0u);
        return old;
    }
    if (old == 0) h2::wr<uint32_t>(self, 0x1C9, h2::rd<uint32_t>(self, 0x1C9) + 1u);
    else          h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) - old);
    h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) + size);
    h2::wr<uint32_t>(self, 0x221, size);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, ref);
    h2::wr<uint32_t>(self, 0x225, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    void* const p = h2::rdp(obj, 0x8);
    const uint32_t v0 = h2::rd<uint32_t>(p, 0x40);
    const uint32_t v1 = h2::rd<uint32_t>(p, 0x44);
    const uint32_t v2 = h2::rd<uint32_t>(p, 0x48);
    h2::wr<uint32_t>(self, 0x229, v0);
    h2::wr<uint32_t>(self, 0x22D, v1);
    h2::wr<uint32_t>(self, 0x231, v2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)) + 0x40u;
}

} // namespace h2::impl
