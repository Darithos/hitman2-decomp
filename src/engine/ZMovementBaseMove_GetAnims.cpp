// ZMovementBaseMove_GetAnims -- 0x00458F70 -- ZMovementBaseMove::GetAnims() (zmovement.cpp): look up the 29 walk / run / turn animations by name, add twelve of them to the
// three embedded ZAnimDefsList objects (+0x20, +0x94, +0x108), register the anims, default two empty ones to the first anim, and set the fixed turn-speed values.
//
//   uint32_t __thiscall ZMovementBaseMove_GetAnims(ZMovementBaseMove* this);   // plain RET, no stack argument (vtable 0x006466E8 slot 8; direct callers 0x0045B023, 0x00529CA6)
//
//   this+off_i = this.vf22(name_i)  for the 29 (name, off) pairs below          // call [vt+0x58], 1 stack arg: the address of a name string in .data
//   list(+0x20 ).vf0(this+0x224, 0, 1.0f) .. vf0(this+0x26c, 3, 1.0f)           // ZAnimDefsList::Add(anim, index, weight), call [[list]], 3 stack args
//   list(+0x94 ).vf0(this+0x38c, 0, 1.0f) .. vf0(this+0x3d4, 3, 1.0f)
//   list(+0x108).vf0(this+0x3ec, 0, 1.0f) .. vf0(this+0x434, 3, 1.0f)
//   this.vf21(this+0x17c); vf21(this+0x194); vf21(this+0x1ac)                   // call [vt+0x54], 1 stack arg (the address of a 0x18-byte anim record)
//   if (this[0x194] == 0) copy 6 dwords this+0x17c -> this+0x194                // `rep movsd`, ECX = 6
//   if (this[0x1ac] == 0) copy 6 dwords this+0x17c -> this+0x1ac                // `rep movsd`, ECX = 6
//   this.vf21(this+0x1c4 .. this+0x35c, 18 records)
//   this[0x354] = this[0x358] = 0; this[0x350] = 70.0f; this[0x348] = 6.0f; this[0x36c] = this[0x370] = 0; this[0x368] = -70.0f; this[0x360] = 6.0f
//   this.vf21(this+0x3ec), (+0x404), (+0x41c), (+0x434), (+0x38c), (+0x3a4), (+0x3bc); return this.vf21(this+0x3d4)
//
// Slots from vtable 0x006466E8 (stored by the constructor at 0x00458752 / the destructor body 0x00458790): slot 22 = 0x004583C0 (`mov ecx,[ecx+4] ; mov eax,[ecx] ;
// jmp [eax+0x338]`) and slot 21 = 0x004583D0 (`... jmp [eax+0x5AC]`), forwarders to the owner object at +4; for the player classes ZPlayer 0x006468A0 / ZHITMAN2 0x00658B60
// those land on 0x00471680 -> slot 130 0x0047C630 GetAnim (RET 4) and slot 363 0x0045C320 GetSettingsFromAnim (RET 4): 1 popped argument each. The embedded lists are
// ZAnimDefsList (ctor 0x00457860 stores vtable 0x00646600, called at 0x00458742 / 0x0045874D for +0x94 / +0x108), slot 0 = 0x00457900 Add, RET 0xC.
// The PS2 twin (ZMovementBaseMove::GetAnims) has the same call shapes (Add(list, anim, index) + weight 1.0f, every name lookup with one argument).
// Callee-EAX: every call goes through a naked thunk that enters the callee with the EAX the original has at that call (the vtable pointer, the previous call's result, or the
// pushed record address): the forwarded slots may in another owner class return without writing EAX. EAX at the RET = the last vf21 result.
// Straight-line call list in the original: script-assisted reading of the (name, offset) pairs from the .asm, hand-reviewed; the 29 lookups are a table walk here.
// Verified in the function lab (tests/lab/ZMovementBaseMove_GetAnims.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push a ; call [[obj]+off]
__declspec(naked) uint32_t __stdcall ZMBMGA_Call1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
// ECX = obj ; EAX = eaxIn ; push w ; push i ; push a ; call [[obj]]
__declspec(naked) uint32_t __stdcall ZMBMGA_Call3(void* /*obj*/, uint32_t /*a*/, uint32_t /*i*/, uint32_t /*w*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  edx, [ecx]
        call dword ptr [edx]
        ret  20
    }
}
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

struct ZMBMGA_Anim { uint32_t name; uint32_t off; };
const ZMBMGA_Anim kZMBMGA_Anims[29] = {
    {0x00686070, 0x17c}, {0x00686060, 0x194}, {0x00686050, 0x1ac}, {0x00686040, 0x1c4}, {0x00686030, 0x1dc}, {0x00686020, 0x1f4},
    {0x00686014, 0x20c}, {0x00686004, 0x224}, {0x00685FF4, 0x23c}, {0x00685FE8, 0x254}, {0x00685FDC, 0x26c}, {0x00685FCC, 0x284},
    {0x00685FB8, 0x29c}, {0x00685FB0, 0x2b4}, {0x00685FA8, 0x2cc}, {0x00685F98, 0x2e4}, {0x00685F88, 0x2fc}, {0x00685F78, 0x314},
    {0x00685F68, 0x32c}, {0x00685F58, 0x344}, {0x00685F48, 0x35c}, {0x00685F38, 0x38c}, {0x00685F28, 0x3a4}, {0x00685F1C, 0x3bc},
    {0x00685F0C, 0x3d4}, {0x00685EFC, 0x3ec}, {0x00685EEC, 0x404}, {0x00685EE0, 0x41c}, {0x00685ED4, 0x434},
};
// the 18 records registered between the two default copies and the fixed values (EAX = the record address, except +0x224: EAX = the vtable pointer)
const uint32_t kZMBMGA_Reg1[18] = {0x1c4, 0x1dc, 0x1f4, 0x20c, 0x224, 0x23c, 0x254, 0x26c, 0x284, 0x29c, 0x2b4, 0x2cc, 0x2e4, 0x2fc, 0x314, 0x32c, 0x344, 0x35c};
// the 8 records registered last (EAX = the record address)
const uint32_t kZMBMGA_Reg2[8] = {0x3ec, 0x404, 0x41c, 0x434, 0x38c, 0x3a4, 0x3bc, 0x3d4};
} // namespace

uint32_t __fastcall ZMovementBaseMove_GetAnims(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint32_t r = 0;
    // 29 lookups: the even ones enter with EAX = the vtable pointer (`mov eax,[ebx]`), the odd ones with the previous result still in EAX (`mov edx,[ebx]`)
    for (int i = 0; i < 29; ++i) {
        const uint32_t eaxIn = (i % 2 == 0) ? rd<uint32_t>(s, 0) : r;
        r = ZMBMGA_Call1(s, 0x58, U(h2::gaddr(kZMBMGA_Anims[i].name)), eaxIn);
        wr<uint32_t>(s, kZMBMGA_Anims[i].off, r);
    }

    // three ZAnimDefsList objects, four anims each, weight 1.0f; EAX = the last lookup result for the first Add, else the pushed record address
    const uint32_t lists[3] = {0x20, 0x94, 0x108};
    const uint32_t recs[3][4] = {{0x224, 0x23c, 0x254, 0x26c}, {0x38c, 0x3a4, 0x3bc, 0x3d4}, {0x3ec, 0x404, 0x41c, 0x434}};
    for (int l = 0; l < 3; ++l) {
        for (uint32_t k = 0; k < 4; ++k) {
            const uint32_t eaxIn = (l == 0 && k == 0) ? r : U(s + recs[l][k]);
            ZMBMGA_Call3(s + lists[l], U(s + recs[l][k]), k, 0x3f800000u, eaxIn);
        }
    }

    r = ZMBMGA_Call1(s, 0x54, U(s + 0x17c), rd<uint32_t>(s, 0));
    r = ZMBMGA_Call1(s, 0x54, U(s + 0x194), r);
    ZMBMGA_Call1(s, 0x54, U(s + 0x1ac), U(s + 0x1ac));
    if (rd<uint32_t>(s, 0x194) == 0)
        for (int k = 0; k < 6; ++k) wr<uint32_t>(s, 0x194 + 4 * k, rd<uint32_t>(s, 0x17c + 4 * k));
    if (rd<uint32_t>(s, 0x1ac) == 0)
        for (int k = 0; k < 6; ++k) wr<uint32_t>(s, 0x1ac + 4 * k, rd<uint32_t>(s, 0x17c + 4 * k));

    for (int i = 0; i < 18; ++i) {
        const uint32_t off = kZMBMGA_Reg1[i];
        ZMBMGA_Call1(s, 0x54, U(s + off), off == 0x224 ? rd<uint32_t>(s, 0) : U(s + off));
    }

    wr<uint32_t>(s, 0x354, 0u);
    wr<uint32_t>(s, 0x358, 0u);
    wr<uint32_t>(s, 0x350, 0x428c0000u);   // 70.0f
    wr<uint32_t>(s, 0x348, 0x40c00000u);   // 6.0f
    wr<uint32_t>(s, 0x36c, 0u);
    wr<uint32_t>(s, 0x370, 0u);
    wr<uint32_t>(s, 0x368, 0xc28c0000u);   // -70.0f
    wr<uint32_t>(s, 0x360, 0x40c00000u);   // 6.0f

    for (int i = 0; i < 8; ++i) {
        const uint32_t off = kZMBMGA_Reg2[i];
        r = ZMBMGA_Call1(s, 0x54, U(s + off), U(s + off));
    }
    return r;
}

} // namespace h2::impl
