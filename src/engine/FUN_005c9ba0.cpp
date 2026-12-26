// FUN_005c9ba0 -- 0x005C9BA0 -- zanimfile.cpp: a virtual method (only reference: the .rdata slot 0x0065F650) that binds an animation file object to the chunk tree a4 of its
// file: stores the data pointers of the chunks 4..8 (searched among the root's children) and of the child chunks 0xB / 0xD / 0xF (0x005C9F10), then looks the name a2 up:
// first through the index chunk 0xE (12-byte records {string chunk number, id, value}: only the records whose id is a3), then by a linear search over every string chunk 0xA.
// On a match it stores the string chunk at this+4 (and through the index, *a1 = value + this+0x28 - 1 when both are non-zero) and returns true (unnamed; reading from the code).
//
//   bool __thiscall FUN_005c9ba0(void* this, uint32_t* a1, const char* a2, uint32_t a3, Chunk* a4);   // RET 0x10; AL only (see below)
//   *a1 = 0;
//   for (slot, id) in ((8,4), (0xC,5), (0x10,6), (0x14,7), (0x18,8)): this+slot = data(find(a4, id));      (find: 0x005C9FF0 first child, 0x005C9FD0 count, walk by size)
//   this+0x1C = 0x005C9FA0(0x005C9F10(a4, 0xB));  this+0x20 = 0x005C9FA0(0x005C9F10(a4, 0xD));
//   if (0x005C9F10(a4, 0xF)) this+0x28 = 0x005C9FA0(0x005C9F10(a4, 0xF));   this+0x24 = 0;
//   if (e = 0x005C9F10(a4, 0xE)) for each 12-byte record r of 0x005C9FA0(e) (count 0x005C9F60(e) / 12) with r+4 == a3:
//       p = the chunk after the r+0-th string chunk (0xA) of a4's children;  if (!0x005B2150(a2, 0x005C9FA0(p))) { if (this+0x28 && r+8) *a1 = r+8 + this+0x28 - 1; this+4 = p; return true; }
//   for each child p of a4 (count 0x005C9FD0(a4)): if (p+0 == 0xA && !0x005B2150(a2, 0x005C9FA0(p))) { this+4 = p; return true; }
//   return false;
//   data(c) = (c+4 & 0xC0000000) ? c + c+8 : c + 8 (the original inlines 0x005C9FA0 for the chunks 4..8); a chunk that is not found gives data(0): the original reads [4]
//   itself (page 0; in the game the chunks are always there), so does this version.
//
// EAX: the original writes only AL (`xor al,al` / `mov al,1`); bits 8..31 are whatever the last callee left (0x005B2150's / 0x005C9FF0's result ...): bool, AL compared only.
// 0x005B2150 is a register-convention string compare (ECX = a2, EDX = the chunk's string, RET 0, a full-EAX result): called through a __fastcall pointer straight from this
// body (the compiler loads ECX / EDX at the call; the callee reads no stack). The chunk helpers 0x005C9FF0 / 0x005C9FD0 / 0x005C9FA0 / 0x005C9F60 (thiscall, no args) and
// 0x005C9F10 (thiscall, 1 arg, RET 4) write all of EAX on every path. `mul 0xAAAAAAAB ; shr edx,3` = an unsigned division by 12.
// pad 005C9C2A(6) / 005C9C89(7) / 005C9CE9(7) / 005C9D49(7) / 005C9E2D(3) / 005C9E8D(3): alignment filler before the loop heads (`lea ebx,[ebx]`, `lea esp,[esp]`,
// `lea ecx,[ecx]`, executed), not reproduced.
// Convention from the asm: ECX = this (read first: `mov ebp,ecx`), four stack arguments, RET 0x10. No direct caller (vtable slot only, 0x0065F650).
// Verified in the function lab (tests/lab/FUN_005c9ba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint8_t* FUN_005c9ba0_Next(uint8_t* p) { return p + (h2::rd<uint32_t>(p, 4) & 0x3FFFFFFFu); }
uint32_t FUN_005c9ba0_Data(uint8_t* p) {
    const uint32_t f = h2::rd<uint32_t>(p, 4) & 0xC0000000u;
    return f != 0 ? (uint32_t)(uintptr_t)p + h2::rd<uint32_t>(p, 8) : (uint32_t)(uintptr_t)(p + 8);
}
uint8_t* FUN_005c9ba0_Find(void* root, uint32_t id) {
    uint8_t* p = h2::callThis<uint8_t*>(0x005C9FF0, root);
    if (p != nullptr) {
        int32_t n = h2::callThis<int32_t>(0x005C9FD0, root);
        if (n > 0) {
            do {
                if (h2::rd<uint32_t>(p, 0) == id) return p;
                p = FUN_005c9ba0_Next(p);
            } while (--n > 0);
        }
    }
    return nullptr;
}
typedef uint32_t(__fastcall* FUN_005c9ba0_StrCmpFn)(const char*, const void*);   // 0x005B2150: ECX, EDX inputs, RET 0
} // namespace

bool __fastcall FUN_005c9ba0(void* self, void* /*edx*/, uint32_t* a1, const char* a2, uint32_t a3, void* a4) {
    *a1 = 0;
    static const uint32_t kSlots[5][2] = {{8, 4}, {0xC, 5}, {0x10, 6}, {0x14, 7}, {0x18, 8}};
    for (const auto& s : kSlots) h2::wr<uint32_t>(self, s[0], FUN_005c9ba0_Data(FUN_005c9ba0_Find(a4, s[1])));
    h2::wr<uint32_t>(self, 0x1C, h2::callThis<uint32_t>(0x005C9FA0, h2::callThis<void*>(0x005C9F10, a4, 0xBu)));
    h2::wr<uint32_t>(self, 0x20, h2::callThis<uint32_t>(0x005C9FA0, h2::callThis<void*>(0x005C9F10, a4, 0xDu)));
    if (h2::callThis<void*>(0x005C9F10, a4, 0xFu) != nullptr)
        h2::wr<uint32_t>(self, 0x28, h2::callThis<uint32_t>(0x005C9FA0, h2::callThis<void*>(0x005C9F10, a4, 0xFu)));
    h2::wr<uint32_t>(self, 0x24, 0);
    void* const e = h2::callThis<void*>(0x005C9F10, a4, 0xEu);
    if (e != nullptr) {
        const uint32_t cnt = h2::callThis<uint32_t>(0x005C9F60, e) / 12u;
        uint8_t* rec = h2::callThis<uint8_t*>(0x005C9FA0, e);
        for (uint32_t i = 0; i != cnt; ++i, rec += 12) {
            if (h2::rd<uint32_t>(rec, 4) != a3) continue;
            uint32_t k = h2::rd<uint32_t>(rec, 0);                    // read before the call, as the original
            uint8_t* p = h2::callThis<uint8_t*>(0x005C9FF0, a4);
            while (k != 0) {                                          // p = the chunk after the k-th string chunk
                if (h2::rd<uint32_t>(p, 0) == 0xA) --k;
                p = FUN_005c9ba0_Next(p);
            }
            const void* str = h2::callThis<void*>(0x005C9FA0, p);
            if (reinterpret_cast<FUN_005c9ba0_StrCmpFn>(h2::resolveCall(0x005B2150))(a2, str) == 0) {
                const uint32_t base = h2::rd<uint32_t>(self, 0x28);
                if (base != 0) {
                    const uint32_t v = h2::rd<uint32_t>(rec, 8);
                    if (v != 0) *a1 = v + base - 1;
                }
                h2::wr<uint32_t>(self, 4, (uint32_t)(uintptr_t)p);
                return true;
            }
        }
    }
    uint32_t n = h2::callThis<uint32_t>(0x005C9FD0, a4);
    uint8_t* p = h2::callThis<uint8_t*>(0x005C9FF0, a4);
    if (n == 0) return false;
    do {
        if (h2::rd<uint32_t>(p, 0) == 0xA) {
            const void* str = h2::callThis<void*>(0x005C9FA0, p);
            if (reinterpret_cast<FUN_005c9ba0_StrCmpFn>(h2::resolveCall(0x005B2150))(a2, str) == 0) {
                h2::wr<uint32_t>(self, 4, (uint32_t)(uintptr_t)p);
                return true;
            }
        }
        p = FUN_005c9ba0_Next(p);
    } while (--n != 0);
    return false;
}

} // namespace h2::impl
