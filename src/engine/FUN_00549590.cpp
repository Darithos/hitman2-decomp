// FUN_00549590 -- 0x00549590 -- inventorymenu.cpp: selection handler of the inventory menu. Asks the menu window [this+0x6E] (its slot 71, a message with a string id from
// 0x004206E0) for the selected item handle `cell`; when there is one: b1 = 0x00549E50(cell), b2 = 0x00549E90(cell) (IsSMG); when 0x00549DA0(cell) != 0, or b1 and this[0x1B0],
// or b2 and this[0x1B1] is already set: this[0x19A] = 0x00441300([[sys+0x98]+0xAD8]; this[0x192]) and return that. Otherwise 0x00441300(..; this[0x18A]) (result unused),
// sets this[0x1B0] / this[0x1B1] for b1 / b2, sends the second message (slot 71 with the handle), copies the item's name ([GeomRefToPtr(cell[0])+4], or "" 0x00684A94) into a new
// string buffer of the memory manager [0x006A8C58] (vf2(len+1)), turns the buffer into a string handle (vf7 / the range-checked function pointer [mm+8] / vf41 + buf[-4]),
// hands it to the sub-object at this+0x1B4 (its slot 1), increments this[0x1A6] and returns RefreshItemView 0x0054A1B0(this).
//
//   uint32_t __thiscall FUN_00549590(void* this);   // plain RET, no stack argument (ECX read first)
//   EAX AT THE RET: 0 (no handle: `test eax,eax ; jz` on the zero handle), the 0x00441300 result (callee-EAX: preloaded with this[0x192], the EAX at the call), or the 0x0054A1B0
//   result (callee-EAX: preloaded with the incremented this[0x1A6], the EAX at the call). 0x00441300 tail-jumps through a vtable and 0x0054A1B0 returns 0x00545BA0's EAX: both can
//   leave EAX unwritten, hence the naked preload thunks.
//
// Calls: 0x004206E0 (__thiscall on [g_pSysInterface+0x98], four arguments, RET 16); slot 71 of [this+0x6E] (+0x11C): THREE arguments (the first push `&cell` / `cell` is made BEFORE
// 0x004206E0 and is the third argument of slot 71: a nested call, `win->vf71(this[0x13A], 0x004206E0(...), &cell)`); the slot pops 3 by the original's stack balance (receiver unknown
// slot 71: the window object's class is not known here). The vtable of [this+0x6E] is read BEFORE 0x004206E0 and the object pointer re-read after it, as in the original.
// 0x00549E50 / 0x00549E90 take one argument (RET 4) and do not read ECX (the original loads ECX = this anyway; so do we); 0x00549DA0 __thiscall RET 4; 0x00441300 RET 4 (ECX =
// [[sys+0x98]+0xAD8]); 0x00424330 GeomRefToPtr __thiscall RET 4. Memory manager [0x006A8C58]: slot 2 (+0x08, one argument: alloc), slot 7 (+0x1C, one argument: buf), slot 41 (+0xA4,
// one argument); `call eax` through [mm+8] with ECX = buf and no stack argument (pops 0; its result is the handle: entered with EAX = the function pointer, as in the original);
// the sub-object at this+0x1B4: slot 1 (+0x04, one argument). Receivers unknown slots 2 / 7 / 41 / 1 (pops 1 / 1 / 1 / 1 from the original's stack balance).
// The inlined strlen (`repne scasb`) and the byte copy loop are written as C++ loops; the name pointer is read twice (before and after the allocation) like the original.
// pad 005496FE(2 bytes `mov edi,edi`, executed) is not reproduced. The `buf == 0` test after the copy (0x0054970A) can only be reached after the copy has written through page 0.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read 5 times, unchecked), 0x006A8C58 (memory manager pointer, read 3 times on the main path, unchecked).
// Verified in the function lab (tests/lab/FUN_00549590.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = eaxIn, one stack argument, call target (lab-resolvable direct callee)
__declspec(naked) uint32_t __stdcall FUN_00549590_CallEax1(uintptr_t /*target*/, void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
// ECX = obj, EAX = eaxIn, no stack argument
__declspec(naked) uint32_t __stdcall FUN_00549590_CallEax0(uintptr_t /*target*/, void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// `mov ecx,buf ; call eax` with EAX = the function pointer itself
__declspec(naked) uint32_t __stdcall FUN_00549590_CallFp(uintptr_t /*fp*/, void* /*buf*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00549590(void* self, void* /*edx*/) {
    uint8_t* const p = (uint8_t*)self;
    uint32_t cell;
    void* const sys = h2::gp(0x006A8C64);
    {
        void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys, 0x98), 0x00691660u, 0u, 0x006922A0u, 0x2E1u);
        void* const win = h2::rdp(self, 0x6E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, h2::rd<uint32_t>(self, 0x13A), r, &cell);
    }
    if (cell == 0) return 0u;
    const uint8_t b1 = (uint8_t)h2::callThis<uint32_t>(0x00549E50, self, cell);
    const uint8_t b2 = (uint8_t)h2::callThis<uint32_t>(0x00549E90, self, cell);
    if (h2::callThis<uint32_t>(0x00549DA0, self, cell) != 0 || (b1 != 0 && h2::rd<uint8_t>(self, 0x1B0) != 0) || (b2 != 0 && h2::rd<uint8_t>(self, 0x1B1) != 0)) {
        void* const o = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
        const uint32_t a = h2::rd<uint32_t>(self, 0x192);
        const uint32_t v = FUN_00549590_CallEax1(h2::resolveCall(0x00441300), o, a, a);
        h2::wr<uint32_t>(self, 0x19A, v);
        return v;
    }
    {
        const uint32_t a = h2::rd<uint32_t>(self, 0x18A);
        FUN_00549590_CallEax1(h2::resolveCall(0x00441300), h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8), a, a);   // EAX = the argument at the call, as in the original
    }
    if (b1 != 0) h2::wr<uint8_t>(self, 0x1B0, 1);
    if (b2 != 0) h2::wr<uint8_t>(self, 0x1B1, 1);
    {
        const uint32_t c = cell;
        void* const sys2 = h2::gp(0x006A8C64);
        void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys2, 0x98), 0x006916F8u, 0u, 0x006922A0u, 0x2EEu);
        void* const win = h2::rdp(self, 0x6E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, h2::rd<uint32_t>(self, 0x13E), r, c);
    }
    uint32_t handle;
    {
        const uint32_t ref = h2::rd<uint32_t>((void*)(uintptr_t)cell, 0);
        void* const g = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
        const char* s = (const char*)h2::rdp(g, 4);
        if (s == nullptr) s = (const char*)(uintptr_t)0x00684A94u;
        uint32_t n = 0;
        while (s[n] != 0) ++n;
        void* const mm = h2::gp(0x006A8C58);
        char* const buf = (char*)h2::vcall<void*>(mm, 2, n + 1);
        const char* t = (const char*)h2::rdp(g, 4);
        if (t == nullptr) t = (const char*)(uintptr_t)0x00684A94u;
        char* d = buf;
        char ch;
        do {
            ch = *t++;
            *d++ = ch;
        } while (ch != 0);
        if (buf == nullptr) {
            handle = 0;
        } else if (h2::vcall<uint32_t>(h2::gp(0x006A8C58), 7, buf) != 0) {
            handle = 0;
        } else {
            void* const mm2 = h2::gp(0x006A8C58);
            const uint32_t fp = h2::rd<uint32_t>(mm2, 8);
            const uint32_t b = (uint32_t)(uintptr_t)buf;
            if (fp != 0 && h2::rd<uint32_t>(mm2, 0xC) <= b && b < h2::rd<uint32_t>(mm2, 0x10)) {
                handle = FUN_00549590_CallFp(fp, buf);
            } else {
                if (h2::rd<uint32_t>(buf, -4) == 0) h2::vcall<uint32_t>(mm2, 41, buf);
                handle = h2::rd<uint32_t>(buf, -4);
            }
        }
    }
    h2::vcall<uint32_t>(p + 0x1B4, 1, handle);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x1A6) + 1;
    h2::wr<uint32_t>(self, 0x1A6, cnt);
    return FUN_00549590_CallEax0(h2::resolveCall(0x0054A1B0), self, cnt);
}

} // namespace h2::impl
