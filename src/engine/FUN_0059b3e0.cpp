// FUN_0059b3e0 -- 0x0059B3E0 (1272 bytes) -- timeslicing.h: recursive walk of an octree of cells over the integer box [min, max): ask an optional filter, call an
// optional "node" visitor (inner levels) or "leaf" visitor (depth 0), then split the box at its midpoint and recurse into the 8 children whose indices are kept in the
// node's 22-byte record (table [this+0x53]); at depth 0 the leaf cell is handed to 0x0059B230 (the 8 x 8 sub-cell visitor). The visitors' results are summed.
// Direct callers: 0x0059B8E0 (FUN_0059b8e0, the top-level call) and the 8 recursive calls below.
//
//   uint32_t __thiscall FUN_0059b3e0(void* this, Filter* filter, Visitor* node, Visitor* leaf, uint32_t a4, uint32_t stop, uint16_t* cell, uint32_t depth,
//                                    int32_t x0, int32_t y0, int32_t z0, int32_t x1, int32_t y1, int32_t z1);   // RET 0x34 (13 dwords); EAX = the sum (or 0)
//   mn = {x0, y0, z0}, mx = {x1, y1, z1} (copies in the frame)
//   if (filter && (uint8_t)filter->slot0(this, *cell, &mn, &mx) == 0) return 0;
//   if (depth == 0) { s = leaf ? leaf->slot0(this, cell, &mn, &mx, 0) : 0;  if (*cell == 0 || ((uint8_t)stop && s)) return s;
//                     return 0x0059B230(this, filter, node, leaf, a4, stop, cell, 0, x0, y0, z0, x1, y1, z1); }     // thiscall RET 0x34
//   s = node ? node->slot0(this, cell, &mn, &mx, depth) : 0;  if (*cell == 0 || ((uint8_t)stop && s)) return s;
//   m = (u16)((x0+x1)/2), (u16)((y0+y1)/2), (u16)((z0+z1)/2)  (signed, truncating);  R = [this+0x53] + 22 * *cell;
//   for k = 0..7 (bit 0 = upper x half, bit 1 = y, bit 2 = z): child = R->child[k] (word R+6+2k);
//       s += 0x0059B3E0(this, filter, node, leaf, a4, stop, &child, depth - 1, child box);  R = [this+0x53] + 22 * *cell (both re-read);  R->child[k] = (u16)child;
//       if (k < 7 && (uint8_t)stop && s) return s;
//   return s;
//
// The original keeps the box copies, the child word and the two upper midpoint words in its 0x24-byte frame and passes their addresses: the same 0x24-byte layout is
// reproduced in a local array (child dword at +0, mid y / z words at +6 / +8, mx at +0xC, mn at +0x18; rule (R2)). It also writes its own argument slots a7 (the
// node word, then mid x) and a5 (mid y) as scratch (writes own arg slot; callee-pop RET 0x34): this version keeps those values in locals instead.
// Virtual calls (slot 0 of three callback objects passed as arguments; receivers unknown slot 0): the filter pops 4 dwords, the node and leaf visitors pop 5 (frame
// evidence: after each call the original reads its arguments at the unchanged offsets ([esp+0x50] = a7 after the filter, [esp+0x48] = a5 after the node visitor,
// [esp+0x48] after the leaf visitor) and both epilogues `add esp,0x24 ; ret 0x34` balance only with those counts; the same filter shape as 0x0059B230's verified filter).
// Callee-EAX rule: the node / leaf visitors' results reach EAX (returned when *cell == 0 or on the stop exit): they are called through FUN_0059b3e0_VEax, a naked
// preload thunk that enters the slot with the original's EAX (node: the object's vtable pointer, `mov eax,[ecx]`; leaf: &mx, the last `lea eax,[esp+0x20]`).
// The filter's result is only tested in AL. The recursive call and 0x0059B230 write all of EAX on every path (their single exits load EAX).
// Verified in the function lab (tests/lab/FUN_0059b3e0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// thiscall slot 0 of `obj` with EAX = eaxIn at entry; the 5 stack arguments are the slot's own (it pops them: __fastcall with 5 stack parameters pops the same 20 bytes).
__declspec(naked) uint32_t __fastcall FUN_0059b3e0_VEax(void* /*obj*/, uint32_t /*eaxIn*/, void* /*self*/, const void* /*cell*/, void* /*mn*/, void* /*mx*/,
                                                       uint32_t /*depth*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        jmp  dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall FUN_0059b3e0(void* self, void* /*edx*/, void* filter, void* node, void* leaf, uint32_t a4, uint32_t stop, void* cell, uint32_t depth,
                                 uint32_t x0, uint32_t y0, uint32_t z0, uint32_t x1, uint32_t y1, uint32_t z1) {
    alignas(4) uint8_t frame[0x24];
    uint8_t* const mx = frame + 0x0C;
    uint8_t* const mn = frame + 0x18;
    h2::wr<uint32_t>(mx, 0, x1);
    h2::wr<uint32_t>(mx, 4, y1);
    h2::wr<uint32_t>(mx, 8, z1);
    h2::wr<uint32_t>(mn, 0, x0);
    h2::wr<uint32_t>(mn, 4, y0);
    h2::wr<uint32_t>(mn, 8, z0);
    auto A = [](const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };

    if (filter) {
        const uint32_t ok = h2::vcall<uint32_t>(filter, 0, self, static_cast<uint32_t>(h2::rd<uint16_t>(cell, 0)), static_cast<void*>(mn),
                                                static_cast<void*>(mx));
        if ((ok & 0xFFu) == 0) return 0;
    }
    uint32_t sum = 0;
    if (depth == 0) {
        if (leaf) sum = FUN_0059b3e0_VEax(leaf, A(mx), self, cell, mn, mx, 0u);
        if (h2::rd<uint16_t>(cell, 0) == 0) return sum;
        if (static_cast<uint8_t>(stop) != 0 && sum != 0) return sum;
        return h2::callThis<uint32_t>(0x0059B230, self, A(filter), A(node), A(leaf), a4, stop, A(cell), 0u, x0, y0, z0, x1, y1, z1);
    }
    if (node) sum = FUN_0059b3e0_VEax(node, h2::rd<uint32_t>(node, 0), self, cell, mn, mx, depth);
    const uint32_t idx = h2::rd<uint16_t>(cell, 0);
    if (idx == 0) return sum;
    if (static_cast<uint8_t>(stop) != 0 && sum != 0) return sum;

    const uint32_t m[3] = {static_cast<uint16_t>(static_cast<int32_t>(x0 + x1) / 2), static_cast<uint16_t>(static_cast<int32_t>(y0 + y1) / 2),
                           static_cast<uint16_t>(static_cast<int32_t>(z0 + z1) / 2)};
    h2::wr<uint16_t>(frame, 6, static_cast<uint16_t>(m[1]));
    h2::wr<uint16_t>(frame, 8, static_cast<uint16_t>(m[2]));
    const uint32_t lo[3] = {x0, y0, z0};
    const uint32_t hi[3] = {x1, y1, z1};
    uint8_t* rec = static_cast<uint8_t*>(h2::rdp(self, 0x53)) + 0x16u * idx;
    for (uint32_t k = 0; k < 8; ++k) {
        uint32_t cmin[3], cmax[3];
        for (uint32_t a = 0; a < 3; ++a) {
            const bool upper = ((k >> a) & 1u) != 0;
            cmin[a] = upper ? m[a] : lo[a];
            cmax[a] = upper ? hi[a] : m[a];
        }
        h2::wr<uint32_t>(frame, 0, h2::rd<uint16_t>(rec, 6 + 2 * k));
        sum += h2::callThis<uint32_t>(0x0059B3E0, self, A(filter), A(node), A(leaf), a4, stop, A(frame), depth - 1u, cmin[0], cmin[1], cmin[2], cmax[0],
                                      cmax[1], cmax[2]);
        rec = static_cast<uint8_t*>(h2::rdp(self, 0x53)) + 0x16u * h2::rd<uint16_t>(cell, 0);
        h2::wr<uint16_t>(rec, 6 + 2 * k, h2::rd<uint16_t>(frame, 0));
        if (k < 7 && static_cast<uint8_t>(stop) != 0 && sum != 0) return sum;
    }
    return sum;
}

} // namespace h2::impl
