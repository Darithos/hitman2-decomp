// ZTreeGroup vtable slot 196 -- 0x004566F0 -- read five child records from a byte stream into the slots at this+0x5D .. +0x70; returns the stream position after the fifth.
//
//   uint32_t __thiscall ZTreeGroup_vf196(ZTreeGroup* this, const uint8_t* src);            // RET 4; EAX = the stream pointer after the five records
//
// this.vf197();                                                    // slot 0x314 / 4, result ignored
// slot = this + 0x5D;  p = src;                                    // the slots are unaligned dwords
// repeat 5 times (slot += 4):
//   size = *(uint32_t*)p;
//   if (size == 0) { *slot = 0;  p += 0x10;  continue; }           // empty record: a 0x10 byte header only
//   record layout: +0 size, +4 v0, +8 v1, +0xC v2, +0x10 v3, (+0x14..+0x1F unused), +0x20 payload of `size` bytes rounded up to 16
//   obj = callCdecl(0x004DFA10, 0x18);  if (obj) *obj = 0x006465D0 /* vtable */;      // allocator; obj may be null (then the code below runs on this = 0 and the game crashes)
//   callThis(0x005C8D80, obj, p + 0x20);                           // reads the payload header (stores a float and tail-jumps into 0x005C9130)
//   *(uint32_t*)(obj + 0x10) = v0;
//   callThis(0x005C9130, obj, &{v1, v2, v3});                      // three dwords in a 12-byte local: the original's frame ends there (the next word is the return address)
//   *slot = obj;   p += 0x20 + ((size + 15) & ~15);                // 32-bit wrap-around arithmetic, as in the original
//   obj.vf5(0x00413E20);                                           // virtual call through the new object's own vtable pointer ([obj], re-read after the stores above)
// return p;
// Allocation failure (obj == null): the original then stores through address 0x10 and crashes; this version does the same stores through the same null pointer (same access
// violation), so it is not compared there: the lab only traces the ORIGINAL on those iterations (the NULL page cannot be mapped), everything else is compared in full.
// Verified in the function lab (tests/lab/ZTreeGroup_vf196.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static inline void* asPtr196(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }

uint32_t __fastcall ZTreeGroup_vf196(void* self, void* /*edx*/, uint32_t src) {
    h2::vcall<uint32_t>(self, 197);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x5D;        // EBP
    uint32_t esi = src;
    for (uint32_t left = 5; left != 0; --left, slot += 4) {
        const uint32_t size = rd<uint32_t>(asPtr196(esi), 0);                               // EBX
        esi += 4;
        if (size == 0) {
            wr<uint32_t>(asPtr196(slot), 0, 0);
            esi += 0x0C;
            continue;
        }
        const uint32_t v0 = rd<uint32_t>(asPtr196(esi), 0);
        const uint32_t v1 = rd<uint32_t>(asPtr196(esi), 4);
        const uint32_t v2 = rd<uint32_t>(asPtr196(esi), 8);
        esi += 4;
        const uint32_t v3 = rd<uint32_t>(asPtr196(esi), 8);
        uint32_t vec[3] = {v1, v2, v3};                                                     // the original's 12-byte local at the end of its frame
        esi += 0x18;
        const uint32_t alloc = h2::callCdecl<uint32_t>(0x004DFA10, 0x18u);
        uint32_t obj = 0;
        if (alloc != 0) {
            wr<uint32_t>(asPtr196(alloc), 0, 0x006465D0u);
            obj = alloc;
        }
        h2::callThis<uint32_t>(0x005C8D80, asPtr196(obj), esi);
        wr<uint32_t>(asPtr196(obj), 0x10, v0);
        h2::callThis<uint32_t>(0x005C9130, asPtr196(obj), vec);
        wr<uint32_t>(asPtr196(slot), 0, obj);
        esi += (size + 0xFu) & 0xFFFFFFF0u;
        h2::vcall<uint32_t>(asPtr196(obj), 5, 0x00413E20u);
    }
    return esi;
}

} // namespace h2::impl
