// FUN_004267b0 -- 0x004267B0 -- geombuffer.cpp: walk a bitmap of live 0x70-byte blocks (8 per bitmap byte, 0x380 bytes per byte), pass the tail of each flagged block's +0x50 chain to 0x004268C0,
// then write a terminator through the stream object.
//
//   uint32_t __thiscall FUN_004267b0(void* this, void* a);   // RET 4; EAX = the result of the final virtual call (stream slot 4), see below
//
//   X = [[g_pSysInterface + 0x98] + 0xAD8];  0x004268C0(this, a, [X+8]);  (0x00472240([this+0x14]): result unused)
//   a: {+0: stream object, +8: bitmap bytes pointer, +0xC: byte count}.
//   for (idx = 0; idx != [a+0xC] (re-read at the end of each pass; the whole walk is skipped when it is 0); ++idx, accum += 0x380) {
//       b = bitmap[idx];  if (b != 0) {
//           blk = 0x00472240([this+0x14]) + accum;
//           for (bit = 1; bit <= 0x80; bit <<= 1, blk += 0x70)
//               if ((b & bit) && !([blk+0x3C] & 0x04000000)) {
//                   last = blk; while ([last+0x50]) last = [last+0x50];            // the last block of the chain
//                   0x004268C0(this, a, last);                                      // __thiscall, 2 stack arguments, RET 8; result ignored
//                   b = bitmap[idx] (re-read: the callee may have cleared bits: `movzx edi,byte [ecx+eax]` with [a+8] re-read too)
//               } } }
//   stream = [a];  stream->vt[2](0xD);                                  // call [edx+8], one argument
//   dword v = 0xFFFFFFFF;  return [a]->vt[4](&v, 4);                    // call [eax+0x10], two arguments (pointer, byte count; RET 8); the stream is re-read from [a]
// EAX at the RET = the result of that last virtual call. Callee-EAX rule: the call enters with EAX = the stream's vtable pointer (`mov eax,[ecx]`), so it goes through a naked preload thunk
// (a slot that does not write EAX hands the vtable pointer back). The stream's class is unknown (a loaded argument field): slot 2 / slot 4 receivers unknown for the central audit.
// pad 004267FB(1 byte, skipped) + 004267FC(4 bytes: `lea esp,[esp]`, skipped): alignment before the loop head. `0x00472240` is a one-instruction getter (`mov eax,[ecx+4]`).
// g_pSysInterface (0x006A8C64) is read once. R2: the local passed by address is a single dword (`[esp+0x14]` inside the original's 0xC-byte frame: the callee writes at most 4 bytes through it).
// Verified in the function lab (tests/lab/FUN_004267b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call [[obj] + byteOff](p, n) with EAX preloaded = the vtable pointer (callee RET 8): mov ecx,obj ; mov eax,[ecx] ; push n ; push p ; call [eax+byteOff]
__declspec(naked) uint32_t __stdcall FUN_004267b0_WriteEax(void* /*obj*/, uint32_t /*byteOff*/, void* /*p*/, uint32_t /*n*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 20]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  edx, [edx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_004267b0(void* self, void* /*edx*/, void* a) {
    void* const sys = h2::gp(0x006A8C64);
    void* const X = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    h2::callThis<uint32_t>(0x004268C0, self, a, h2::rd<uint32_t>(X, 8));
    h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    if (h2::rd<uint32_t>(a, 0xC) != 0) {
        uint32_t idx = 0;
        uint32_t accum = 0;
        do {
            uint32_t b = h2::rd<uint8_t>(h2::rdp(a, 8), idx);
            if (b != 0) {
                uint8_t* blk = h2::callThis<uint8_t*>(0x00472240, h2::rdp(self, 0x14)) + accum;
                for (uint32_t bit = 1; bit <= 0x80u; bit <<= 1, blk += 0x70) {
                    if ((b & bit) == 0) continue;
                    if ((h2::rd<uint32_t>(blk, 0x3C) & 0x04000000u) != 0) continue;
                    void* last = blk;
                    while (h2::rdp(last, 0x50) != nullptr) last = h2::rdp(last, 0x50);
                    h2::callThis<uint32_t>(0x004268C0, self, a, last);
                    b = h2::rd<uint8_t>(h2::rdp(a, 8), idx);
                }
            }
            ++idx;
            accum += 0x380u;
        } while (idx != h2::rd<uint32_t>(a, 0xC));
    }
    h2::vcall<uint32_t>(h2::rdp(a, 0), 2, 0xDu);
    void* const stream = h2::rdp(a, 0);
    uint32_t terminator = 0xFFFFFFFFu;
    return FUN_004267b0_WriteEax(stream, 0x10, &terminator, 4u, h2::rd<uint32_t>(stream, 0));
}

} // namespace h2::impl
