// FUN_005f1aa0 -- 0x005F1AA0 -- sound.cpp (vtable method, vtable 0x00661C10): (re)create the sound buffer of a source: release the old buffer (vf27), clear this+0x63BD / +0x63B9, re-initialise
// the source with 0x005FA3C0(a1, a2), then ask the sound device (the object [[this+8]+0xA274]) for a new buffer with the format taken from the descriptor [this+0x49]: vf19 when this+0x31 == 1,
// otherwise vf14, four stack arguments. Returns 1 in AL when a buffer came back, 0 otherwise.
//
//   uint32_t __thiscall FUN_005f1aa0(void* this, uint32_t a1, uint32_t a2);       // RET 8; ECX = this is read first (`mov esi,ecx`)
//
//   if ((old = [this+0x63BD])) old.vf27();                       // `call [vt+0x6C]`, no argument; the result is ignored
//   [this+0x63BD] = 0;  [this+0x63B9] = 0;  0x005FA3C0(this /*ECX*/, a1, a2);        // __thiscall, two stack arguments (RET 8)
//   d = [this+0x49];  fmt = [d+0x10]; len = [d+0xC]; extra = [d+0x1C];  dev = [[this+8]+0xA274];
//   if (fmt == 4) fmt = 0x10;
//   r = ([this+0x31] == 1) ? dev.vf19([this+0x10], len, fmt, extra) : dev.vf14([this+0x10], len, fmt, extra);   // [vt+0x4C] / [vt+0x38], four stack arguments
//   [this+0x63BD] = r;
//   if (r) return (r & 0xFFFFFF00) | 1;                          // `mov al,1`: the upper 24 bits of EAX are the callee's result
//   0x00629620();  r2 = 0x00629630();  return r2 & 0xFFFFFF00;   // `xor al,al`: two parameterless __cdecl getters (`mov eax,[0x006CD4B4]` / `mov eax,0x006CD370`, plain RET): EAX = 0x006CD370 with AL cleared
//
// EAX AT THE RET: bits 8..31 of the vcall result (success) / of 0x00629630's result (failure); AL = 1 / 0. Callee-EAX rule: the two device calls go through naked preload thunks (EAX at the call = the
// first argument [this+0x10] on the vf19 path, and the descriptor word [d+0x1C] on the vf14 path: the original's EAX, as the callee may return without writing EAX). Slots 19 / 14 of the device
// (receiver unknown: not in data/vtables_raw.json), slot 27 of the old buffer. 0x00629620 / 0x00629630 write EAX on every path (read in their asm). No globals touched by this function itself.
// Verified in the function lab (tests/lab/FUN_005f1aa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = dev ; mov eax,eaxIn ; push d ; push c ; push b ; push a ; call [vtable+0x4C]
__declspec(naked) uint32_t __stdcall F1AA0_Call19(void* /*dev*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 24]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 4Ch]
        ret  24
    }
}
__declspec(naked) uint32_t __stdcall F1AA0_Call14(void* /*dev*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 24]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 38h]
        ret  24
    }
}
} // namespace

uint32_t __fastcall FUN_005f1aa0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const old = h2::rdp(self, 0x63BD);
    if (old != nullptr) h2::vcall<uint32_t>(old, 27);
    h2::wr<uint32_t>(self, 0x63BD, 0u);
    h2::wr<uint32_t>(self, 0x63B9, 0u);
    h2::callThis<uint32_t>(0x005FA3C0, self, a1, a2);
    void* const d = h2::rdp(self, 0x49);
    uint32_t fmt = h2::rd<uint32_t>(d, 0x10);
    const uint32_t len = h2::rd<uint32_t>(d, 0xC);
    void* const eng = h2::rdp(self, 8);
    const uint32_t extra = h2::rd<uint32_t>(d, 0x1C);
    if (fmt == 4u) fmt = 0x10u;
    const uint32_t kind = h2::rd<uint32_t>(self, 0x31);
    void* const dev = h2::rdp(eng, 0xA274);
    uint32_t r;
    if (kind == 1u) {
        const uint32_t first = h2::rd<uint32_t>(self, 0x10);
        r = F1AA0_Call19(dev, first, len, fmt, extra, first);
    } else {
        const uint32_t first = h2::rd<uint32_t>(self, 0x10);
        r = F1AA0_Call14(dev, first, len, fmt, extra, extra);
    }
    h2::wr<uint32_t>(self, 0x63BD, r);
    if (r != 0u) return (r & 0xFFFFFF00u) | 1u;
    h2::callCdecl<uint32_t>(0x00629620);
    const uint32_t r2 = h2::callCdecl<uint32_t>(0x00629630);
    return r2 & 0xFFFFFF00u;
}

} // namespace h2::impl
