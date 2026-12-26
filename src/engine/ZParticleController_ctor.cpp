// ZParticleController constructor -- 0x00446730. Base constructor 0x00455100, clears a 0x1000-entry array (3 dwords of every 0x28-byte entry), sets the vtable, registers a
// string pair with the engine object ([g_pSysInterface+0x98]->0x004206E0), clears 0x400 bytes and allocates a 0x1C604-byte table filled with 0..63 and 0x40. Returns `this`.
//
//   ZParticleController* __thiscall ZParticleController_ctor(ZParticleController* this, uint32_t a, uint32_t b, uint32_t c);       // RET 0xC; EAX = this on every path
//
//   0x00455100(this, a, b, c)                                    // __thiscall, RET 0xC (pushed c, b, a); result ignored
//   for (i = 0; i < 0x1000; ++i) { this[0x1C+0x28*i] = this[0x20+0x28*i] = this[0x24+0x28*i] = 0; }      // `mov [eax-4],esi; mov [eax],esi; mov [eax+4],esi; add eax,0x28`
//   this[0x00] = 0x00644090                                       // vftable
//   eng = [g_pSysInterface (0x006A8C64)] -> [+0x98]               // global read ONCE, then the engine object (unchecked: a null pointer would fault in the original too)
//   r = 0x004206E0(eng, 0x0068559C, 0, 0x006855A8, 0x154)        // __thiscall, RET 16; the addresses are .data globals (gaddr); only AX of the result is kept
//   this[0x28420] (word) = (uint16_t)r                            // `mov word ptr [ebx+0x28420],ax`
//   memset(this+0x2801C, 0, 0x400)                                // `xor eax,eax; mov ecx,0x100; lea edi,[ebx+0x2801C]; rep stosd` (forward)
//   this[0x28422] = 0 (dword, overlapping the word's neighbour byte range 0x28422..0x28425);  this[0x28018] = 0
//   t = 0x004DFA10(0x1C604)                                       // __cdecl allocator (plain ret, `add esp,4`)
//   if (t) { for (ecx = 0, k = 0; ecx < 0x1C500; ecx += 0x714, ++k) t[0x1C500+4k] = ecx / 0x714 (the original's magic multiply: signed `imul` by 0x90ABCC03, +ecx, sar 10, +sign);
//            t[0x1C600] = 0x40; this[0x2841C] = t; }              // 64 entries 0..63 (the last ecx is 0x1BDEC; 64*0x714 == 0x1C500 ends the loop), then the 0x40 store is the 65th entry
//   else this[0x2841C] = 0
//
// EAX AT THE RET: `mov eax,ebx` = this, a full write on both paths (never a callee's EAX). The original builds an MSVC EH frame (`push -1; push 0x62CC88; fs:[0]`, trylevel 0 around
// the allocation and the stores after it): NOT observable, only the logic is reproduced (like ZActionArbiter_ctor.cpp).
// Mocked in the lab: 0x00455100 (base ctor), 0x004206E0, 0x004DFA10 (allocator; the NULL result IS driven: the original never dereferences it, it stores 0 instead).
// Unchecked by the lab: the real callees' register clobbering beyond the callee-saved set; the exact EH unwinding behaviour if the allocator or a callee throws.
// Verified in the function lab (tests/lab/ZParticleController_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleController_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x00455100, self, a, b, c);
    for (unsigned i = 0; i < 0x1000u; ++i) {
        wr<uint32_t>(self, 0x1Cu + 0x28u * i, 0u);
        wr<uint32_t>(self, 0x20u + 0x28u * i, 0u);
        wr<uint32_t>(self, 0x24u + 0x28u * i, 0u);
    }
    wr<uint32_t>(self, 0x00, 0x00644090u);
    void* const eng = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, reinterpret_cast<uint32_t>(h2::gaddr(0x0068559C)), 0u,
                                              reinterpret_cast<uint32_t>(h2::gaddr(0x006855A8)), 0x154u);
    wr<uint16_t>(self, 0x28420, static_cast<uint16_t>(r));
    for (unsigned i = 0; i < 0x100u; ++i) wr<uint32_t>(self, 0x2801Cu + 4u * i, 0u);
    wr<uint32_t>(self, 0x28422, 0u);
    wr<uint32_t>(self, 0x28018, 0u);
    void* const t = h2::callCdecl<void*>(0x004DFA10, 0x1C604u);
    if (t != nullptr) {
        uint32_t ecx = 0;
        uint32_t k = 0;
        do {
            const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(0x90ABCC03u)) * static_cast<int64_t>(static_cast<int32_t>(ecx));
            int32_t edx = static_cast<int32_t>(prod >> 32);                 // imul ecx: EDX = high dword
            edx += static_cast<int32_t>(ecx);                               // add edx,ecx
            edx >>= 10;                                                     // sar edx,10
            const uint32_t sign = static_cast<uint32_t>(edx) >> 31;         // mov eax,edx; shr eax,31
            edx += static_cast<int32_t>(sign);                              // add edx,eax
            wr<uint32_t>(t, 0x1C500u + 4u * k, static_cast<uint32_t>(edx));
            ecx += 0x714u;
            ++k;
        } while (ecx < 0x1C500u);                                           // cmp ecx,0x1C500; jc
        wr<uint32_t>(t, 0x1C600, 0x40u);
        wr<uint32_t>(self, 0x2841C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t)));
    } else {
        wr<uint32_t>(self, 0x2841C, 0u);
    }
    return base;
}

} // namespace h2::impl
