// FUN_005b1e40 -- 0x005B1E40 -- ccom.cpp: copy the name of the `index`-th ENABLED record of this record list into `dst` (NUL-terminated); report an error through the global handler when it does not fit.
//
//   uint32_t __thiscall FUN_005b1e40(CCom* this, char* dst, int cap, uint32_t index);    // RET 0xC
//
//   this +0x08 = buffer of records, this +0x0C = its byte size. Record at offset o: +0 u32 size, +4 u8 enabled flag, +5 u32 name length, +0x11 name bytes.
//   total = this->0xC; eax = 0;   if (total == 0) -> not found.
//   base = this->8 (read once); do { rec = base + eax; eax += [rec]; if ([rec+4] != 0) { if (index == 0) goto found; index--; } } while (eax < total);      (unsigned `jc`)
//   not found: return eax & 0xFFFFFF00           (`xor al,al` over the running offset sum; 0 when total == 0)
//   found:     len = [rec+5]; if (len + 1 > cap)   (signed `jle` skips)  { call the handler: ECX = [0x006643D4] (= 0x006A8C88, the address of the handler-pointer global), EAX = [ECX], NO stack args;
//                                                                         EAX == 0 -> INT3 (the null-handler path) and then continues }
//              copy len bytes rec+0x11 -> dst (`rep movsd` len/4 dwords, `rep movsb` len&3); dst[[rec+5]] = 0 (length re-read after the copy);
//              return (dst & 0xFFFFFF00) | 1          (`mov eax,[esp+0x10]` ... `mov al,1`: bits 8..31 of EAX are the dst pointer's)
//
// The handler is called after `MOV EAX,[ECX]` with ECX = the global's address and nothing pushed (thiscall, no argument); its result is unused (EAX is reloaded from the stack afterwards).
// cov_waiver: the INT3 at 0x005B1E8E (handler pointer null) is not driven (it would trap); mine executes __debugbreak() on that path.
// Globals: 0x006643D4 is an .rdata constant (= 0x006A8C88); the handler-pointer global 0x006A8C88 is declared by the test (non-null: a mock).
// Verified in the function lab (tests/lab/FUN_005b1e40.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b1e40(void* self, void* /*edx*/, uint32_t dst, int32_t cap, uint32_t index) {
    const uint32_t total = h2::rd<uint32_t>(self, 0x0C);
    uint32_t eax = 0u;
    uint32_t rec = 0u;
    if (total != 0u) {
        const uint32_t base = h2::rd<uint32_t>(self, 0x08);
        uint32_t idx = index;
        do {
            rec = base + eax;
            eax += h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0);
            if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 4) != 0u) {
                if (idx == 0u) goto found;
                --idx;
            }
        } while (eax < total);
    }
    return eax & 0xFFFFFF00u;
found:
    {
        const void* const r = reinterpret_cast<const void*>(static_cast<uintptr_t>(rec));
        if (static_cast<int32_t>(h2::rd<uint32_t>(r, 5) + 1u) > cap) {
            const uint32_t pg = h2::g<uint32_t>(0x006643D4);
            const uint32_t handler = h2::g<uint32_t>(pg);
            if (handler != 0u) h2::callThis<uint32_t>(handler, reinterpret_cast<const void*>(static_cast<uintptr_t>(pg)));
            else __debugbreak();
        }
        const uint32_t n = h2::rd<uint32_t>(r, 5);
        volatile const uint32_t* s32 = reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(rec + 0x11u));
        volatile uint32_t* d32 = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(dst));
        for (uint32_t k = n >> 2; k != 0u; --k) *d32++ = *s32++;
        volatile const uint8_t* s8 = reinterpret_cast<volatile const uint8_t*>(s32);
        volatile uint8_t* d8 = reinterpret_cast<volatile uint8_t*>(d32);
        for (uint32_t k = n & 3u; k != 0u; --k) *d8++ = *s8++;
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), h2::rd<uint32_t>(r, 5), 0u);
        return (dst & 0xFFFFFF00u) | 1u;
    }
}

} // namespace h2::impl
