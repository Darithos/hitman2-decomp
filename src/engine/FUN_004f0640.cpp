// FUN_004f0640 -- 0x004F0640 -- hm2scopecamera.cpp: look up an object by the id stored under the key 0x00684EB4, and when that object answers slot 115 (0x80200014) with
// true, hand the dword at the head of its current record (slot 9 -> [+8] -> 0x005BB0F0, when the record's byte +0x1C is set) to [this+0x6E]->vf157; else hand it 0.
//
//   uint32_t __thiscall FUN_004f0640(void* this);       // plain RET, no stack argument; EAX = the result of the last virtual call ([this+0x6E]->vf157)
//
//   o = 0x00422270([g_pSysInterface+0x98]);              // = that object + 0x1C4B
//   L = 0;  o->vf34(0x00684EB4, &L);                     // slot 34 (+0x88): an out-parameter lookup (L = a dword local, the original's `push ecx` slot)
//   p = 0x00424330([g_pSysInterface+0x98], L);           // g_pSysInterface re-read; thiscall RET 4 (0x00428470's `ret 4`)
//   v = 0;
//   if ((uint8_t)p->vf115(0x80200014)) {                 // slot 115 (+0x1CC), only AL is tested
//       q = p->vf9();  c = [q+8];                        // slot 9 (+0x24)
//       if (c && (rec = 0x005BB0F0(c)) && [rec+0x1C] (byte)) v = [rec];
//   }
//   return [this+0x6E]->vf157(v);                        // slot 157 (+0x274)
// The original's `jbe 0x004F06CD` (after `test cl,cl ; je`) is never taken (TEST clears CF, and ZF is 0 there): its target `xor edi,edi` (0x004F06CD, 2 bytes) is dead code.
// EAX AT THE RET: the vf157 result; that slot's receiver ([this+0x6E]) is of an unknown class and may return without writing EAX, so it is called through a naked preload
// thunk (FUN_004f0640_CallVf157) with the original's EAX at the call: the record pointer (path with v = [rec] and the byte-0 path), 0 (0x005BB0F0 returned 0), q
// (c == 0) or the vf115 result (AL == 0).
// Receivers unknown (slots 34, 115, 9, 157): pop counts from the original's frame: slot 34 pops its 2 pushes (the local L is read back at the same [esp+0xC] right after the
// call), 0x00424330 pops 1 (RET 4), and the epilogue pops edi/esi/ebx/ecx at the entry offsets on every path, so vf115 and vf157 pop their single pushes together (1 + 1 taken).
// No Ghidra function (main 4bdd4651: the tail target of 0x004F06E0); the authoritative listing is the capstone .asm.
// Verified in the function lab (tests/lab/FUN_004f0640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(obj, eaxIn, arg): ECX = obj, EAX = eaxIn, call [[obj]+0x274] (slot 157) with one stack argument; returns its EAX.
__declspec(naked) uint32_t __stdcall FUN_004f0640_CallVf157(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 12]
        call dword ptr [edx + 0x274]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004f0640(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const o = h2::callThis<void*>(0x00422270, h2::rdp(sys, 0x98));
    uint32_t L = 0;
    h2::vcall<uint32_t>(o, 34, h2::gaddr(0x00684EB4), &L);
    void* const p = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), L);
    uint32_t v = 0;
    uint32_t eaxAt;
    const uint32_t r = h2::vcall<uint32_t>(p, 115, 0x80200014u);
    if (static_cast<uint8_t>(r) == 0) {
        eaxAt = r;
    } else {
        void* const q = h2::vcall<void*>(p, 9);
        void* const cobj = h2::rdp(q, 8);
        if (cobj == nullptr) {
            eaxAt = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(q));
        } else {
            void* const rec = h2::callThis<void*>(0x005BB0F0, cobj);
            eaxAt = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
            if (rec != nullptr && h2::rd<uint8_t>(rec, 0x1C) != 0) v = h2::rd<uint32_t>(rec, 0);
        }
    }
    return FUN_004f0640_CallVf157(h2::rdp(self, 0x6E), eaxAt, v);
}

} // namespace h2::impl
