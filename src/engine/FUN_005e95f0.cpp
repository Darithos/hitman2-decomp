// FUN_005e95f0 -- 0x005E95F0 -- vm_image_info.cpp: double the capacity of a WORD array (this: [this+0] = array pointer, [this+4] = element count, used both as the old count and, at the end, as the NEW
// count): allocates 4 * count bytes with 0x005D4FD0 (cdecl, one argument, plain RET), copies `count` words from the old array, frees the old array with 0x005F4400 (cdecl, one argument, plain
// RET) and stores 2 * count into [this+4].
//
//   uint32_t __thiscall FUN_005e95f0(void* this);        // plain RET, no stack argument; EAX = what 0x005F4400 returns (callee-EAX rule: EAX at that call = the loop counter)
//
//   old = [this];  n = [this+4];  n2 = n * 2;                       // edi = 2n (`shl edi,1`)
//   [this] = alloc(n2 * 2);                                          // `lea eax,[edi+edi]`: 4n bytes
//   for (i = 0; i < [this+4]; ++i) [this][i] = old[i];                // word copy, [this] and [this+4] RE-READ every round (unsigned `jc`); skipped when [this+4] == 0
//   free(old);                                                       // EAX at the call = i (the original's counter), preloaded through a naked thunk (the callee may leave EAX untouched)
//   [this+4] = n2;
//   return <result of free>;
// EBX/ESI/EDI are saved by the original. The free function 0x005F4400 returns the result of a virtual call or a tail jump into the heap, so EAX can be the preloaded counter (partial writes
// possible): the call goes through CallCdeclEax. Convention from the asm: ECX read first (`mov esi,ecx`), no stack argument, plain RET. Verified in the function lab
// (tests/lab/FUN_005e95f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005e95f0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr, eaxPre, a): calls the (lab-resolvable) CDECL function `addr` with ONE stack argument `a` and EAX = eaxPre at the call; returns the callee's EAX unchanged.
__declspec(naked) uint32_t __stdcall FUN_005e95f0_CallCdeclEax(uintptr_t /*addr*/, uint32_t /*eaxPre*/, uint32_t /*a*/) {
    __asm {
        push dword ptr [esp + 4]
        call FUN_005e95f0_Resolve
        add  esp, 4
        mov  edx, eax
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e95f0(void* self, void* /*edx*/) {
    const uint32_t old = h2::rd<uint32_t>(self, 0);
    const uint32_t n2 = h2::rd<uint32_t>(self, 4) << 1;
    const uint32_t blk = h2::callCdecl<uint32_t>(0x005D4FD0, n2 + n2);
    h2::wr<uint32_t>(self, 0, blk);
    uint32_t i = 0u;
    if (h2::rd<uint32_t>(self, 4) != 0u) {
        do {
            const uint32_t dst = h2::rd<uint32_t>(self, 0);
            const uint16_t w = h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(old)), i * 2u);
            h2::wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), i * 2u, w);
            const uint32_t cnt = h2::rd<uint32_t>(self, 4);
            ++i;
            if (!(i < cnt)) break;
        } while (true);
    }
    const uint32_t r = FUN_005e95f0_CallCdeclEax(0x005F4400, i, old);
    h2::wr<uint32_t>(self, 4, n2);
    return r;
}

} // namespace h2::impl
