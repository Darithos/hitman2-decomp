// FUN_0042d0b0 -- 0x0042D0B0 -- remove the entry `idx` of a pointer array that is kept as {array at this+0x20, count at this+0x1C} (zboneparticle.cpp): the record rec = array[idx]
// is looked up with GeomRefToPtr (0x00424330 on the engine object [g_pSysInterface+0x98], argument rec+0x10); when that geometry exists its virtual method 0x278 (slot 158) is called
// with (this+8, rec+0xC); then rec+0x10 = 0, the count is decremented, array[idx] = array[count] (the last entry moves into the hole) and array[count] = rec (the record parks behind the end).
//
//   uint32_t __thiscall FUN_0042d0b0(void* this, uint32_t idx);   // RET 4; EAX = the NEW count (this+0x1C, re-read after the swap), full
//
// vcall: `push [rec+0xC] ; push [this+8] ; mov ecx,obj ; call [edx+0x278]`: two stack arguments, the original's epilogue is ESP-relative (pop edi/esi/ebx), so the slot must pop 2 for the
// original itself to work; receiver class unknown (geometry returned by GeomRefToPtr), slot 158 read at offset 0x278 of the object's own vtable (no stored-vtable reference here).
// 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470` (thiscall, one argument). Globals: g_pSysInterface 0x006A8C64 read once, first (pointer, unchecked).
// Verified in the function lab (tests/lab/FUN_0042d0b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042d0b0(void* self, void* /*edx*/, uint32_t idx) {
    void* const sys = h2::gp(0x006A8C64);
    void* const arr0 = h2::rdp(self, 0x20);
    void* const rec = h2::rdp(arr0, idx * 4u);
    void* const eng = h2::rdp(sys, 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, h2::rd<uint32_t>(rec, 0x10));
    if (obj != nullptr) {
        const uint32_t a = h2::rd<uint32_t>(rec, 0x0C);
        const uint32_t b = h2::rd<uint32_t>(self, 0x08);
        h2::vcall<uint32_t>(obj, 158, b, a);                    // slot 0x278 / 4; the last pushed argument ([this+8]) is the first
    }
    h2::wr<uint32_t>(rec, 0x10, 0u);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x1C) - 1u;
    h2::wr<uint32_t>(self, 0x1C, cnt);
    void* const arr1 = h2::rdp(self, 0x20);
    const uint32_t last = h2::rd<uint32_t>(arr1, cnt * 4u);
    h2::wr<uint32_t>(arr1, idx * 4u, last);
    const uint32_t eax = h2::rd<uint32_t>(self, 0x1C);
    void* const arr2 = h2::rdp(self, 0x20);
    h2::wr<uint32_t>(arr2, eax * 4u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));
    return eax;
}

} // namespace h2::impl
