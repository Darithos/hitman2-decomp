// ZCameraOverlay vtable slot 82 -- 0x004481E0 -- read the texture size from an engine lookup, then allocate and initialise a (this+0x88 * this+0x8C) array of 0x44-byte cells.
//
//   uint32_t __thiscall ZCameraOverlay_vf082(ZCameraOverlay* this);     // plain RET (no stack args); EAX = pointer just past the last initialised cell (or the array if it is empty)
//
// A = [[0x006A8C64] + 0x18A0];                                // g_pSysInterface (pointer global, read unchecked) -> object A (pointer field, used unchecked)
// arg = [[this+8] + 0x68];
// rect = [A+0x18].vf52(arg);                                  // vtable +0xD0, __thiscall, ONE stack arg (RET 4); receiver = [A+0x18] (any class)
// if (rect != 0) { this->0x78 = (float)(uint16)rect[+0xC];  this->0x7C = (float)(uint16)rect[+0xE]; }    // movzx + FILD dword + FSTP float: exact for 0..65535
// n = this->0x8C * this->0x88;                                // imul, 32-bit wrap
// hdr = 0x004DFA10(8);  this->0x84 = hdr;  hdr[0] = n;  hdr = this->0x84 (re-read);  hdr[4] = 0;          // 0x004DFA10 is __cdecl, one stack arg (the allocator)
// arr = 0x004DFA10(n * 0x44);  this->0x84[4] = arr;           // this->0x84 is RE-READ before this store
// p = this->0x84->4 (re-read);                                // = arr
// for (i = 0; i < n; ++i, p += 0x44) { cell: +0,+4,+8 = 0; +0x2C,+0x30 = 5.0f; +0xC,+0x10 = 0; +0x14 = 1.0f; +0x18 = 0; +0x1C,+0x20 = 1.0f; +0x24 = 0; +0x28 = 1.0f; +0x34..+0x40 = -1 }
// return p;                                                   // EAX is the walking pointer (arr + 0x44*n; arr when n == 0)
//
// EAX AT THE RET: arr + 0x44 * n (32-bit), computed from the second allocation's result as RE-READ from memory (arr itself when n == 0).
// Callee-EAX: [A+0x18].vf52's result is used as a pointer and compared with 0 as a full EAX; the original has EAX = arg at the call (`mov eax,[eax+0x68]` ... `push eax`), so a
// slot that returns without writing EAX hands back arg: the call goes through a naked thunk preloading ECX = receiver, EAX = arg (the lab mock sometimes returns its entry EAX).
// 0x004DFA10 (cdecl): on both paths it loads/writes EAX itself before anything else (mov eax,[ecx] / and eax,0x1FFFFFFF), so a plain call keeps its result; tools/audit_callee_eax.py
// does not flag it (same finding as ZSaveGame_Alloc). The allocation results are stored in memory and re-read, exactly like the original.
// x87: FILD dword / FSTP float of a 0..65535 value is exact at every precision control, so plain float conversions equal it; no status word is used.
// Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/ZCameraOverlay_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCameraOverlay_vf082_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* bitsPtr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZCameraOverlay_vf082(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const objA = h2::rdp(sys, 0x18A0);
    const uint32_t arg = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    const void* const recv = h2::rdp(objA, 0x18);
    const uint32_t vt = h2::rd<uint32_t>(recv, 0);
    const uint32_t fn = h2::rd<uint32_t>(bitsPtr(vt), 0xD0);
    const uint32_t rect = ZCameraOverlay_vf082_CallEax1(fn, ptrBits(recv), arg, arg);
    if (rect != 0) {
        h2::wr<float>(self, 0x78, static_cast<float>(static_cast<int32_t>(h2::rd<uint16_t>(bitsPtr(rect), 0xC))));
        h2::wr<float>(self, 0x7C, static_cast<float>(static_cast<int32_t>(h2::rd<uint16_t>(bitsPtr(rect), 0xE))));
    }
    uint32_t n = h2::rd<uint32_t>(self, 0x8C);
    n *= h2::rd<uint32_t>(self, 0x88);
    const uint32_t hdr = h2::callCdecl<uint32_t>(0x004DFA10, 8u);
    h2::wr<uint32_t>(self, 0x84, hdr);
    h2::wr<uint32_t>(bitsPtr(hdr), 0, n);
    h2::wr<uint32_t>(h2::rdp(self, 0x84), 4, 0u);
    const uint32_t arr = h2::callCdecl<uint32_t>(0x004DFA10, n * 0x44u);
    h2::wr<uint32_t>(h2::rdp(self, 0x84), 4, arr);
    uint32_t p = h2::rd<uint32_t>(h2::rdp(self, 0x84), 4);
    if (n != 0) {
        do {
            void* const cell = bitsPtr(p);
            h2::wr<uint32_t>(cell, 0x00, 0u);
            h2::wr<uint32_t>(cell, 0x04, 0u);
            h2::wr<uint32_t>(cell, 0x08, 0u);
            h2::wr<uint32_t>(cell, 0x2C, 0x40A00000u);
            h2::wr<uint32_t>(cell, 0x30, 0x40A00000u);
            h2::wr<uint32_t>(cell, 0x0C, 0u);
            h2::wr<uint32_t>(cell, 0x10, 0u);
            h2::wr<uint32_t>(cell, 0x14, 0x3F800000u);
            h2::wr<uint32_t>(cell, 0x18, 0u);
            h2::wr<uint32_t>(cell, 0x1C, 0x3F800000u);
            h2::wr<uint32_t>(cell, 0x20, 0x3F800000u);
            h2::wr<uint32_t>(cell, 0x24, 0u);
            h2::wr<uint32_t>(cell, 0x28, 0x3F800000u);
            h2::wr<uint32_t>(cell, 0x34, 0xFFFFFFFFu);
            h2::wr<uint32_t>(cell, 0x38, 0xFFFFFFFFu);
            h2::wr<uint32_t>(cell, 0x3C, 0xFFFFFFFFu);
            h2::wr<uint32_t>(cell, 0x40, 0xFFFFFFFFu);
            p += 0x44;
        } while (--n != 0);
    }
    return p;
}

} // namespace h2::impl
