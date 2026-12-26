// ZScrollArea vtable slot 207 -- 0x004C20F0 -- first-time "attach" of the scroll content object this->0xA8: registers it with the engine's UI object (g_pSysInterface+0x170C), scales
// it by its integer at +0x48, reparents it and finishes with a tail jump into vf211.
//
//   uint32_t __thiscall ZScrollArea_vf207(ZScrollArea* this);    // RET 0; EAX: see below
//
//   obj = this->0xA8;  if (obj == 0) return 0;                   // EAX = obj = 0
//   if (this->0xBC != 0 /*byte*/) return obj;                    // EAX = obj (the `mov cl,[esi+0xBC]` writes CL only)
//   this->0xBC = 1;
//   ui = [[0x006A8C64]+0x170C];  ui.vf34(obj);                   // [vtable+0x88], one stack argument (the object); global read #1
//   ui = [[0x006A8C64]+0x170C];  obj = this->0xA8;               // RE-READS of the global, of +0x170C and of this->0xA8 after the call; global read #2
//   ui.vf31(obj, (float)(int32_t)obj->0x48);                     // [vtable+0x7C], two stack arguments: obj, then the float made by `fild dword [obj+0x48]; fstp float [esp]` (rounded to float)
//   t = this.vf170();                                            // [vtable+0x2A8], no arguments, returns an object (ECX of the next call; used unchanged)
//   t.vf196(this->0xA8);                                         // [vtable+0x310], one argument: this->0xA8 RE-READ
//   this.vf205(1);                                               // [vtable+0x334], one argument
//   return this.vf211();                                         // `mov eax,[esi]; mov ecx,esi; pop esi; jmp [eax+0x34C]`: tail jump, EAX = vtable pointer at the jump, no stack argument
//
// EAX AT THE RET: 0 / obj on the two early paths (full writes); otherwise the EAX of the slot-211 target with EAX = the vtable pointer at the transfer like the original (naked helper
// `mov eax,[ecx]; call [eax+0x34C]; ret`; callee-EAX rule). Targets (data/vtables_raw.json: ZScrollArea is the only holder; exe bytes): slot 170 = 0x004B9180 (RET 0), slot 205 =
// 0x004C1BB0 (RET 4; leaky per tools/audit_callee_eax.py but its result is dead: EAX is reloaded by `mov eax,[esi]`), slot 211 = 0x004C23E0 (RET 0, not leaky). Slots 34/31 (on the UI object) and
// 196 (on the object returned by vf170) are classes outside data/vtables_raw.json (the UI object has no ClassInfo): their RET n is inferred from the call sites (1 and 2 stack arguments); their
// results are dead, so a callee that does not write EAX changes nothing here.
// x87: only the int -> float conversion (FILD/FSTP in a tiny __asm helper so the rounding is the original's); no status word reaches EAX.
// Globals: 0x006A8C64 (pointer) read twice (see above).
// Unchecked by the lab: the real callees (all mocked) and the stack depth seen by the vf211 target (one extra return address: not observable).
// Verified in the function lab (tests/lab/ZScrollArea_vf207.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fild dword [obj+0x48] ; fstp float -> the raw bits of the float the original pushes
__declspec(noinline) uint32_t ZScrollArea_vf207_IntToFloatBits(uint32_t obj) {
    uint32_t bits;
    __asm {
        mov  eax, obj
        fild dword ptr [eax + 0x48]
        fstp dword ptr [bits]
    }
    return bits;
}
// mov eax,[ecx] ; call [eax+0x34C] ; ret   -- the tail jump through slot 211 (RET 0 target)
__declspec(naked) uint32_t __fastcall ZScrollArea_vf207_Tail(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x34C]
        ret
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf207(void* self, void* /*edx*/) {
    const uint32_t obj = h2::rd<uint32_t>(self, 0xA8);
    if (obj == 0u) return obj;
    if (h2::rd<uint8_t>(self, 0xBC) != 0) return obj;
    h2::wr<uint8_t>(self, 0xBC, 1);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 34, obj);
    void* const ui = h2::rdp(h2::gp(0x006A8C64), 0x170C);
    const uint32_t obj2 = h2::rd<uint32_t>(self, 0xA8);
    const uint32_t fbits = ZScrollArea_vf207_IntToFloatBits(obj2);
    h2::vcall<uint32_t>(ui, 31, obj2, fbits);
    void* const t = h2::vcall<void*>(self, 170);
    h2::vcall<uint32_t>(t, 196, h2::rd<uint32_t>(self, 0xA8));
    h2::vcall<uint32_t>(self, 205, 1u);
    return ZScrollArea_vf207_Tail(self);
}

} // namespace h2::impl
