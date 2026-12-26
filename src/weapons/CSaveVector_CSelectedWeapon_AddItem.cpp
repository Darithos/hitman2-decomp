// CSaveVector_CSelectedWeapon_AddItem -- 0x00555B80 -- append an item to a growable vector of 0x84-byte records (dword 0 = capacity, 4 = count, 8 = data pointer; the first byte
// copied of a record is +4: the first dword is the record's vtable pointer and is never copied). The count is incremented BEFORE the store, so the item goes to index count+1.
//
//   void* __thiscall CSaveVector_CSelectedWeapon_AddItem(void* this, void* item);   // RET 4; EAX = &data[cnt+1] (no growth) or the 0x004029D0 result (growth)
//
//   cap = [this+0] ; cnt = [this+4] + 1 ; [this+4] = cnt
//   if (cnt < cap (signed)) { elem = [this+8] + cnt*0x84 ; byte-copy item[4..0x83] -> elem[4..0x83] ; return elem + 0x84 }                    (EAX = the copy loop's pointer register)
//   old = [this+8] ; newcap = cap*2 ; [this+0] = newcap ; p = 0x004DFA10(newcap*0x84)                  (cdecl, 1 stack arg, RET 0)
//   if (p != 0) { if (newcap-1 >= 0) { newcap times: *(uint32*)p_i = 0x0065C850 (record vtable), p_i += 0x84 } } else p = 0 ; [this+8] = p
//   if ([this+4] > 0) { k = 0 ; do { byte-copy old[k*0x84+4 .. +0x83] -> [this+8][k*0x84+4..] ; ++k } while (k < [this+4] (re-read)) }       (copies the old records)
//   elem = [this+8] + [this+4]*0x84 ; byte-copy item[4..0x83] -> elem[4..] ; return 0x004029D0(old)                                              (cdecl, 1 stack arg; entered with EAX = 0x80)
//
// The copies are forward byte loops (kept volatile so overlapping regions behave as in the original). 0x004DFA10 (allocate) and 0x004029D0 (free) are cdecl callees that dispatch through
// the allocator object at [0x006A8C58]; both mocked in the lab. Callee-EAX: 0x004029D0's result is returned and it is entered with EAX = 0x80 (preload thunk). The alloc-failure path
// (p == 0) is written as in the original but cannot be driven (the original then stores through page 0): see the report. Verified in the function lab
// (tests/lab/CSaveVector_CSelectedWeapon_AddItem.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,eaxIn ; push a ; call fn ; add esp,4      (cdecl callee with one stack arg that may return without writing EAX)
__declspec(naked) uint32_t __stdcall CSaveVector_AddItem_CdeclEax1(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
inline void CSaveVector_AddItem_Copy(uint8_t* dst, const uint8_t* src) {   // 0x80 bytes, forward, byte by byte
    volatile uint8_t* d = dst;
    const volatile uint8_t* s = src;
    for (uint32_t i = 0; i < 0x80; ++i) d[i] = s[i];
}
} // namespace

uint32_t __fastcall CSaveVector_CSelectedWeapon_AddItem(void* self, void* /*edx*/, void* item) {
    const int32_t cap = (int32_t)h2::rd<uint32_t>(self, 0);
    const int32_t cnt = (int32_t)h2::rd<uint32_t>(self, 4) + 1;
    h2::wr<uint32_t>(self, 4, (uint32_t)cnt);
    if (cnt < cap) {
        uint8_t* const elem = (uint8_t*)h2::rdp(self, 8) + (uint32_t)(cnt * 0x84);
        CSaveVector_AddItem_Copy(elem + 4, (const uint8_t*)item + 4);
        return (uint32_t)(uintptr_t)(elem + 0x84);
    }
    uint8_t* const old = (uint8_t*)h2::rdp(self, 8);
    const int32_t newcap = cap * 2;
    h2::wr<uint32_t>(self, 0, (uint32_t)newcap);
    uint8_t* p = (uint8_t*)h2::callCdecl<void*>(0x004DFA10, (uint32_t)(newcap * 0x84));
    if (p != nullptr) {
        int32_t n = newcap - 1;
        if (n >= 0) {
            uint32_t left = (uint32_t)n + 1u;
            uint8_t* q = p;
            do {
                h2::wr<uint32_t>(q, 0, 0x0065C850u);
                q += 0x84;
                --left;
            } while (left != 0);
        }
    }
    h2::wr<uint32_t>(self, 8, (uint32_t)(uintptr_t)p);
    int32_t c2 = (int32_t)h2::rd<uint32_t>(self, 4);
    if (c2 > 0) {
        uint32_t off = 0;
        const uint8_t* src = old + 4;
        int32_t k = 0;
        do {
            uint8_t* const dstb = (uint8_t*)h2::rdp(self, 8) + off;
            CSaveVector_AddItem_Copy(dstb + 4, src);
            c2 = (int32_t)h2::rd<uint32_t>(self, 4);
            ++k;
            off += 0x84;
            src += 0x84;
        } while (k < c2);
    }
    const int32_t c3 = (int32_t)h2::rd<uint32_t>(self, 4);
    uint8_t* const elem = (uint8_t*)h2::rdp(self, 8) + (uint32_t)(c3 * 0x84);
    CSaveVector_AddItem_Copy(elem + 4, (const uint8_t*)item + 4);
    return CSaveVector_AddItem_CdeclEax1(h2::resolveCall(0x004029D0), 0x80u, (uint32_t)(uintptr_t)old);
}

} // namespace h2::impl
