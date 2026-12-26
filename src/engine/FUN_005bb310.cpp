// FUN_005bb310 -- 0x005BB310 -- zbasegeom.cpp: geometry method (no arguments): re-evaluates the object after a change -- clears flag bits through 0x005BBFA0, refreshes the cached link [this+0x64], notifies the child [this+0x54],
// recurses over the child's sibling list and finally calls 0x005BAA80. (The result is not meaningful; EAX at the RET is the last value written, reproduced exactly below.)
//   f = [this+0x3C];  if (!(f & 0x400)) return;  parent = [this+0x50];  if ([parent+0x3C] & 0x400) return;                      (parent is dereferenced unchecked)
//   0x005BBFA0(this, 0, 0x400) (thiscall, 2 args, RET 8);  f = [this+0x3C];
//   if (!(f & 0x200C00) && (f & 0x40000)) {
//        if ([this+0x64] == 0 && (f & 0xFF) != 0) { p = [this+0x50];  if (p) p = [p+0x54];  o = 0x005BDAC0([p+8]) (thiscall on [p+8], RET 0);  if (o) [this+0x64] = o->vf191(this) (+0x2FC, 1 arg) }
//        0x005BE4D0(this) (thiscall, RET 0) }
//   c = [this+0x54];  if (c) c->vf10(1) (+0x28, 1 arg);
//   c = [this+0x54];  flags = c ? [[c+0xC]+0x23] : 0x200002;
//   if ((flags & 0x100000) && (n = [c+0x50])) do { next = [n+0x60];  0x005BB310(n) (the recursion: thiscall, no args, RET 0);  n = next } while (next);
//   if (!([this+0x3C] & 0x200C00)) 0x005BAA80(this, 0) (thiscall, 1 arg, RET 4)
//
//   uint32_t __thiscall FUN_005bb310(void* this);   // plain RET
//   EAX AT THE RET (all 32 bits are compared by the lab): ((f >> 10) with AL = ~AL) when bit 0x400 of [this+0x3C] is clear; [parent+0x3C] when the parent has bit 0x400; else the result of the last of: 0x005BAA80, the last
//   recursion result, [this+0x54] (the child pointer, `mov eax,[esi+0x54]`): tracked in `eax` below.
//   receiver unknown slots 191 / 10. No globals. Direct calls 0x005BBFA0 / 0x005BDAC0 / 0x005BE4D0 / 0x005BB310 / 0x005BAA80 via h2::callThis: all read ECX (and the stack) on entry, none reads EDX before writing it (disassembled).
//   Callee-EAX rule (r1225 repair, audit 4): 0x005BAA80 (FUN_005baa80, an entryEax row) can return without writing EAX, handing back the EAX it had at the call = the
//   `eax` tracked here ([this+0x54] or the last recursion result). So that call goes through FUN_005bb310_CallEax1, which loads ECX = this and EAX = eax before it.
//   Not driven: [this+0x50] == 0 and the case [this+0x50] -> [+0x54] == 0 at the 0x005BDAC0 call (both fault in the original too).
// Verified in the function lab (tests/lab/FUN_005bb310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn (callee pops 4)  -- for an original __thiscall callee with one stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_005bb310_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005bb310(void* self, void* /*edx*/) {
    const uint32_t sh = h2::rd<uint32_t>(self, 0x3C) >> 10;
    uint32_t eax = (sh & ~0xFFu) | (~sh & 0xFFu);                                // shr eax,0xa ; not al
    if ((sh & 1u) == 0) return eax;
    void* const parent = h2::rdp(self, 0x50);
    eax = h2::rd<uint32_t>(parent, 0x3C);
    if ((eax & 0x400u) != 0) return eax;
    h2::callThis<uint32_t>(0x005BBFA0, self, 0u, 0x400u);
    eax = h2::rd<uint32_t>(self, 0x3C);
    if ((eax & 0x200C00u) == 0 && (eax & 0x40000u) != 0) {
        if (h2::rd<uint32_t>(self, 0x64) == 0 && (eax & 0xFFu) != 0) {
            void* p = h2::rdp(self, 0x50);
            if (p != nullptr) p = h2::rdp(p, 0x54);
            eax = h2::callThis<uint32_t>(0x005BDAC0, h2::rdp(p, 0x8));
            if (eax != 0) {
                eax = h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 191, self);
                h2::wr<uint32_t>(self, 0x64, eax);
            }
        }
        h2::callThis<uint32_t>(0x005BE4D0, self);
    }
    void* const c0 = h2::rdp(self, 0x54);
    if (c0 != nullptr) h2::vcall<uint32_t>(c0, 10, 1u);
    void* const c = h2::rdp(self, 0x54);
    eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c));
    uint32_t flags;
    if (c != nullptr) flags = h2::rd<uint32_t>(h2::rdp(c, 0xC), 0x23);
    else flags = 0x200002u;
    if ((flags & 0x100000u) != 0) {
        void* n = h2::rdp(c, 0x50);
        if (n != nullptr) {
            void* next;
            do {
                next = h2::rdp(n, 0x60);
                eax = h2::callThis<uint32_t>(0x005BB310, n);
                n = next;
            } while (next != nullptr);
        }
    }
    if ((h2::rd<uint32_t>(self, 0x3C) & 0x200C00u) == 0)
        eax = FUN_005bb310_CallEax1(h2::resolveCall(0x005BAA80), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax, 0u);
    return eax;
}

} // namespace h2::impl
