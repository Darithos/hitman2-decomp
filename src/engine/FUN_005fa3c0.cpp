// FUN_005fa3c0 -- 0x005FA3C0 (enginedatabase.cpp) -- (re)open a stream object on a format description `fmt` and a source `src`:
// reset it (slot 16), store fmt / src, derive the channel count, block size and buffer size from the format tag, clear the 0x4028-byte
// buffer at +0x6B (rep stosd), and for a compressed format (tag bit 31 set) create the decoder through the owner's factory.
//
//   uint32_t __thiscall FUN_005fa3c0(void* this, const void* fmt, uint32_t src);   // RET 8
//   EAX: 1 (uncompressed: `mov al,1` over EAX = [this+0x61] = 1); 0 (decoder creation failed: `xor al,al` over EAX = 0);
//        (EAX of decoder slot 2 & 0xFFFFFF00) | 1 on success (`mov al,1` after the call: bits 8..31 are that callee's EAX).
//
// Fields (unaligned): +0x0C channels, +0x10 / +0x14 bytes per block, +0x20 / +0x65 / +0x68 / +0x69 / +0x6A flags (bytes),
// +0x21 decoder, +0x31 src, +0x49 fmt, +0x61 mode (3 compressed, 1 plain), +0x4093 / +0x4094 bytes, +0x4095 block size, +0x4099.
// fmt: +0x08 tag (bit 31 = compressed; low 31 bits 0x11 = ADPCM, 0x1000), +0x14 block size, +0x18, +0x20, +0x28 / +0x2C.
// Decoder: obj = *(*(this+8)+0x8061); d = obj->slot 1 (+0x04)(*(*(this+8)+0x802D), fmt+0x18, fmt+0x20, size) (pops 4: the original
// pushes EBP before the arguments and pops it right after the call); on success d+0x47 = this+0x67, d->slot 2 (+0x08)(2) (pops 1).
// Slot 16 (+0x40) of this takes no stack argument (no push before it; receiver unknown).
//
// Callee-EAX: the success path returns the decoder's slot 2 EAX in bits 8..31, so that call goes through the naked preload thunk
// FUN_005fa3c0_CallSlot2 (EAX = the decoder's vtable pointer, as `mov eax,[esi] ; ... ; call [eax+8]` leaves it).
// Null-handler block 0x005FA534..0x005FA54A (`mov ecx,[0x006643D4] ; mov eax,[ecx] ; call eax` / INT3) is reached only when the mode
// at +0x61 is not 1, 2 or 3, but this function itself stores 3 or 1 there on every path just before (no store in between touches
// +0x61..+0x64): it is unreachable, kept below for completeness (cov_waiver).
//
// Verified in the function lab (tests/lab/FUN_005fa3c0.cpp), full EAX compared.
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 2 ; call [eax+8]  -- EAX enters the slot as the vtable pointer, like the original
__declspec(naked) uint32_t __stdcall FUN_005fa3c0_CallSlot2(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 2
        call dword ptr [eax + 8]
        ret  4
    }
}
// mov eax,handler ; call eax  (the null-handler hook; unreachable here, see the header)
__declspec(naked) uint32_t __stdcall FUN_005fa3c0_CallHandler(uint32_t handler, uint32_t ecxv) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fa3c0(void* self, void* /*edx*/, uint8_t* fmt, uint32_t src) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(self, 16);
    h2::wr<uint8_t>(s, 0x65, 0);
    h2::wr<uint8_t>(s, 0x20, 0);
    h2::wr<uint32_t>(s, 0x49, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fmt)));
    h2::wr<uint32_t>(s, 0x31, src);
    if (static_cast<int32_t>(h2::rd<uint32_t>(fmt, 8)) < 0) {
        h2::wr<uint32_t>(s, 0x61, 3u);
        h2::wr<uint32_t>(s, 0x0C, 1u);
        const uint32_t tag = h2::rd<uint32_t>(fmt, 8) & 0x7FFFFFFFu;
        if (tag == 0x11) {
            const uint32_t div = h2::rd<uint32_t>(fmt, 0x28);
            if (div != 0)
                h2::wr<uint32_t>(s, 0x4095, ((0x2000u / div) * h2::rd<uint32_t>(fmt, 0x2C)) << 2);
            else
                h2::wr<uint32_t>(s, 0x4095, 0u);
        } else if (tag == 0x1000) {
            h2::wr<uint32_t>(s, 0x4095, h2::rd<uint32_t>(s, 4));
        } else {
            h2::wr<uint32_t>(s, 0x4095, 0x10000u);
        }
    } else {
        h2::wr<uint32_t>(s, 0x61, 1u);
        h2::wr<uint32_t>(s, 0x4095, h2::rd<uint32_t>(fmt, 0x14));
    }
    h2::wr<uint32_t>(s, 0x10, h2::rd<uint32_t>(s, 0x0C) * h2::rd<uint32_t>(s, 0x4095));
    h2::wr<uint8_t>(s, 0x6A, 1);
    h2::wr<uint8_t>(s, 0x68, 0);
    h2::wr<uint8_t>(s, 0x69, 1);
    h2::wr<uint32_t>(s, 0x21, 0u);
    std::memset(s + 0x6B, 0, 0x100A * 4);
    h2::wr<uint32_t>(s, 0x14, h2::rd<uint32_t>(s, 0x10));

    const int32_t mode = static_cast<int32_t>(h2::rd<uint32_t>(s, 0x61));
    if (mode > 0 && mode <= 2) return (static_cast<uint32_t>(mode) & 0xFFFFFF00u) | 1u;
    if (mode != 3) {                                             // unreachable (see the header)
        const uint32_t handler = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
        if (handler == 0) __debugbreak();
        return (FUN_005fa3c0_CallHandler(handler, h2::g<uint32_t>(0x006643D4)) & 0xFFFFFF00u) | 1u;
    }

    uint8_t* f = static_cast<uint8_t*>(h2::rdp(s, 0x49));
    h2::wr<uint32_t>(s, 0x4099, 0u);
    h2::wr<uint8_t>(s, 0x4093, 0);
    h2::wr<uint8_t>(s, 0x4094, 0);
    const uint32_t tag = h2::rd<uint32_t>(f, 8) & 0x7FFFFFFFu;
    const uint32_t size = (tag == 0x11) ? 0x2000u : (tag == 0x1000 ? 0x8000u : 0x10000u);
    const uint32_t a20 = h2::rd<uint32_t>(f, 0x20);
    uint8_t* owner = static_cast<uint8_t*>(h2::rdp(s, 8));
    const uint32_t a18 = h2::rd<uint32_t>(f, 0x18);
    const uint32_t a2d = h2::rd<uint32_t>(owner, 0x802D);
    void* factory = h2::rdp(owner, 0x8061);
    const uint32_t d = h2::vcall<uint32_t>(factory, 1, a2d, a18, a20, size);
    h2::wr<uint32_t>(s, 0x21, d);
    if (d == 0) {
        h2::wr<uint8_t>(s, 0x69, 0);
        h2::wr<uint8_t>(s, 0x68, 0);
        return 0u;
    }
    h2::wr<uint8_t>(reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(d)), 0x47, h2::rd<uint8_t>(s, 0x67));
    return (FUN_005fa3c0_CallSlot2(h2::rdp(s, 0x21)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
