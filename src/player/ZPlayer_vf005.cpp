// ZPlayer vtable slot 5 -- 0x0045BA30 -- save-game writer: write the player's persistent state to a ZSaveGame stream (after the base-class state of ZLNKWHANDS_vf005).
//
//   uint32_t __thiscall ZPlayer_vf005(ZPlayer* this, ZSaveGame* stream);        // RET 4; EAX = see below
//
//   r = callThis(0x00480790, this, stream);          // ZLNKWHANDS_vf005 (RET 4): base-class save, AL = success (the original tests only AL)
//   if ((r & 0xFF) == 0) return r;                   // EAX = the callee's whole result
//   then ONE `operator<<` call per field, all __thiscall on the stream (ECX = stream), RET 4, each returns the stream (`mov eax,esi`) and the original ignores it:
//       0x0042BDC0 (dword value), 0x0042BE00 (byte value, zero-extended to a dword argument), 0x0042BE80 (pointer to 12 bytes), 0x0042BEC0 (pointer to 36 bytes):
//       <<dword [0x43C], <<dword [0x440], <<byte [0x578], <<12 (this+0x591), <<12 (+0x5A1), <<36 (+0xA39), <<12 (+0xA5D), <<36 (+0xA69), <<12 (+0xA8D), <<36 (+0xA99), <<12 (+0xABD),
//       <<12 (+0xAC9), <<byte [0xAD5], <<dword [0xAD6] (unaligned), <<dword [0xADA], <<36 (+0xADE), <<12 (+0xB02), <<byte [0xB0E], <<byte [0xB0F], <<byte [0xB10], <<byte [0xB11],
//       <<dword [0xB22], <<dword [0xB26], <<dword [0xB2A], <<dword [0xB2E], <<12 (+0xB12), <<dword [0xB1E]
//   count = [this+0x9B5];                                                // dword at an odd offset; unsigned
//   if (count >= 1) {                                                    // `cmp eax,1; jc skip` on the value read BEFORE the loop
//       p = this + 0x9BD;  i = 1;
//       do { obj = [p];  if (obj) obj.vf13(stream);                      // vtable slot 13 (+0x34), __thiscall, 1 stack arg, result ignored; `[p]` is read afresh every iteration
//            count = [this+0x9B5];                                       // RE-READ after the call (the callee may change it)
//            ++i;  p += 4;
//       } while (i <= count);                                            // unsigned, against the re-read count
//   }
//   r = <<dword [0x9B1];   return (r & 0xFFFFFF00) | 1;                  // `mov al,1` after the last call: EAX bits 8..31 = that call's result (the stream, in the game)
//
// EAX AT THE RET: early path: the base call's result as is; main path: ((result of the last << call) & 0xFFFFFF00) | 1. Callee-EAX: 0x00480790 and the four << functions write EAX in full
// (tools/audit_callee_eax.py leaky=False; each ends `mov eax,esi`); the slot-13 targets (0x0043B970, 0x005AE1C0) are not leaky either and their result is dead.
// R2: no local is passed by address (the `push ecx; mov [eax],ecx` at 0x45BB05 only pushes the dword [this+0xAD6] as the argument).
// Unchecked by the lab: the real stream methods (vf4 writes) behind the << functions, the base save 0x00480790, the children's slot 13.
// Verified in the function lab (tests/lab/ZPlayer_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t outDword(const void* stream, const void* self, uintptr_t off) { return h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, off)); }
inline uint32_t outByte(const void* stream, const void* self, uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, off))); }
inline uint32_t out12(const void* stream, const uint8_t* self, uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE80, stream, A(self + off)); }
inline uint32_t out36(const void* stream, const uint8_t* self, uintptr_t off) { return h2::callThis<uint32_t>(0x0042BEC0, stream, A(self + off)); }
} // namespace

uint32_t __fastcall ZPlayer_vf005(void* self, void* /*edx*/, void* stream) {
    const uint8_t* const b = static_cast<const uint8_t*>(self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00480790, self, A(stream));
    if ((r0 & 0xFFu) == 0u) return r0;
    outDword(stream, self, 0x43C);
    outDword(stream, self, 0x440);
    outByte(stream, self, 0x578);
    out12(stream, b, 0x591);
    out12(stream, b, 0x5A1);
    out36(stream, b, 0xA39);
    out12(stream, b, 0xA5D);
    out36(stream, b, 0xA69);
    out12(stream, b, 0xA8D);
    out36(stream, b, 0xA99);
    out12(stream, b, 0xABD);
    out12(stream, b, 0xAC9);
    outByte(stream, self, 0xAD5);
    outDword(stream, self, 0xAD6);
    outDword(stream, self, 0xADA);
    out36(stream, b, 0xADE);
    out12(stream, b, 0xB02);
    outByte(stream, self, 0xB0E);
    outByte(stream, self, 0xB0F);
    outByte(stream, self, 0xB10);
    outByte(stream, self, 0xB11);
    outDword(stream, self, 0xB22);
    outDword(stream, self, 0xB26);
    outDword(stream, self, 0xB2A);
    outDword(stream, self, 0xB2E);
    out12(stream, b, 0xB12);
    outDword(stream, self, 0xB1E);
    uint32_t count = rd<uint32_t>(self, 0x9B5);
    if (count >= 1u) {
        uintptr_t p = 0x9BD;
        uint32_t i = 1u;
        do {
            const void* const obj = rdp(self, p);
            if (obj != nullptr) h2::vcall<uint32_t>(obj, 13, A(stream));
            count = rd<uint32_t>(self, 0x9B5);
            ++i;
            p += 4;
        } while (i <= count);
    }
    const uint32_t r = outDword(stream, self, 0x9B1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
