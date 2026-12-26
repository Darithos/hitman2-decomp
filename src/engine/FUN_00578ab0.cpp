// FUN_00578ab0 -- 0x00578AB0 -- tracklnk_hm2_if.cpp: std::vector<T*>::insert(pos, const T*& value) of the MSVC 6 STL (T* = one dword): first = [this], last = [this+4], end = [this+8].
//
//   uint32_t __thiscall FUN_00578ab0(void* this, uint32_t pos, const uint32_t* value);      // RET 8; EAX = see below
//
//   if (last != end) {                                   // room: shift the tail up by one
//       if (last) [last] = [last-4];  last += 4; [this+4] = last;  v = [value];
//       for (n = (last-8 - pos) >> 2 (signed); n > 0; --n) *--dst = *--src  (src = last-8, dst = last-4)      // move_backward
//       [pos] = v;   return n;                           // EAX = the loop counter: 0 after the loop, else the signed (last-8-pos)>>2 <= 0
//   }
//   // grow
//   size = (last - first) >> 2;  cap = size ? 2*size : 1;  buf = cap ? 0x005C9380(this, cap*4) : 0;       // allocator thunk: __thiscall (ECX ignored), RET 4, ONE stack argument (bytes)
//   copy [first, pos) to buf (stores skipped while the destination is 0); [dst] = [value]; copy [pos, last) after it (same null skip);
//   oldCap = ([this+8] - first) >> 2;  if (oldCap) EAX = 0x005C93B0(this, first, oldCap*4)   // deallocator thunk: RET 8 (ptr, bytes); entered with EAX = oldCap*4 (naked preload thunk, it may not write EAX)
//   else EAX = 0;   [this+4] = dst; [this] = buf; [this+8] = buf + cap*4;
//   return EAX;
//
// The original's EAX at the RET is the deallocator's result (preload thunk FUN_00578ab0_CallDealloc), 0 when the old buffer was empty, or the move_backward counter on the no-grow path.
// Alignment filler `mov edi,edi` @0x00578AEE (2 bytes, executed once) is not reproduced. Direct callees only; the allocator's ECX = this is passed (callThis) as in the original.
// Verified in the function lab (tests/lab/FUN_00578ab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// thiscall(this) 0x005C93B0(first, bytes) entered with EAX = bytes (push bytes ; push first ; call fn)
__declspec(naked) uint32_t __stdcall FUN_00578ab0_CallDealloc(uintptr_t /*fn*/, void* /*self*/, uint32_t /*first*/, uint32_t /*bytes*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 16]
        push eax
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_00578ab0(void* self, void* /*edx*/, uint32_t pos, const uint32_t* value) {
    const uint32_t valAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(value));
    const uint32_t last0 = h2::rd<uint32_t>(self, 4);
    if (last0 != h2::rd<uint32_t>(self, 8)) {
        if (last0 != 0) h2::wr<uint32_t>(P(last0), 0, h2::rd<uint32_t>(P(last0 - 4), 0));
        const uint32_t last = h2::rd<uint32_t>(self, 4) + 4u;
        h2::wr<uint32_t>(self, 4, last);
        const uint32_t v = h2::rd<uint32_t>(P(valAddr), 0);
        uint32_t src = last - 8u, dst = last - 4u;
        int32_t n = static_cast<int32_t>(src - pos) >> 2;
        if (n > 0) {
            do {
                const uint32_t b = h2::rd<uint32_t>(P(src - 4u), 0);
                src -= 4u;
                dst -= 4u;
                --n;
                h2::wr<uint32_t>(P(dst), 0, b);
            } while (n != 0);
        }
        h2::wr<uint32_t>(P(pos), 0, v);
        return static_cast<uint32_t>(n);
    }
    const int32_t size = static_cast<int32_t>(last0 - h2::rd<uint32_t>(self, 0)) >> 2;
    const uint32_t cap = size != 0 ? static_cast<uint32_t>(size) * 2u : 1u;
    uint32_t buf = 0;
    if (cap != 0) buf = h2::callThis<uint32_t>(0x005C9380, self, cap * 4u);
    uint32_t src = h2::rd<uint32_t>(self, 0);
    uint32_t dst = buf;
    if (src != pos) {
        do {
            if (dst != 0) h2::wr<uint32_t>(P(dst), 0, h2::rd<uint32_t>(P(src), 0));
            src += 4u;
            dst += 4u;
        } while (src != pos);
    }
    if (dst != 0) h2::wr<uint32_t>(P(dst), 0, h2::rd<uint32_t>(P(valAddr), 0));
    const uint32_t last = h2::rd<uint32_t>(self, 4);
    uint32_t out = dst + 4u;
    if (pos != last) {
        uint32_t s2 = pos;
        do {
            if (out != 0) h2::wr<uint32_t>(P(out), 0, h2::rd<uint32_t>(P(s2), 0));
            s2 += 4u;
            out += 4u;
        } while (s2 != last);
    }
    const uint32_t first = h2::rd<uint32_t>(self, 0);
    const int32_t oldCap = static_cast<int32_t>(h2::rd<uint32_t>(self, 8) - first) >> 2;
    uint32_t eax = 0;
    if (oldCap != 0) {
        const uint32_t bytes = static_cast<uint32_t>(oldCap) << 2;
        eax = FUN_00578ab0_CallDealloc(h2::resolveCall(0x005C93B0), self, first, bytes);
    } else {
        eax = static_cast<uint32_t>(oldCap);
    }
    h2::wr<uint32_t>(self, 4, out);
    h2::wr<uint32_t>(self, 0, buf);
    h2::wr<uint32_t>(self, 8, buf + cap * 4u);
    return eax;
}

} // namespace h2::impl
