// ZLNKWHANDS vtable slot 205 -- 0x00483EE0 -- ZLNKWHANDS::CalcAnimRemapNames() (PS2 twin, zlnkwhands.cpp): looks up the hand / weapon / body animations of
// the linked object by name and caches the animation pointers in this+0x20D..0x308, then fills the empty entries of two groups with a fallback.
//
//   uint32_t __thiscall ZLNKWHANDS_vf205(ZLNKWHANDS* this);         // plain RET; EAX = the dword at this+0x265 as read at the end (before the fallback store)
//
// 1. the parent's CalcAnimRemapNames 0x00471690 (ZIKLNKOBJ slot 205, __thiscall, RET).
// 2. 41 calls of this->vf206(name) (vtable 0x0064AE10 stored by the ctor 0x00480460; slot = 0x338 / 4 = 206; every class of the family (ZLNKWHANDS, ZActor,
//    ZPlayer, ZTRACKLNKHM2) has 0x00471680 there: `mov eax,[ecx] ; jmp [eax+0x208]` -> slot 130 = 0x0047C630 GetAnim, RET 4: one stack argument). Each result
//    is stored in a field. The name is the ADDRESS of a .data string (0x006879C0..0x00687B80).
// 3. the anims at this+0x23D / this+0x241 (when not null) get bit 1 of their +0x7C flags cleared.
// 4. fallbacks: c = [0x269] ? [0x269] : [0x259]; d = [0x259] ? [0x259] : c; empty 0x269 / 0x26D / 0x271 / 0x275 get c, empty 0x259 / 0x25D / 0x261 / 0x265 get d.
//
// Callee-EAX: GetAnim ends in a virtual call (an anim container's slot 6) whose EAX is stored. That callee may leave EAX untouched, so every vf206 call goes
// through the naked preload thunk ZLNKWHANDS_vf205_Find, which enters it with the EAX the original had at that call (the vtable pointer after `mov eax,[esi]`,
// the previous result when the original loaded the vtable into EDX, the this+0x241 dword at 0x004841C7). The results are never returned.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf205.cpp). Script draft of the call list + hand review.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

// this->vf206(name) entered with EAX = eaxIn (the original's EAX at the call). __fastcall: ECX = this, EDX = name, [esp+4] = eaxIn; RET 4.
__declspec(naked) static uint32_t __fastcall ZLNKWHANDS_vf205_Find(void* /*self*/, void* /*name*/, uint32_t /*eaxIn*/) {
    __asm {
        mov eax, [esp + 4]
        push edx
        mov edx, [ecx]
        call dword ptr [edx + 338h]
        ret 4
    }
}

uint32_t __fastcall ZLNKWHANDS_vf205(void* self, void* /*edx*/) {
    using h2::rd;
    using h2::wr;
    auto vt = [&]() { return rd<uint32_t>(self, 0); };                                  // `mov eax,[esi]` before the call
    auto find = [&](uint32_t name, uint32_t eaxIn) { return ZLNKWHANDS_vf205_Find(self, h2::gaddr(name), eaxIn); };

    h2::callThis<uint32_t>(0x00471690, self);                                           // ZIKLNKOBJ::CalcAnimRemapNames

    uint32_t r;
    r = find(0x00687B80, vt());  wr<uint32_t>(self, 0x22D, r);
    r = find(0x00687B70, r);     wr<uint32_t>(self, 0x231, r);
    r = find(0x00687B64, vt());  wr<uint32_t>(self, 0x235, r);
    r = find(0x00687B58, r);     wr<uint32_t>(self, 0x239, r);
    r = find(0x00687B4C, vt());  wr<uint32_t>(self, 0x21D, r);
    r = find(0x00687B40, r);     wr<uint32_t>(self, 0x221, r);
    r = find(0x00687B4C, vt());  wr<uint32_t>(self, 0x225, r);
    r = find(0x00687B40, r);     wr<uint32_t>(self, 0x229, r);
    r = find(0x00687B30, vt());  wr<uint32_t>(self, 0x20D, r);
    r = find(0x00687B20, r);     wr<uint32_t>(self, 0x211, r);
    r = find(0x00687B10, vt());  wr<uint32_t>(self, 0x215, r);
    r = find(0x00687B00, r);     wr<uint32_t>(self, 0x219, r);
    r = find(0x00687AF4, vt());  wr<uint32_t>(self, 0x23D, r);
    r = find(0x00687AE8, r);     wr<uint32_t>(self, 0x241, r);
    r = find(0x00687ADC, vt());  wr<uint32_t>(self, 0x245, r);
    r = find(0x00687AD0, r);     wr<uint32_t>(self, 0x249, r);
    r = find(0x00687AD0, vt());  wr<uint32_t>(self, 0x24D, r);
    r = find(0x00687AC0, r);     wr<uint32_t>(self, 0x251, r);
    r = find(0x00687AB0, vt());  wr<uint32_t>(self, 0x255, r);
    r = find(0x00687AA0, r);     wr<uint32_t>(self, 0x279, r);
    r = find(0x00687A90, vt());  wr<uint32_t>(self, 0x27D, r);
    r = find(0x00687AD0, r);     wr<uint32_t>(self, 0x2E0, r);
    r = find(0x00687AD0, vt());  wr<uint32_t>(self, 0x2E4, r);
    r = find(0x00687AC0, r);     wr<uint32_t>(self, 0x2E8, r);
    r = find(0x00687AB0, vt());  wr<uint32_t>(self, 0x2EC, r);
    r = find(0x00687A7C, r);     wr<uint32_t>(self, 0x2F0, r);
    r = find(0x00687A90, vt());  wr<uint32_t>(self, 0x2F4, r);
    r = find(0x00687A70, r);     wr<uint32_t>(self, 0x2F8, r);
    r = find(0x00687A64, vt());  wr<uint32_t>(self, 0x2FC, r);
    r = find(0x00687A58, r);     wr<uint32_t>(self, 0x300, r);
    r = find(0x00687A4C, vt());  wr<uint32_t>(self, 0x304, r);
    r = find(0x00687A40, r);     wr<uint32_t>(self, 0x308, r);
    r = find(0x00687A30, vt());  wr<uint32_t>(self, 0x281, r);

    // clear flag bit 1 of the two anims (re-read from the fields)
    const uint32_t a1 = rd<uint32_t>(self, 0x23D);
    if (a1 != 0) wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a1)), 0x7C, rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a1)), 0x7C) & 0xFFFFFFFDu);
    const uint32_t a2 = rd<uint32_t>(self, 0x241);
    if (a2 != 0) wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a2)), 0x7C, rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a2)), 0x7C) & 0xFFFFFFFDu);

    r = find(0x00687A20, a2);    wr<uint32_t>(self, 0x259, r);                         // EAX at this call = the this+0x241 dword just tested
    r = find(0x00687A10, vt());  wr<uint32_t>(self, 0x25D, r);
    r = find(0x00687A00, r);     wr<uint32_t>(self, 0x261, r);
    r = find(0x006879F0, vt());  wr<uint32_t>(self, 0x265, r);
    r = find(0x006879E4, r);     wr<uint32_t>(self, 0x269, r);
    r = find(0x006879D8, vt());  wr<uint32_t>(self, 0x26D, r);
    r = find(0x006879CC, r);     wr<uint32_t>(self, 0x271, r);
    const uint32_t last = find(0x006879C0, vt());

    // fallbacks
    const uint32_t f269 = rd<uint32_t>(self, 0x269);
    const uint32_t f259 = rd<uint32_t>(self, 0x259);
    wr<uint32_t>(self, 0x275, last);
    uint32_t c = f269, d = f259;
    if (c == 0) c = d;
    else if (d == 0) d = c;
    if (f269 == 0) wr<uint32_t>(self, 0x269, c);
    if (rd<uint32_t>(self, 0x26D) == 0) wr<uint32_t>(self, 0x26D, c);
    if (rd<uint32_t>(self, 0x271) == 0) wr<uint32_t>(self, 0x271, c);
    if (last == 0) wr<uint32_t>(self, 0x275, c);
    if (f259 == 0) wr<uint32_t>(self, 0x259, d);
    if (rd<uint32_t>(self, 0x25D) == 0) wr<uint32_t>(self, 0x25D, d);
    if (rd<uint32_t>(self, 0x261) == 0) wr<uint32_t>(self, 0x261, d);
    const uint32_t f265 = rd<uint32_t>(self, 0x265);
    if (f265 == 0) wr<uint32_t>(self, 0x265, d);
    return f265;
}

} // namespace h2::impl
