// FUN_005b1f30 -- 0x005B1F30 -- ccom.cpp: find the ENABLED record whose name equals `name`, DISABLE it (flag byte at +4 = 0) and return true
//
//   uint32_t __thiscall FUN_005b1f30(CCom* this, const char* name, uint32_t len);    // RET 8; EAX = AL 1 on a match (call result 0 in the upper bits: EAX = 1), else AL = 0 over the upper bits the loop left (see below)
//
//   this +0x08 = buffer of records, this +0x0C = byte size of that buffer. Record at offset o: +0 u32 record size, +4 u8 enabled flag, +5 u32 name length (with NUL), +0x11 name bytes.
//   if (len == 0) len = strlen(name) + 1;                              (`or ecx,-1; xor eax,eax; repne scasb; not ecx; dec ecx; mov ebp,ecx; inc ebp`)
//   eax = this->0xC; esi = 0; edi = 0;
//   if (eax != 0) do { esi = this->8; size = [esi+edi]; flag = byte [esi+edi+4]; esi += edi; edi += size;                (this->8 re-read every pass)
//                      if (flag != 0 && [esi+5] == len) { eax = FUN_00619100(name, esi + 0x11, len);  if (eax == 0) goto found; }       // __cdecl (a, b, n): memcmp-like, 0 = equal
//                    } while (edi < this->0xC);                                                                                      // unsigned `jc`, this->0xC re-read
//   return eax & 0xFFFFFF00 (`xor al,al`);  found:  byte [esi+4] = 0; return 1;      (`mov al,1`; EAX was the call result 0)
//
// EAX bits 8..31 (R1, partial write by `xor al,al` / `mov al,1`): eax tracks the original's register exactly: [this+0xC] after the load, with AL replaced by each record's flag byte (upper bits kept),
// replaced as a whole by every FUN_00619100 result. On a match the call result is 0, so EAX = 1; with no match the upper bits are the last such value, AL = 0.
// 0x00619100 is a __cdecl callee (plain RET, 3 stack args; the caller does `add esp,0xC`): h2::callCdecl.
// Verified in the function lab (tests/lab/FUN_005b1f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b1f30(void* self, void* /*edx*/, uint32_t name, uint32_t len) {
    uint32_t ebp = len;
    if (ebp == 0u) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(name));
        uint32_t n = 0u;
        while (p[n] != 0u) ++n;
        ebp = n + 1u;
    }
    uint32_t eax = h2::rd<uint32_t>(self, 0x0C);
    uint32_t esi = 0u;
    uint32_t edi = 0u;
    if (eax != 0u) {
        do {
            esi = h2::rd<uint32_t>(self, 0x08);
            const void* const rec = reinterpret_cast<const void*>(static_cast<uintptr_t>(esi + edi));
            const uint32_t size = h2::rd<uint32_t>(rec, 0);
            const uint8_t flag = h2::rd<uint8_t>(rec, 4);
            eax = (eax & 0xFFFFFF00u) | flag;
            esi += edi;
            edi += size;
            if (flag != 0u && h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(esi)), 5) == ebp) {
                eax = h2::callCdecl<uint32_t>(0x00619100, name, esi + 0x11u, ebp);
                if (eax == 0u) goto found;
            }
        } while (edi < h2::rd<uint32_t>(self, 0x0C));
    }
    return eax & 0xFFFFFF00u;
found:
    h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(esi)), 4, 0u);
    return 1u;
}

} // namespace h2::impl
