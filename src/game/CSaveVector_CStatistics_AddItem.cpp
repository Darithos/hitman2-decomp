// CSaveVector_CStatistics_AddItem -- 0x00555CB0 -- saveinv.cpp, CSaveVector<CStatistics>::AddItem(const CStatistics& item): the vector is { int cap (+0), int count (+4), CStatistics* data (+8) },
// element size 0xBC (vtable dword + 0x80 bytes + 0x38 bytes). count := count + 1 (n); when n < cap (signed) the item's bytes 4..0xBB are copied into data[n] (the vtable dword stays);
// otherwise cap := 2 * cap, a new array of cap elements is allocated (0x004DFA10, __cdecl operator new), each element's vtable set to 0x0065C848 (when the allocation is non-null),
// data := it, the first count elements are copied from the old array (bytes 4..0xBB each, count and data re-read on every pass), the item is copied into data[count], and the old
// array is freed (0x004029D0, __cdecl operator delete).
//
//   uint32_t __thiscall CSaveVector_CStatistics_AddItem(void* this, const void* item);   // RET 4
//   EAX: &data[n] (no growth), or the EAX of 0x004029D0 (callee-EAX: entered through a naked preload thunk with EAX = &data[count], as the original).
// The copies keep the original's order: a byte loop over bytes 4..0x83 (ascending), then the 0x38 bytes at +0x84 (`rep movsd` x 14, ascending).
// pad 0x00555D3F (1 byte, executed: `nop`), 0x00555D7A (6 bytes, executed: `lea ebx,[ebx]`) and 0x00555DEC (4 bytes, executed: `lea esp,[esp]`-type filler) are alignment filler before three loops, not reproduced.
// A null allocation leaves data = 0 and the copies then write through page 0 (the original's own fault); not driven.
// Verified in the function lab (tests/lab/CSaveVector_CStatistics_AddItem.cpp). Not hooked into the game. Size 375.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(target, eax, a): calls the __cdecl target(a) with EAX preloaded; returns its EAX.
__declspec(naked) uint32_t __stdcall CSaveVector_CStatistics_AddItem_FreeEax(uintptr_t /*t*/, uint32_t /*eax*/, uint32_t /*a*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  12
    }
}
void CSaveVector_CStatistics_AddItem_Copy(uint8_t* dst, const uint8_t* src) {
    for (uint32_t k = 4; k < 0x84; ++k) dst[k] = src[k];
    for (uint32_t k = 0x84; k < 0xBC; ++k) dst[k] = src[k];
}
} // namespace

uint32_t __fastcall CSaveVector_CStatistics_AddItem(void* self, void* /*edx*/, const void* item) {
    const int32_t cap = h2::rd<int32_t>(self, 0);
    uint8_t* const old = static_cast<uint8_t*>(h2::rdp(self, 8));
    const int32_t n = h2::rd<int32_t>(self, 4) + 1;
    h2::wr<int32_t>(self, 4, n);
    const uint8_t* const src = static_cast<const uint8_t*>(item);
    if (n < cap) {
        uint8_t* dst = old + static_cast<uint32_t>(n) * 0xBCu;
        CSaveVector_CStatistics_AddItem_Copy(dst, src);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
    }
    const int32_t ncap = cap * 2;
    h2::wr<int32_t>(self, 0, ncap);
    uint8_t* p = h2::callCdecl<uint8_t*>(0x004DFA10, static_cast<uint32_t>(ncap) * 0xBCu);
    if (p != nullptr) {
        for (int32_t k = 0; k < ncap; ++k) h2::wr<uint32_t>(p, static_cast<uint32_t>(k) * 0xBCu, 0x0065C848u);
    }
    h2::wr<uint32_t>(self, 8, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
    for (int32_t i = 0; i < h2::rd<int32_t>(self, 4); ++i) {
        uint8_t* d = static_cast<uint8_t*>(h2::rdp(self, 8)) + static_cast<uint32_t>(i) * 0xBCu;
        CSaveVector_CStatistics_AddItem_Copy(d, old + static_cast<uint32_t>(i) * 0xBCu);
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 4);
    uint8_t* dst = static_cast<uint8_t*>(h2::rdp(self, 8)) + cnt * 0xBCu;
    CSaveVector_CStatistics_AddItem_Copy(dst, src);
    return CSaveVector_CStatistics_AddItem_FreeEax(h2::resolveCall(0x004029D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst)),
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(old)));
}

} // namespace h2::impl
