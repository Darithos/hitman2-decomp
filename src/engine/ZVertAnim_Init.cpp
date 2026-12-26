// ZVertAnim_Init -- 0x004B8850 -- zvertanim.cpp (engine/eventsbase): ZVertAnim::Init(ZSTDOBJ*, DBREAD&), RET 8 (x87 loads / stores only).
// Virtual: slot 32 of the ZVertAnim vtable 0x0064EEE8 (stored by the constructor at 0x004B879F).
//
//   uint32_t __thiscall ZVertAnim_Init(void* this, void* stdobj, DBREAD* rd);       // ECX = this; stdobj is not read
//
// Defaults: byte this[0x8D] = 1, [0x8A] = 1, [0x8B] = 0, [0x89] = 0, word [0x72] = 0, float [0x84] = 25.0 (0x41C80000), byte [0x88] = 0; keep = 1.
// If rd->[0] != 0 (the reader has data; t = type byte at rd->[0], `if ((signed)t != -1) t &= 0x3F`, re-read each time; the DBREAD operators are thiscall, plain RET:
// 0x005C1330 int, 0x005C1430 uint, 0x005C1240 float in ST0, 0x005C1530 word in AX):
//   b = int() != 0; [0x8D] = b; t == 2 ? [0x88] = 0 : ([0x88] = b, [0x8D] = int() != 0); float [0x84] = float(); [0x8A] = int() != 0; [0x8B] = int() != 0;
//   word [0x72] = ushort(); [0x89] = int() != 0; t == 3: [0x8C] = int() != 0, keep = int() != 0, [0x78] = uint(), [0x7C] = uint().
// geom = this[0x6E] (re-read): geom->vf17(); geom->[0x10]->[0x18] |= 2; !keep: this->vf23(0x10, 0).
// this[0x80] = [g_pSysInterface][0x38] unless &this[0x80] == &sys[0x38] (an inlined self-assignment guard; the alias is driven in the test).
// ok = [[g_pSysInterface][0x18A0]][0x18]->vf43(geom->[8]->[0x68], &n, &a, &b) (+0xAC, 4 arguments: n is the caller's own argument slot of rd in the original,
// `writes own arg slot` through the callee; a / b are frame slots, sized as in the original's frame), AL tested:
//   AL == 0: return this->vf19() (+0x4C).
//   else: float this[0x74] = (float)n (FILD qword of n with a zero high dword: unsigned); e = geom->vf16(1) (+0x40);
//         byte this[0x88] != 0: return (e & ~0xFF) | this[0x88] (`mov al,[esi+0x88]`); else return this->vf23(0x10, 0).
// EAX (callee-EAX rule, every virtual result that reaches EAX goes through a naked preload thunk that enters the callee with the original's EAX):
//   vf19 (0x004B89EB) and the last vf23 (0x004B8A2A) are entered with EAX = this's vtable pointer (`mov eax,[esi]`); the vf23 call at 0x004B899A (!keep)
//   has its result overwritten (`mov eax,[0x006A8C64]`) and is a plain call; vf43 with EAX = the pushed geom->[8]->[0x68]; vf16 with EAX = vf43's full result.
// Receivers: this = ZVertAnim (vtable 0x0064EEE8: slot 19 = 0x0042C790 RET, slot 23 = 0x0042C3A0 RET 8, same in the base 0x0063F508); geom = a ZGEOM (vtable
// 0x006412F8 family: slot 16 RET 4, slot 17 RET; the original pushes 1 / 0); receiver unknown slot 43 (pushes 4, the PS2 twin passes 4 arguments).
// Globals: g_pSysInterface 0x006A8C64 read twice (unchecked pointer). Size 486. Verified in tests/lab/ZVertAnim_Init.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(obj, eaxIn, a, b, c, d): obj->vf43(a, b, c, d) entered with EAX = eaxIn; returns the callee's full EAX.
__declspec(naked) uint32_t __stdcall ZVertAnim_Init_Vf43(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, void* /*b*/, void* /*c*/, void* /*d*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        mov  edx, dword ptr [ecx]
        mov  eax, dword ptr [esp + 0x18]
        call dword ptr [edx + 0xAC]
        ret  0x18
    }
}
// __stdcall(geom, eaxIn): geom->vf16(1) entered with EAX = eaxIn.
__declspec(naked) uint32_t __stdcall ZVertAnim_Init_Vf16(void* /*geom*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push 1
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x40]
        ret  8
    }
}
// __stdcall(self): self->vf19() entered with EAX = self's vtable pointer.
__declspec(naked) uint32_t __stdcall ZVertAnim_Init_Vf19(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x4C]
        ret  4
    }
}
// __stdcall(self): self->vf23(0x10, 0) entered with EAX = self's vtable pointer.
__declspec(naked) uint32_t __stdcall ZVertAnim_Init_Vf23(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        push 0x10
        call dword ptr [eax + 0x5C]
        ret  4
    }
}
uint8_t ZVertAnim_Init_Type(const void* rd) {
    uint8_t t = h2::rd<uint8_t>(h2::rdp(rd, 0), 0);
    if ((int8_t)t != -1) t &= 0x3F;
    return t;
}
bool ZVertAnim_Init_Int(const void* rd) { return h2::callThis<uint32_t>(0x005C1330, rd) != 0; }
} // namespace

uint32_t __fastcall ZVertAnim_Init(void* self, void* /*edx*/, void* /*stdobj*/, void* rd) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint8_t>(s, 0x8D, 1);
    h2::wr<uint8_t>(s, 0x8A, 1);
    h2::wr<uint8_t>(s, 0x8B, 0);
    h2::wr<uint8_t>(s, 0x89, 0);
    h2::wr<uint16_t>(s, 0x72, 0);
    h2::wr<uint32_t>(s, 0x84, 0x41C80000u);
    h2::wr<uint8_t>(s, 0x88, 0);
    bool keep = true;
    if (h2::rd<uint32_t>(rd, 0) != 0) {
        const bool b = ZVertAnim_Init_Int(rd);
        h2::wr<uint8_t>(s, 0x8D, b);
        if (ZVertAnim_Init_Type(rd) == 2) {
            h2::wr<uint8_t>(s, 0x88, 0);
        } else {
            h2::wr<uint8_t>(s, 0x88, b);
            h2::wr<uint8_t>(s, 0x8D, ZVertAnim_Init_Int(rd));
        }
        h2::wr<float>(s, 0x84, h2::callThis<float>(0x005C1240, rd));
        h2::wr<uint8_t>(s, 0x8A, ZVertAnim_Init_Int(rd));
        h2::wr<uint8_t>(s, 0x8B, ZVertAnim_Init_Int(rd));
        h2::wr<uint16_t>(s, 0x72, (uint16_t)h2::callThis<uint32_t>(0x005C1530, rd));
        h2::wr<uint8_t>(s, 0x89, ZVertAnim_Init_Int(rd));
        if (ZVertAnim_Init_Type(rd) == 3) {
            h2::wr<uint8_t>(s, 0x8C, ZVertAnim_Init_Int(rd));
            keep = ZVertAnim_Init_Int(rd);
            h2::wr<uint32_t>(s, 0x78, h2::callThis<uint32_t>(0x005C1430, rd));
            h2::wr<uint32_t>(s, 0x7C, h2::callThis<uint32_t>(0x005C1430, rd));
        }
    }
    h2::vcall<uint32_t>(h2::rdp(s, 0x6E), 17);
    void* const g10 = h2::rdp(h2::rdp(s, 0x6E), 0x10);
    h2::wr<uint32_t>(g10, 0x18, h2::rd<uint32_t>(g10, 0x18) | 2u);
    if (!keep) h2::vcall<uint32_t>(s, 23, 0x10u, 0u);       // result overwritten: no preload needed here
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    if (s + 0x80 != src) h2::wr<uint32_t>(s, 0x80, h2::rd<uint32_t>(src, 0));
    const uint32_t id = h2::rd<uint32_t>(h2::rdp(h2::rdp(s, 0x6E), 8), 0x68);
    void* const o = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    uint32_t n;                 // the original's argument slot of rd (4 bytes)
    uint32_t loc[4];            // the original's frame slots esp+0xC .. esp+0x1B (b at +0, a at +4)
    const uint32_t ok = ZVertAnim_Init_Vf43(o, id, id, &n, &loc[1], &loc[0]);
    if ((ok & 0xFFu) == 0) return ZVertAnim_Init_Vf19(s);
    h2::wr<float>(s, 0x74, (float)(int64_t)(uint64_t)n);
    const uint32_t e = ZVertAnim_Init_Vf16(h2::rdp(s, 0x6E), ok);
    const uint8_t al = h2::rd<uint8_t>(s, 0x88);
    if (al != 0) return (e & 0xFFFFFF00u) | al;
    return ZVertAnim_Init_Vf23(s);
}

} // namespace h2::impl
