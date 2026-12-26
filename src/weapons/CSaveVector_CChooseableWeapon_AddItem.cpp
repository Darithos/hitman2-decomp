// CSaveVector_CChooseableWeapon_AddItem -- 0x00555A50 -- saveinv.cpp: CSaveVector<CChooseableWeapon>::AddItem(item): append a copy of `item` (0x84-byte elements) to a growable array.
//
//   uint32_t __thiscall CSaveVector_CChooseableWeapon_AddItem(void* this, const void* item);     // RET 4; EAX = see below
//
//   layout:  int cap = [this+0]; int count = [this+4]; uint8_t* data = [this+8];  element i = data + i*0x84: dword vtable-ish at +0 (0x0065C854 after growing), 0x80 payload bytes at +4..+0x83
//   n = ++count;  (stored to [this+4] first)
//   if (n < cap) {                       // signed compare
//       dest = data + n*0x84;  copy item+4 .. +0x84 (0x80 bytes, ascending byte loop) to dest+4;  return dest + 0x84;
//   }
//   // grow
//   old = [this+8];  newCap = 2*cap;  [this+0] = newCap;
//   p = 0x004DFA10(newCap * 0x84);         // operator new, __cdecl, one stack argument, caller pops (add esp,4)
//   if (p) { for (k = 0; k < newCap (as: newCap-1 >= 0, newCap times); ++k) dword [p + k*0x84] = 0x0065C854; }   else p = 0;
//   [this+8] = p;
//   for (i = 0; i < [this+4]; ++i) copy 0x80 bytes old[i]+4 -> [this+8]+i*0x84+4        (the count is re-read after every element, the data pointer too)
//   dest = [this+8] + [this+4]*0x84;  copy item+4 .. 0x80 bytes to dest+4;
//   return 0x004029D0(old);                // operator delete, __cdecl, one stack argument
//
// EAX AT THE RET: no-grow path: the copy loop ends with EAX = dest + 0x84 (its last `lea eax,[esi+ecx]` / `inc eax`). Grow path: the result of the operator-delete call; the original calls it with EAX = 0x80 (the
// last `lea eax,[esi+ecx]` of the copy loop) and 0x004029D0 may return without writing EAX (it ends `call [vtable+0xC] ; ret` / `jmp 0x005A0D12`), so the call goes through a naked preload thunk
// (CSaveVector_CChooseableWeapon_AddItem_CallDelete) that enters with EAX = 0x80, and the lab mock is a naked cdecl pass-through. The new-array fill loop and the byte loops are written as loops (the original
// copies byte by byte; items / arrays never overlap in the lab). Alignment fillers `lea ebx,[ebx]` @0x00555AEA (6 bytes, executed once) and `lea esp,[esp]` @0x00555B3C (4 bytes, executed once) are not reproduced.
// Verified in the function lab (tests/lab/CSaveVector_CChooseableWeapon_AddItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// cdecl: eax = eaxIn ; push p ; call fn ; add esp,4  -- the original enters operator delete with EAX = 0x80
__declspec(naked) uint32_t __cdecl CSaveVector_CChooseableWeapon_AddItem_CallDelete(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*p*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret
    }
}
inline uint8_t* P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall CSaveVector_CChooseableWeapon_AddItem(void* self, void* /*edx*/, const void* item) {
    const uint32_t src = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(item));
    const int32_t cap = h2::rd<int32_t>(self, 0);
    int32_t n = h2::rd<int32_t>(self, 4) + 1;
    h2::wr<int32_t>(self, 4, n);
    if (n < cap) {
        const uint32_t dest = h2::rd<uint32_t>(self, 8) + static_cast<uint32_t>(n) * 0x84u;
        for (uint32_t k = 0; k < 0x80; ++k) P(dest)[4 + k] = P(src)[4 + k];
        return dest + 0x84u;
    }
    const uint32_t old = h2::rd<uint32_t>(self, 8);
    const int32_t newCap = cap * 2;
    h2::wr<int32_t>(self, 0, newCap);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, static_cast<uint32_t>(newCap) * 0x84u);
    if (p != 0) {
        if (newCap - 1 >= 0) {
            uint32_t q = p;
            for (int32_t k = newCap; k > 0; --k) { h2::wr<uint32_t>(P(q), 0, 0x0065C854u); q += 0x84u; }
        }
    }
    h2::wr<uint32_t>(self, 8, p);
    if (h2::rd<int32_t>(self, 4) > 0) {
        int32_t i = 0;
        uint32_t off = 0;
        do {
            const uint32_t d = h2::rd<uint32_t>(self, 8) + off;
            for (uint32_t k = 0; k < 0x80; ++k) P(d)[4 + k] = P(old + off)[4 + k];
            ++i;
            off += 0x84u;
        } while (i < h2::rd<int32_t>(self, 4));
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 4);
    const uint32_t dest = cnt * 0x84u + h2::rd<uint32_t>(self, 8);
    for (uint32_t k = 0; k < 0x80; ++k) P(dest)[4 + k] = P(src)[4 + k];
    return CSaveVector_CChooseableWeapon_AddItem_CallDelete(h2::resolveCall(0x004029D0), 0x80u, old);
}

} // namespace h2::impl
