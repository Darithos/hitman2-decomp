// ZAllocMany::vf174 -- 0x00422490 -- serialise twelve fields of this through vf4 of the stream object: vf4(this + off, 4) for each of 0x0C, 0x08, 0x10, 0x20, 0x24, 0x14, 0x18, 0x1C, 0x48, 0x3C, 0x28, 0x5E.
// (0x00422490 is also the entry in slot 4 of ~240 other vtables in the image; ZAllocMany is the one class the tables list it under, at slot 174.)
//
//   uint32_t __thiscall ZAllocMany_vf174(ZAllocMany* this, void* stream);                              // RET 4; AL = 1, bits 8..31 = see below (it was `bool` until 2026-10-11)
//
// for (off in {0x0C, 0x08, 0x10, 0x20, 0x24, 0x14, 0x18, 0x1C, 0x48, 0x3C, 0x28, 0x5E}) stream.vf4(this + off, 4);  return true;
//
// EAX AT THE RET (callee-leak fix, HOOKED in the played set): the original ends `pop edi ; mov al,1 ; pop esi ; ret 4`, so only AL is written and bits 8..31 are what the
// LAST vf4 call left. A vf4 that returns without writing EAX (a bare `ret 8` such as the stub 0x0047E180 that fills slot 4 of the vtable at 0x0063B698, the one right before ZSaveGame's
// 0x0063B6C4; the audit lists 0x0047E340 and 0x005ADF70 as other candidates) hands back the EAX it was called with. The streams seen so far (ZSaveGame::Add 0x0042AE50 -> 0x0042AAD0,
// ZLoadGame 0x0042BA50) do write EAX, so this is defensive, but the receiver's class is not fixed by the tables. Nothing but the call itself touches EAX between the last two calls, so:
//   11th call (this+0x28): EAX at the call = `lea eax,[edi+0x28]` = this+0x28;      12th call (this+0x5E): EAX at the call = the 11th call's result (no write in between).
// The results of calls 1..10 are all overwritten by the next `lea eax,..`, so those stay plain vcalls. Calls 11 and 12 go through a naked thunk (ZAllocMany_vf174_CallThisEax2) that loads
// ECX, EAX and the two stack arguments like the original (the vtable slot is read right before each call, like the original's `mov edx,[esi]`).
// The result is therefore (EAX after the 12th call & 0xFFFFFF00) | 1; it is a uint32_t, not a bool.
//
// Verified in the function lab (tests/lab/ZAllocMany_vf174.cpp), full EAX compared; the slot-4 mock is a naked EAX pass-through that sometimes returns without writing EAX,
// sometimes writes only AL, sometimes a full EAX.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZAllocMany_vf174_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZAllocMany_vf174(void* self, void* /*edx*/, void* stream) {
    static const unsigned kOffsets[10] = {0x0C, 0x08, 0x10, 0x20, 0x24, 0x14, 0x18, 0x1C, 0x48, 0x3C};
    for (int i = 0; i < 10; ++i) h2::vcall<void>(stream, 4, static_cast<const void*>(static_cast<const uint8_t*>(self) + kOffsets[i]), 4u);
    const uint32_t p28 = u32(self) + 0x28u;
    uint32_t eax = ZAllocMany_vf174_CallThisEax2(rd<uint32_t>(rdp(stream, 0), 4u * 4u), u32(stream), p28, p28, 4u);                    // EAX at the call = this+0x28
    eax = ZAllocMany_vf174_CallThisEax2(rd<uint32_t>(rdp(stream, 0), 4u * 4u), u32(stream), eax, u32(self) + 0x5Eu, 4u);                // EAX at the call = the previous result
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
