// ZTRACKLNKHM2 vtable slot 401 ("HitZoneClass") -- 0x0050BCF0 -- classifies the hit-zone id of a hit record and stores the zone class in result->0x28 (and vf272's value in result->0x20).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf401(ZTRACKLNKHM2* this, Result* res /*a1*/, Hit* hit /*a2*/, uint32_t a3);   // RET 0xC; EAX = (cl - 1), see below
//
//   frame = 16-byte local region; out = frame + 2 (14 bytes), vec = frame + 4 (12 bytes, overlapping `out`);  slot = the stack slot of the argument a2 used as a local (see below)
//   p = this.vf217(out, hit+8, hit+0x14);                    // [vtable+0x364], 3 stack args (RET 12): the callee writes through `out` (up to 14 bytes) and returns a pointer
//   slot = (a2 & 0xFFFF0000) | *(uint16_t*)p;                // `mov ax,[eax]` ... `mov [esp+0x24],ax`: ONLY THE LOW WORD of the stack slot that holds the argument a2 is overwritten
//   res->0x20 = this.vf272(&slot, hit->0x20 /*byte, zero-extended*/, a3);   // [vtable+0x440] (= 0x0050C270, RET 12): the first argument is the ADDRESS OF THE ARGUMENT SLOT; result stored in full
//   vec = { hit->0x08, hit->0x0C, hit->0x10 };               // three dwords, re-read after the call, copied to frame+4
//   this.vf36(&vec);                                         // [vtable+0x90], one argument, result dead
//   cls = this.vf165(&vec);                                  // [vtable+0x294], one argument, the FULL EAX is compared
//   cl = (cls == 0x11 || 0x2B <= cls <= 0x39) ? 0x11 : (uint8_t)slot;     // signed compares; `slot` is RE-READ here (the vf272 callee had its address)
//   if (cls == 0x15 || 0x1C <= cls <= 0x2A) cl = 0x15;
//   res->0x28 = { cl 1 -> 2, 2 -> 1, 5 -> 3, 6 -> 5, 8 -> 4, 9 -> 6, 0x11 -> 0x11, 0x15 -> 0x15, everything else (incl. cl = 0, 3, 4, 7, > 0x15) -> 0 };   // jump table: byte table at 0x0050BE68 + dword table at 0x0050BE44, index cl-1 (unsigned, <= 0x14)
//   return cl - 1;                                           // `xor eax,eax; mov al,cl; dec eax`: a full write, on every path (cl = 0 gives 0xFFFFFFFF)
//
// NOTE the Ghidra decompile is wrong about the argument roles (the hit record is the SECOND argument, the result object the FIRST) and about the callees' stack arguments: the asm is authoritative.
// Stack-slot subtleties kept: (1) `slot` is a local copy of a2 whose ADDRESS is passed to vf272 (the original uses the argument's own stack slot); the callee may write it and the original reads its low byte
// back afterwards, so the variable is volatile-accessed after the call. (2) `out` is frame+2 with 14 bytes of room up to the end of the 16-byte region (the original's `sub esp,0x10`); the vector copy
// reuses frame+4..+0xF.
// Callee-EAX: vf217 returns a pointer that is dereferenced, vf272 / vf165 results are stored / compared in full: their targets (ZTRACKLNKHM2 is the only holder; slots 217 = 0x00470AD0 RET 12,
// 272 = 0x0050C270 RET 12, 36 = 0x004651B0 RET 4 (tail jump to 0x0043D0D0), 165 = 0x0047CDD0 RET 4) are all non-leaky per tools/audit_callee_eax.py (vf272 = ZTRACKLNKHM2_vf272, whose every ret writes EAX in
// full), so plain vcalls reproduce the EAX the original gets.
// Unchecked by the lab: the real callees (mocked; the lab mocks of slots 217/272 write the whole frame/slot regions they are given); the stack position of `slot` relative to a3 (the original's slot is
// directly below a3 in the caller's frame: a callee writing past 4 bytes would hit a3 there).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf401.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf401(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    alignas(4) uint8_t frame[0x10];
    volatile uint32_t slot = a2;                                                  // the argument's own stack slot in the original
    void* const res = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    const void* const hit = reinterpret_cast<const void*>(static_cast<uintptr_t>(a2));
    const uint32_t outA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 2));
    const uint32_t p = h2::vcall<uint32_t>(self, 217, outA, a2 + 8u, a2 + 0x14u);
    const uint32_t word = h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
    const uint32_t b20 = h2::rd<uint8_t>(hit, 0x20);
    slot = (slot & 0xFFFF0000u) | word;
    const uint32_t slotA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&slot));
    const uint32_t r = h2::vcall<uint32_t>(self, 272, slotA, b20, a3);
    h2::wr<uint32_t>(res, 0x20, r);
    const uint32_t v2 = h2::rd<uint32_t>(hit, 0x10);                              // eax = [edi+8]
    const uint32_t v0 = h2::rd<uint32_t>(hit, 0x08);                              // ecx = [edi]
    const uint32_t v1 = h2::rd<uint32_t>(hit, 0x0C);                              // edx = [edi+4]
    h2::wr<uint32_t>(frame, 12, v2);
    h2::wr<uint32_t>(frame, 4, v0);
    h2::wr<uint32_t>(frame, 8, v1);
    const uint32_t vecA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 4));
    h2::vcall<uint32_t>(self, 36, vecA);
    const int32_t cls = static_cast<int32_t>(h2::vcall<uint32_t>(self, 165, vecA));
    uint32_t cl;
    if (cls == 0x11 || (cls >= 0x2B && cls <= 0x39)) cl = 0x11u;
    else cl = static_cast<uint8_t>(slot);
    if (cls == 0x15 || (cls >= 0x1C && cls <= 0x2A)) cl = 0x15u;
    uint32_t val;
    switch (cl) {
        case 1: val = 2u; break;
        case 2: val = 1u; break;
        case 5: val = 3u; break;
        case 6: val = 5u; break;
        case 8: val = 4u; break;
        case 9: val = 6u; break;
        case 0x11: val = 0x11u; break;
        case 0x15: val = 0x15u; break;
        default: val = 0u; break;
    }
    h2::wr<uint32_t>(res, 0x28, val);
    return cl - 1u;
}

} // namespace h2::impl
