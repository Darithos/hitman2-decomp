// ZLIGHT vtable slot 110 -- 0x00442B80 -- read the light's property record from a property stream: skip / read the typed values and set bit 2 of this->0x18 from the last value read.
//
//   uint32_t __thiscall ZLIGHT_vf110(ZLIGHT* this, void* stream);                  // RET 4; EAX = the value of this->0x18 after the update (the bare-RET callee 0x00404C80 hands it back)
//
// 0x0047E340(stream)                                (__stdcall, a bare `ret 4` stub; result unused)
// if (AL(0x005BF8E0(stream)) == 1) {                (__thiscall, no args: AL = type byte of the current record; only AL is tested)
//     o  = this.vf9();                              (slot 9 (0x24), no args; the only target 0x0043EDE0 starts with `mov ecx,[ecx+8] ; mov eax,[ecx+0x50]`: it writes EAX first thing)
//     r  = o.vf113(&zs, 1);                         (slot 113 (0x1C4), args (&zs, 1) (RET 8); the only target 0x0043C550 ends in MOV EAX,ESI: full EAX; zs = 0x80-byte ZString local)
//     0x005B3060(r);  0x005B28D0(&zs);              (c_str helper on the vf113 result, then the ZString destructor on the local; results unused)
//     0x005C0150(stream, &P1, 1);  0x005C0150(stream, &P2, 1);            (__thiscall on the stream, RET 8: read 1 float into a frame slot)
//     if (AL(0x005BF8E0(stream)) == 3) { 0x005C0460(stream, &P3, 1);  0x005C0150(stream, &P4, 1); }     // 0x005C0460 reads 1 int
//     else { 0x005C0150(stream, &P4, 1);  0x005C0460(stream, &P5, 1);  0x005C0460(stream, &P6, 1);  0x005C0460(stream, &P7, 1); }
// }
// 0x005C0460(stream, &P8, 1);  0x005C0460(stream, &P9, 1);  0x005C0460(stream, &P10, 1);
// 0x005BF900(stream);                               (__thiscall, no args; result unused: it is overwritten below)
// f = this[0x18] & ~4;  this[0x18] = f;  if (P10 != 0) { f |= 4;  this[0x18] = f; }            (P10 is the last int read; this[0x18] is read AFTER the stream calls; the two stores are in this order)
// return 0x00404C80(this[8]) with EAX = f;          (a bare `ret` in the exe: it hands back the EAX it was called with, so EAX = f)
//
// EAX AT THE RET: 0x00404C80 is a bare RET (a known pass-through callee): the original returns the EAX it called it with, f (this->0x18 as just stored), in full. The call therefore goes through a
// naked thunk that loads ECX = this[8] and EAX = f first (ZLIGHT_vf110_CallEax0), and the lab mock is a naked pass-through that sometimes returns without writing EAX. Every other call result is ignored or only
// tested as AL (0x005BF8E0), or is a pointer that comes from a callee that writes EAX itself first thing (slot 9: 0x0043EDE0) or ends in `mov eax,esi` (slot 113: 0x0043C550).
// Frame: the original reserves 0xA8 bytes of locals (E-0xB4 .. E-0x0C): ten dword slots at +0x00 (P4), +0x04 (P10), +0x08 (P5), +0x0C (P6), +0x10 (P7), +0x14 (P3), +0x18 (P8), +0x1C (P2), +0x20 (P9),
// +0x24 (P1), then the 0x80-byte ZString zs at +0x28; the layout is reproduced with one 0xA8-byte array (the lab compares all the out pointers relative to each other).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZLIGHT_vf110.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLIGHT_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLIGHT_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t frame[0xA8];                                       // the original's locals: ten dword slots, then the 0x80-byte ZString (see the header)
    uint8_t* const p10 = frame + 0x04;
    for (unsigned i = 0; i < sizeof frame; ++i) frame[i] = 0;  // (the original's slots hold junk until a callee writes them; only P10 is read back, and every path writes it)
    h2::callStd<uint32_t>(0x0047E340, stream);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 1u) {
        const void* const o = h2::vcall<const void*>(self, 9);
        const uint32_t r = h2::vcall<uint32_t>(o, 113, static_cast<const void*>(frame + 0x28), 1u);
        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
        h2::callThis<uint32_t>(0x005B28D0, static_cast<const void*>(frame + 0x28));
        h2::callThis<uint32_t>(0x005C0150, stream, static_cast<const void*>(frame + 0x24), 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, static_cast<const void*>(frame + 0x1C), 1u);
        if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u) {
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x14), 1u);
            h2::callThis<uint32_t>(0x005C0150, stream, static_cast<const void*>(frame + 0x00), 1u);
        } else {
            h2::callThis<uint32_t>(0x005C0150, stream, static_cast<const void*>(frame + 0x00), 1u);
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x08), 1u);
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x0C), 1u);
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x10), 1u);
        }
    }
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x18), 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(frame + 0x20), 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<const void*>(p10), 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    uint32_t f = h2::rd<uint32_t>(self, 0x18) & 0xFFFFFFFBu;
    const uint32_t last = h2::rd<uint32_t>(p10, 0);
    h2::wr<uint32_t>(self, 0x18, f);
    if (last != 0u) {
        f |= 4u;
        h2::wr<uint32_t>(self, 0x18, f);
    }
    return ZLIGHT_vf110_CallEax0(h2::resolveCall(0x00404C80), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(self, 0x8))), f);
}

} // namespace h2::impl
