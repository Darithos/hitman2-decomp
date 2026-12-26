// FUN_005b9270 -- 0x005B9270 -- iozip.cpp: construct a chunk node: copy `size` bytes of data into a freshly allocated buffer and link the node into its owner's list, before `before` (or at the
// owner's tail when `before` is null). Returns this.
//
//   void* __thiscall FUN_005b9270(void* this, const void* src, uint32_t size, void* owner, void* before);    // RET 0x10; EAX = this (`mov eax,ebx` on every path, a full dword)
//
//   buf = operator_new(size);                              // inlined allocator: alloc = [[0x006643CC]] (the .rdata cell holds the ADDRESS of the allocator global 0x006A8C58, read once);
//                                                          //   non-null: alloc->vf1(size) (`call [vtable+4]`, one stack argument, RET 4); null: CRT malloc 0x005A0D7B(size & 0x1FFFFFFF), cdecl
//   this[0xC] = buf;  copy size bytes src -> buf (`rep movsd` then `rep movsb`);  this[0x10] = size;  this[0] = owner;
//   if (before) { this[4] = before[4]; this[8] = before;
//                 if (this[4]) { this[4][8] = this; before[4] = this; } else { owner[0x18] = this; before[4] = this; } }      // insert before `before` (prev / next links at +4 / +8, head at owner+0x18)
//   else        { this[4] = owner[0x1C]; this[8] = 0; tail = owner[0x1C];                                                // append at owner's tail (tail at owner+0x1C)
//                 if (tail) { tail[8] = this; owner[0x1C] = this; } else { owner[0x18] = this; owner[0x1C] = this; } }
//
// Convention from the asm: ECX read first, four stack arguments, `ret 0x10`. Slot 1 of the allocator object: receiver class unknown (`receiver unknown slot 1`); it pops its one argument
// (the original continues with its own stack). Globals: 0x006A8C58 read (pointer fixture in the test). Verified in the function lab (tests/lab/FUN_005b9270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b9270_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

void* __fastcall FUN_005b9270(void* self, void* /*edx*/, const void* src, uint32_t size, void* owner, void* before) {
    uint32_t buf;
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) buf = h2::vcall<uint32_t>(alloc, 1, size);
    else buf = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    h2::wr<uint32_t>(self, 0xC, buf);
    {
        uint32_t d = buf;
        uint32_t s = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
        for (uint32_t k = size >> 2; k != 0; --k) {
            h2::wr<uint32_t>(FUN_005b9270_P(d), 0, h2::rd<uint32_t>(FUN_005b9270_P(s), 0));
            d += 4u;
            s += 4u;
        }
        for (uint32_t k = size & 3u; k != 0; --k) {
            h2::wr<uint8_t>(FUN_005b9270_P(d), 0, h2::rd<uint8_t>(FUN_005b9270_P(s), 0));
            ++d;
            ++s;
        }
    }
    h2::wr<uint32_t>(self, 0x10, size);
    h2::wr<uint32_t>(self, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner)));
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t bf = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(before));
    if (before != nullptr) {
        const uint32_t prev = h2::rd<uint32_t>(before, 4);
        h2::wr<uint32_t>(self, 4, prev);
        h2::wr<uint32_t>(self, 8, bf);
        if (prev != 0u) {
            h2::wr<uint32_t>(FUN_005b9270_P(prev), 8, me);
            h2::wr<uint32_t>(before, 4, me);
        } else {
            h2::wr<uint32_t>(owner, 0x18, me);
            h2::wr<uint32_t>(before, 4, me);
        }
        return self;
    }
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(owner, 0x1C));
    h2::wr<uint32_t>(self, 8, 0u);
    const uint32_t tail = h2::rd<uint32_t>(owner, 0x1C);
    if (tail != 0u) {
        h2::wr<uint32_t>(FUN_005b9270_P(tail), 8, me);
        h2::wr<uint32_t>(owner, 0x1C, me);
    } else {
        h2::wr<uint32_t>(owner, 0x18, me);
        h2::wr<uint32_t>(owner, 0x1C, me);
    }
    return self;
}

} // namespace h2::impl
