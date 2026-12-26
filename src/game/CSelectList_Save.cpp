// CSelectList_Save -- 0x0055AA90 -- selectlist.cpp: write a select list to a save stream. Clears bit 6 of this[8]; writes the dwords this[0x72], [0x76], [0x82], [0x7A], [0xCE], [0xD2],
// [0xD6], [0xDA], [0xDE], [0xE2] with 0x0042BDC0 (stream << uint32, thiscall RET 4) and the bytes this[0x12A], [0x12B], [0x12C], [0x12D], [0x12E], [0x130] (zero-extended) with 0x0042BE00
// (stream << uint8, thiscall RET 4); for i < this[0x106] (signed, re-read after every element): stream << 0x00424310([g_pSysInterface+0x98], ((uint32_t*)(this+0x86))[i]) (handle -> id,
// thiscall RET 4); n = (this+0x9E)->vf5() (+0x14, the embedded list object, no argument); stream << n; for j < n: stream->vf4(this->vf54(n - j - 1), 0x48) (+0xD8 one argument, +0x10 two
// arguments: Write(record, 0x48)). Returns true in AL.
//
//   uint32_t __thiscall CSelectList_Save(void* this, void* stream);   // RET 4
//   EAX AT THE RET: `mov al,1` over the last call's EAX: n <= 0: the 0x0042BDC0 result (it always returns the stream: `mov eax,esi`); else the LAST stream->vf4 result, entered with the
//   vf54 result in EAX (vf54 itself entered with n - j - 1 in EAX): both virtual calls go through the naked preload thunks below (callee-EAX rule), so a callee that leaves EAX hands back
//   the same value as in the original.
//
// Readable C++ (loops as loops). The original's alignment filler inside the size: `lea esp,[esp]` at 0x0055AB9C (4 bytes) and `lea ebx,[ebx]` at 0x0055ABEA (6 bytes), both EXECUTED once
// (they precede the loop heads, in the fall-through), not reproduced (no effect). receiver unknown slots 5 / 54 / 4 (pops 0 / 1 / 2, from the original's stack balance and 0x0042BDC0's own
// `call [eax+0x10]` with two pushes). Globals: 0x006A8C64 (pointer) read once per element.
// Verified in the function lab (tests/lab/CSelectList_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __cdecl(fn, ecx, eax, a1): call fn (__thiscall, one stack argument, RET 4) with ECX and EAX preloaded; returns the callee's EAX.
__declspec(naked) uint32_t __cdecl CSelectList_Save_CallEax1(uintptr_t /*fn*/, void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret
    }
}
// __cdecl(fn, ecx, eax, a1, a2): the same with two stack arguments (RET 8).
__declspec(naked) uint32_t __cdecl CSelectList_Save_CallEax2(uintptr_t /*fn*/, void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, dword ptr [esp + 20]
        call dword ptr [esp + 12]
        ret
    }
}
uint32_t CSelectList_Save_Put32(void* stream, uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, stream, v); }
uint32_t CSelectList_Save_Put8(void* stream, uint8_t v) { return h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)v); }
} // namespace

uint32_t __fastcall CSelectList_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t first = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 0x8, flags & ~0x40u);
    CSelectList_Save_Put32(stream, first);
    static const uint32_t kDwords[] = {0x76, 0x82, 0x7A, 0xCE, 0xD2, 0xD6, 0xDA, 0xDE, 0xE2};
    for (uint32_t off : kDwords) CSelectList_Save_Put32(stream, h2::rd<uint32_t>(self, off));
    static const uint32_t kBytes[] = {0x12A, 0x12B, 0x12C, 0x12D, 0x12E, 0x130};
    for (uint32_t off : kBytes) CSelectList_Save_Put8(stream, h2::rd<uint8_t>(self, off));
    for (int i = 0; i < h2::rd<int32_t>(self, 0x106); ++i) {
        const uint32_t handle = h2::rd<uint32_t>(self, 0x86 + 4 * i);
        void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        CSelectList_Save_Put32(stream, h2::callThis<uint32_t>(0x00424310, engine, handle));
    }
    void* list = static_cast<uint8_t*>(self) + 0x9E;
    const int32_t n = (int32_t)h2::vcall<uint32_t>(list, 5);
    uint32_t last = CSelectList_Save_Put32(stream, (uint32_t)n);
    for (int32_t j = 0; j < n; ++j) {
        const uint32_t idx = (uint32_t)(n - j - 1);
        const uint32_t rec = CSelectList_Save_CallEax1(h2::rd<uintptr_t>(h2::rdp(self, 0), 54 * 4), self, idx, idx);
        last = CSelectList_Save_CallEax2(h2::rd<uintptr_t>(h2::rdp(stream, 0), 4 * 4), stream, rec, rec, 0x48);
    }
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
