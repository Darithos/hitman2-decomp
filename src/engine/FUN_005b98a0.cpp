// FUN_005b98a0 -- 0x005B98A0 -- iozip.cpp: build a temporary array of the nodes of a linked list (head this+0x21C, next at node[4]), walk each node's relative-offset chain (read-only), then
// free the array. The result is whatever the free call leaves in EAX.
//
//   uint32_t __thiscall FUN_005b98a0(void* this);        // plain RET, no stack argument; EAX = the result of the final free call (callee-EAX rule: see below)
//
//   size = this[0x220] * 4;  arr = operator_new(size);     // allocator = [[0x006643CC]] (.rdata cell -> the allocator global 0x006A8C58); non-null: alloc->vf1(size) (`call [vtable+4]`, one argument, RET 4);
//                                                          //   null: CRT malloc 0x005A0D7B(size & 0x1FFFFFFF), cdecl
//   for (n = this[0x21C], count = 0; n; n = n[4]) arr[count++] = n;
//   for (i = 0; i < count; ++i) { walk: p = arr[i] + 0x10; d = [p+8]... }   // pure reads through signed relative offsets (below): they decide nothing, but they can fault, so they are kept (volatile reads)
//   a = [[0x006643CC]] (re-read);  return a ? a->vf3(arr) : CRT free 0x005A0D12(arr);     // `push eax ; call [edx+0xC]` / `call 0x005A0D12 ; pop ecx` then `ret`: EAX = the free call's result
//
// The relative-offset walk, exactly: d = [p0+0x18]; p = p0 + 0x10; if d == 0 next node; loop { if d <= 0 { p -= d; d = [p+0x18]; p += 0x10; if d > 0 p += d + 0x10 } else p += d + 0x10;
// d = [p+8]; if d == 0 break }.
//
// EAX rule: the result of the last call IS the function's EAX and the callees (allocator slot 3, CRT free) may leave EAX untouched, so both free calls go through naked thunks that load EAX = arr
// like the original (`push eax` leaves it in EAX); the lab mocks are naked pass-throughs. The allocation call is not thunked: its result is used as a pointer to store through (the original would
// fault if the callee returned its entry EAX). Receivers: allocator slots 1 / 3 (class unknown, one popped argument each: `receiver unknown`). The 5 bytes of loop-entry filler
// (`nop ; lea esp,[esp]` at 0x005B98DB / 0x005B98DC) inside the size are not reproduced: pad 005B98DB(1 byte, skipped) / 005B98DC(4 bytes, skipped). Globals: 0x006A8C58 read (pointer fixture in
// the test). Verified in the function lab (tests/lab/FUN_005b98a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b98a0_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline int32_t FUN_005b98a0_V(uint32_t a) { return *reinterpret_cast<volatile const int32_t*>(static_cast<uintptr_t>(a)); }
// mov ecx,alloc ; mov eax,arr ; mov edx,[ecx] ; push eax ; call [edx+0xC]   (EAX = arr at the call)
__declspec(naked) uint32_t __stdcall FUN_005b98a0_FreeV(void* /*alloc*/, uint32_t /*arr*/) {
    __asm {
        mov ecx, [esp + 4]
        mov eax, [esp + 8]
        mov edx, [ecx]
        push eax
        call dword ptr [edx + 0xC]
        ret 8
    }
}
// mov eax,arr ; push eax ; call fn ; add esp,4   (fn = the lab-resolvable address of the CRT free, a __cdecl callee with one argument)
__declspec(naked) uint32_t __stdcall FUN_005b98a0_FreeCrt(uintptr_t /*fn*/, uint32_t /*arr*/) {
    __asm {
        mov edx, [esp + 4]
        mov eax, [esp + 8]
        push eax
        call edx
        add esp, 4
        ret 8
    }
}
} // namespace

uint32_t __fastcall FUN_005b98a0(void* self, void* /*edx*/) {
    uint32_t size = h2::rd<uint32_t>(self, 0x220) << 2;
    uint32_t arr;
    {
        void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (a != nullptr) arr = h2::vcall<uint32_t>(a, 1, size);
        else arr = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    }
    uint32_t count = 0;
    for (uint32_t n = h2::rd<uint32_t>(self, 0x21C); n != 0u; n = h2::rd<uint32_t>(FUN_005b98a0_P(n), 4)) {
        h2::wr<uint32_t>(FUN_005b98a0_P(arr), count * 4u, n);
        ++count;
    }
    for (uint32_t i = 0; i != count; ++i) {
        const uint32_t p0 = h2::rd<uint32_t>(FUN_005b98a0_P(arr), i * 4u);
        int32_t d = FUN_005b98a0_V(p0 + 0x18u);
        uint32_t p = p0 + 0x10u;
        if (d == 0) continue;
        for (;;) {
            if (d <= 0) {
                p -= static_cast<uint32_t>(d);
                d = FUN_005b98a0_V(p + 0x18u);
                p += 0x10u;
                if (d > 0) p = p + static_cast<uint32_t>(d) + 0x10u;
            } else {
                p = p + static_cast<uint32_t>(d) + 0x10u;
            }
            d = FUN_005b98a0_V(p + 8u);
            if (d == 0) break;
        }
    }
    void* const a2 = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a2 != nullptr) return FUN_005b98a0_FreeV(a2, arr);
    return FUN_005b98a0_FreeCrt(h2::resolveCall(0x005A0D12), arr);
}

} // namespace h2::impl
