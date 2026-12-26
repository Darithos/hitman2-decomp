// ZParticleBox vtable slot 110 -- 0x0044A190 -- load the particle box from a stream object and allocate its three runtime buffers.
//
//   uint32_t __thiscall ZParticleBox_vf110(ZParticleBox* this, ZStream* stream);     // RET 4; EAX = result of the LAST allocation (this+0x58)
//
// 0x0047E340(stream);                                         // __stdcall, 1 arg (a bare `ret 4`)
// stream.0x005C0150(this+0x20, 3); (this+0x3C, 3); (this+0x48, 3);       // __thiscall(ptr, count)
// v = { K/[this+0x20], K/[this+0x24], K/[this+0x28] } (K = float const at 0x0063B7E8, FDIV in x87, stored as float into a local vec3);
// 0x005C1F50(ECX = this+0x3C, EDX = &v); 0x005C1F50(ECX = this+0x48, EDX = &v);      // __fastcall-like (ecx, edx), plain RET
// if (AL(stream.0x005BF8E0()) == 2) stream.0x005C0150(this+0x18, 1);
// stream.0x005C0240(this+0x2C, 1);                           // a `jmp 0x005C0460` thunk, __thiscall(ptr, count), RET 8
// if (AL(0x005BF8E0) == 3) stream.0x005C0150(this+0x30, 1);
// stream.0x005C0150(this+0x30, 1); stream.0x005C0150(this+0x34, 1);
// if (AL(0x005BF8E0) == 3) { 0x005C0240(&tmp, 1); 3x 0x005C0150(&slot, 1); 0x005C0240(&tmp, 1); } else 0x005C06F0(&slot);      // &tmp / &slot are the scratch locals (the dead stack-argument slot is reused)
// stream.0x005C0240(this+0x38, 1);  stream.0x005BF900();     // result ignored (partial-EAX callee, overwritten below)
// p = alloc(0x80); [this+0x54] = p; zero 0x20 dwords at p; [p] = [this+0x2C]; [p+0x70] = 0; [p+0x78] = [this+0x18];
// n = [this+0x2C]; size = ([this+0x18] == K0 /*float at 0x0063B7F0, 0.0f*/) ? n << 5 : n * 3 << 4;        // FCOMP + `test ah,0x44; jnp`: equal -> n*32, otherwise (also unordered) n*48
// [[this+0x54] + 4] = alloc(size); [this+0x58] = alloc([this+0x2C] << 4);  return that last alloc result.      // alloc = 0x004DFA10 (__cdecl, 1 arg)
//
// Stack buffers (R2): the original has a 16-byte local area plus the dead argument slot; they are modelled as one 6-dword frame fr[]: fr[0] = scratch dword, fr[1..3] = the vec3, fr[5] = the argument slot
// (callees read at most one dword into fr[0]/fr[5]: count 1, and 0x005C06F0 stores one pointer).
// Callee-EAX: 0x005BF8E0 is only read through AL; 0x005BF900's result is overwritten; EAX at the RET is the result of the last 0x004DFA10 call (stored, returned unchanged).
// Verified in the function lab (tests/lab/ZParticleBox_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// out[0..2] = K / s[0x20..0x28]: the original's FLD [0x0063B7E8] ; FDIV [..] ; FSTP [..] sequence, kept in x87 (NaN payloads, precision control)
void ZParticleBox_vf110_recip(const uint8_t* s, uint32_t* out) {
    __asm {
        mov eax, s
        mov ecx, out
        fld dword ptr ds:[63B7E8h]
        fdiv dword ptr [eax + 20h]
        fstp dword ptr [ecx]
        fld dword ptr ds:[63B7E8h]
        fdiv dword ptr [eax + 24h]
        fstp dword ptr [ecx + 4]
        fld dword ptr ds:[63B7E8h]
        fdiv dword ptr [eax + 28h]
        fstp dword ptr [ecx + 8]
    }
}
void ZParticleBox_vf110_mulvec(void* ecx, const void* edx) {
    reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C1F50))(ecx, edx);
}
}

uint32_t __fastcall ZParticleBox_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint32_t fr[6] = {0, 0, 0, 0, 0, 0};
    h2::callStd<uint32_t>(0x0047E340, stream);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x20, 3u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x3C, 3u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x48, 3u);
    ZParticleBox_vf110_recip(s, &fr[1]);
    ZParticleBox_vf110_mulvec(s + 0x3C, &fr[1]);
    ZParticleBox_vf110_mulvec(s + 0x48, &fr[1]);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 2) h2::callThis<uint32_t>(0x005C0150, stream, s + 0x18, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, s + 0x2C, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3) h2::callThis<uint32_t>(0x005C0150, stream, s + 0x30, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x30, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x34, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3) {
        h2::callThis<uint32_t>(0x005C0240, stream, &fr[0], 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, &fr[5], 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, &fr[5], 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, &fr[5], 1u);
        h2::callThis<uint32_t>(0x005C0240, stream, &fr[0], 1u);
        h2::callThis<uint32_t>(0x005C0240, stream, s + 0x38, 1u);
    } else {
        h2::callThis<uint32_t>(0x005C06F0, stream, &fr[5]);
        h2::callThis<uint32_t>(0x005C0240, stream, s + 0x38, 1u);
    }
    h2::callThis<uint32_t>(0x005BF900, stream);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x80u);
    h2::wr<uint32_t>(self, 0x54, p);
    for (uint32_t i = 0; i < 0x20; ++i) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), i * 4, 0);
    void* pp = h2::rdp(self, 0x54);
    h2::wr<uint32_t>(pp, 0, h2::rd<uint32_t>(self, 0x2C));
    pp = h2::rdp(self, 0x54);
    h2::wr<uint32_t>(pp, 0x70, 0);
    pp = h2::rdp(self, 0x54);
    h2::wr<uint32_t>(pp, 0x78, h2::rd<uint32_t>(self, 0x18));
    uint32_t size;
    if (h2::rd<float>(self, 0x18) == h2::g<float>(0x0063B7F0)) size = h2::rd<uint32_t>(self, 0x2C) << 5;
    else { const uint32_t n = h2::rd<uint32_t>(self, 0x2C); size = (n + n * 2) << 4; }
    const uint32_t p2 = h2::callCdecl<uint32_t>(0x004DFA10, size);
    h2::wr<uint32_t>(h2::rdp(self, 0x54), 4, p2);
    const uint32_t size3 = h2::rd<uint32_t>(self, 0x2C) << 4;
    const uint32_t p3 = h2::callCdecl<uint32_t>(0x004DFA10, size3);
    h2::wr<uint32_t>(self, 0x58, p3);
    return p3;
}

} // namespace h2::impl
