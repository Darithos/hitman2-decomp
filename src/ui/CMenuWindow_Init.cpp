// CMenuWindow_Init -- 0x0054BD70 -- menu window initialisation: default fields, then looks up four named resources through the manager at g_pSysInterface+0x189C (zeros when
// there is no manager), and calls 0x0054BEC0 when the string at [[this+0x6A]+0x1F] equals the string at 0x006928A8 (case-insensitively).
//
//   uint32_t __thiscall CMenuWindow_Init(void* this, uint32_t a1 /*unread*/, uint32_t a2 /*unread*/);   // RET 8; EAX = see below
//
//   [this+0x76] = [this+0x7A] = 1.0f (0x3F800000) ; [this+0x72] = 0 ; [this+0x7E] = 0 ; [this+0x82] = 0 ; [this+0x96] = 1 (byte) ; [this+0x97] = 0 (unaligned dword) ; [this+0x9B] = 0 (byte)
//   m = [[g_pSysInterface 0x006A8C64] + 0x189C]
//   if (m != 0) {
//       r = [this+0x86] = m.vf25(0x0068AE70)                                   (slot 0x64/4 = 25, 1 stack arg, RET 4)
//       [this+0x8A] = m.vf24(r, 0x0068AE64) ; [this+0x8E] = m.vf24([this+0x86], 0x0068AE58) ; [this+0x92] = m.vf24([this+0x86], 0x00691C74)   (slot 0x60/4 = 24, 2 stack args, RET 8)
//   } else { [this+0x86] = [this+0x8A] = [this+0x8E] = [this+0x92] = 0 }
//   c = 0x00619070([[this+0x6A]+0x1F], 0x006928A8)                              (__strcmpi, cdecl, 2 args)
//   if (c == 0) return 0x0054BEC0(this)                                         (thiscall, no args, RET 0; entered with EAX = 0)
//   return c
//
// Not reproduced: the original's two `lea eax,[esi+0x7E] ; lea ecx,[esp+4] ; cmp eax,ecx ; jz skip` aliasing checks against its own stack temporary (an inlined operator= with a
// local; they skip the store only when this+0x7E / this+0x82 equals the address of that local: impossible for a heap object, never taken). EAX: the strcmpi result when non-zero, else the
// 0x0054BEC0 result. Callee-EAX: vf25 is entered with EAX = the g_pSysInterface pointer; vf24 with EAX = the previous / [this+0x86] value (the results are stored in memory: preload
// thunks); 0x0054BEC0 with EAX = 0. receiver unknown slots 24 / 25 (manager object; mocked with the pops of the pushes: 8 / 4 bytes). Verified in the function lab
// (tests/lab/CMenuWindow_Init.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push a ; call [edx+0x64]       (slot 25, one stack arg)
__declspec(naked) uint32_t __stdcall CMenuWindow_Init_V25Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x64]
        ret  12
    }
}
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push b ; push a ; call [edx+0x60]       (slot 24, two stack args)
__declspec(naked) uint32_t __stdcall CMenuWindow_Init_V24Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x60]
        ret  16
    }
}
// mov ecx,this ; mov eax,eaxIn ; call fn     (thiscall without stack args that may return without writing EAX)
__declspec(naked) uint32_t __stdcall CMenuWindow_Init_CallEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CMenuWindow_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    h2::wr<uint32_t>(self, 0x76, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x7A, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x72, 0u);
    h2::wr<uint32_t>(self, 0x7E, 0u);
    h2::wr<uint32_t>(self, 0x82, 0u);
    h2::wr<uint8_t>(self, 0x96, 1);
    h2::wr<uint32_t>(self, 0x97, 0u);
    h2::wr<uint8_t>(self, 0x9B, 0);
    void* sys = h2::gp(0x006A8C64);
    void* m = h2::rdp(sys, 0x189C);
    if (m != nullptr) {
        uint32_t r = CMenuWindow_Init_V25Eax(m, (uint32_t)(uintptr_t)sys, 0x0068AE70u);
        h2::wr<uint32_t>(self, 0x86, r);
        m = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        r = CMenuWindow_Init_V24Eax(m, r, r, 0x0068AE64u);
        h2::wr<uint32_t>(self, 0x8A, r);
        sys = h2::gp(0x006A8C64);
        m = h2::rdp(sys, 0x189C);
        uint32_t f86 = h2::rd<uint32_t>(self, 0x86);
        r = CMenuWindow_Init_V24Eax(m, f86, f86, 0x0068AE58u);
        h2::wr<uint32_t>(self, 0x8E, r);
        m = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        f86 = h2::rd<uint32_t>(self, 0x86);
        r = CMenuWindow_Init_V24Eax(m, f86, f86, 0x00691C74u);
        h2::wr<uint32_t>(self, 0x92, r);
    } else {
        h2::wr<uint32_t>(self, 0x86, 0u);
        h2::wr<uint32_t>(self, 0x8A, 0u);
        h2::wr<uint32_t>(self, 0x8E, 0u);
        h2::wr<uint32_t>(self, 0x92, 0u);
    }
    void* const blk = h2::rdp(self, 0x6A);
    const uint32_t s1 = h2::rd<uint32_t>(blk, 0x1F);
    const uint32_t c = h2::callCdecl<uint32_t>(0x00619070, s1, 0x006928A8u);
    if (c != 0) return c;
    return CMenuWindow_Init_CallEax0(h2::resolveCall(0x0054BEC0), self, 0u);
}

} // namespace h2::impl
