// FUN_005b97d0 -- 0x005B97D0 -- (iozip.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0041B243 of the verified thunk FUN_0041b240) build a temporary
// array of the nodes of the list (head this+0x21C, next at node[4]), walk each node's relative-offset entry chain and call 0x005BA1B0 on every entry reached through a negative offset
// whose [+4] equals the argument, then free the array. EAX = the result of the final free call.
//
//   uint32_t __thiscall FUN_005b97d0(void* this, uint32_t key);     // RET 4
//
//   size = this[0x220] * 4;  arr = operator_new(size);    // allocator = [[0x006643CC]] (.rdata cell -> the allocator global 0x006A8C58): non-null -> alloc->vf1(size) (`call [vtable+4]`,
//                                                         //   one argument, RET 4); null -> CRT malloc 0x005A0D7B(size & 0x1FFFFFFF), __cdecl
//   for (n = this[0x21C], count = 0; n; n = n[4]) arr[count++] = n;
//   for (i = 0; i < count; ++i) {
//       p = arr[i] + 0x10; d = [p+8];
//       if (d == 0) continue;
//       for (;;) {
//           if (d > 0) p += d + 0x10;
//           else { q = p - d; e = [q+0x18]; q += 0x10; if (e > 0) q += e + 0x10;
//                  if ([p+4] == key) 0x005BA1B0(this, p + 0x10);    // __thiscall RET 4 (ECX = this, kept in the original's frame slot [esp+0x10])
//                  p = q; }
//           d = [p+8]; if (d == 0) break;
//       }
//   }
//   a = [[0x006643CC]] (re-read);  return a ? a->vf3(arr) : CRT free 0x005A0D12(arr);   // `push ebx ; call [eax+0xC]` / `call 0x005A0D12 ; add esp,4`
//
// EAX rule: the free call's result IS the function's EAX and both callees (allocator slot 3, CRT free) may leave EAX untouched, so both go through naked thunks that enter them with
// the EAX the original has there: slot 3 = the allocator's vtable pointer (`mov eax,[ecx] ; call [eax+0xC]`); CRT free = the walk's last pointer (`eax` = p at the inner loop's exit,
// arr[i] + 0x10 for a node whose first offset is 0, 0 when the list is empty: the list loop ends on eax = 0). EDX at both free calls = 0x006A8C58 (`mov edx,[0x006643CC]`), kept by the
// thunks. The allocation result is used as a pointer to store through (the original faults if the callee returned junk), so it is not thunked. Receivers: allocator slots 1 / 3
// (class unknown: `receiver unknown slot 1 / 3`; one argument each, from the frame: the slot 1 path joins the cdecl path after its `add esp,4`, and the epilogue `pop esi ; pop ebx ;
// pop ecx ; ret 4` after slot 3 balances only when it popped its push). Same allocator / free shape as the verified neighbour FUN_005b98a0.
// Globals: 0x006A8C58 read twice through the .rdata cell 0x006643CC (pointer fixture in the test).
// Verified in the function lab (tests/lab/FUN_005b97d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* FUN_005b97d0_P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline int32_t FUN_005b97d0_V(uint32_t a) { return *reinterpret_cast<volatile const int32_t*>(static_cast<uintptr_t>(a)); }
// mov edx,[0x006643CC] ; mov ecx,alloc ; mov eax,[ecx] ; push arr ; call [eax+0xC]   (at the call EAX = the allocator's vtable pointer and EDX = 0x006A8C58, like the original)
__declspec(naked) uint32_t __stdcall FUN_005b97d0_FreeV(void* /*alloc*/, uint32_t /*arr*/) {
    __asm {
        mov  edx, dword ptr ds:[6643CCh]
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC]
        ret  8
    }
}
// mov eax,eaxIn ; mov edx,[0x006643CC] ; push arr ; call fn ; add esp,4   (fn = the lab-resolvable address of the CRT free, a __cdecl callee with one argument; at the call EAX = the
// walk's last pointer and EDX = 0x006A8C58, like the original)
__declspec(naked) uint32_t __stdcall FUN_005b97d0_FreeCrt(uintptr_t /*fn*/, uint32_t /*arr*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, [esp + 12]
        mov  edx, dword ptr ds:[6643CCh]
        push dword ptr [esp + 8]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b97d0(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t size = h2::rd<uint32_t>(self, 0x220) << 2;
    uint32_t arr;
    {
        void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (a != nullptr) arr = h2::vcall<uint32_t>(a, 1, size);
        else arr = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    }
    uint32_t count = 0;
    for (uint32_t n = h2::rd<uint32_t>(self, 0x21C); n != 0u; n = h2::rd<uint32_t>(FUN_005b97d0_P(n), 4)) {
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), count * 4u, n);
        ++count;
    }
    uint32_t last = 0;        // the original's EAX: 0 after the list loop
    for (uint32_t i = 0; i != count; ++i) {
        uint32_t p = h2::rd<uint32_t>(FUN_005b97d0_P(arr), i * 4u);
        int32_t d = FUN_005b97d0_V(p + 0x18u);
        p += 0x10u;
        last = p;
        if (d == 0) continue;
        for (;;) {
            if (d > 0) {
                p = p + static_cast<uint32_t>(d) + 0x10u;
            } else {
                uint32_t q = p - static_cast<uint32_t>(d);
                const int32_t e = FUN_005b97d0_V(q + 0x18u);
                q += 0x10u;
                if (e > 0) q = q + static_cast<uint32_t>(e) + 0x10u;
                if (h2::rd<uint32_t>(FUN_005b97d0_P(p), 4) == key) h2::callThis<uint32_t>(0x005BA1B0, self, p + 0x10u);
                p = q;
            }
            last = p;
            d = FUN_005b97d0_V(p + 8u);
            if (d == 0) break;
        }
    }
    void* const a2 = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a2 != nullptr) return FUN_005b97d0_FreeV(a2, arr);
    return FUN_005b97d0_FreeCrt(h2::resolveCall(0x005A0D12), arr, last);
}

} // namespace h2::impl
