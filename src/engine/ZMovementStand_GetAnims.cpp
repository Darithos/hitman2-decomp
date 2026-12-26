// ZMovementStand_GetAnims -- 0x00458520 -- ZMovementStand::GetAnims(): look up the stand animations by name, fill the three random-animation lists, then register the anims.
//
//   uint32_t __thiscall ZMovementStand_GetAnims(ZMovementStand* this);   // plain RET (no stack args); EAX = the result of the last vf21 call
//
//   this+0x1c/+0x34/+0x4c/+0x64/+0x7c/+0x94/+0xac/+0xc4 = this.vf22(name)      // 8 x call [vt+0x58], 1 stack arg (the address of a name string in .data)
//   list(+0xdc).vf0(this+0x34, 0, 1.0f); .vf0(this+0x4c, 1, 0.1f); .vf0(this+0x64, 2, 0.1f); .vf0(this+0x7c, 3, 0.2f); .vf0(this+0x94, 4, 0.2f)
//   list(+0x154).vf0(this+0xac, 0, 1.0f); list(+0x1cc).vf0(this+0xc4, 0, 1.0f)  // embedded ZAnimDefsListRandom objects, Add(anim, index, weight): 3 stack args
//   this.vf21(this+0x34); vf21(this+0x4c); vf21(this+0x64); vf21(this+0x7c); vf21(this+0x94); return this.vf21(this+0x1c);   // call [vt+0x54], 1 stack arg
//
// Slots: the method sits in vtables 0x00646688 / 0x006598C0 at slot 8 (both start addresses are stored by a constructor); slot 22 there is 0x004583C0 and slot 21 is 0x004583D0,
// both `mov ecx,[ecx+4] ; mov eax,[ecx] ; jmp [eax+N]` forwarders to the owner object (+4), whose class is not known here. The argument counts (1 / 3 / 1) are from the PS2 twin
// (ZMovementStand::GetAnims, every call shape explicit) and the push/call pairs, which balance only with these counts.
// Callee-EAX: every slot result is stored or returned, and a forwarded virtual callee may return without writing EAX, so EVERY call goes through a naked thunk that enters the callee
// with the EAX the original has at that call (the vtable pointer, the previous call's result, or the pushed field address). EAX at the RET = the last vf21 result.
// Verified in the function lab (tests/lab/ZMovementStand_GetAnims.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push a ; call [[obj]+off]
__declspec(naked) uint32_t __stdcall ZMSGA_Call1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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
__declspec(naked) uint32_t __stdcall ZMSGA_Call3(void* /*obj*/, uint32_t /*a*/, uint32_t /*i*/, uint32_t /*w*/, uint32_t /*eaxIn*/) {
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
} // namespace

uint32_t __fastcall ZMovementStand_GetAnims(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint32_t r;
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E9C)), rd<uint32_t>(s, 0));
    wr<uint32_t>(s, 0x1c, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E88)), r);
    wr<uint32_t>(s, 0x34, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E74)), rd<uint32_t>(s, 0));
    wr<uint32_t>(s, 0x4c, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E60)), r);
    wr<uint32_t>(s, 0x64, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E54)), rd<uint32_t>(s, 0));
    wr<uint32_t>(s, 0x7c, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E88)), r);
    wr<uint32_t>(s, 0x94, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E44)), rd<uint32_t>(s, 0));
    wr<uint32_t>(s, 0xac, r);
    r = ZMSGA_Call1(s, 0x58, U(h2::gaddr(0x00685E34)), r);
    wr<uint32_t>(s, 0xc4, r);

    uint8_t* const list = s + 0xdc;
    r = ZMSGA_Call3(list, U(s + 0x34), 0, 0x3f800000u, rd<uint32_t>(list, 0));
    r = ZMSGA_Call3(list, U(s + 0x4c), 1, 0x3dcccccdu, r);
    r = ZMSGA_Call3(list, U(s + 0x64), 2, 0x3dcccccdu, U(s + 0x64));
    r = ZMSGA_Call3(list, U(s + 0x7c), 3, 0x3e4ccccdu, U(s + 0x7c));
    r = ZMSGA_Call3(list, U(s + 0x94), 4, 0x3e4ccccdu, U(s + 0x94));
    r = ZMSGA_Call3(s + 0x154, U(s + 0xac), 0, 0x3f800000u, U(s + 0xac));
    r = ZMSGA_Call3(s + 0x1cc, U(s + 0xc4), 0, 0x3f800000u, U(s + 0xc4));

    r = ZMSGA_Call1(s, 0x54, U(s + 0x34), rd<uint32_t>(s, 0));
    r = ZMSGA_Call1(s, 0x54, U(s + 0x4c), r);
    r = ZMSGA_Call1(s, 0x54, U(s + 0x64), U(s + 0x64));
    r = ZMSGA_Call1(s, 0x54, U(s + 0x7c), U(s + 0x7c));
    r = ZMSGA_Call1(s, 0x54, U(s + 0x94), U(s + 0x94));
    return ZMSGA_Call1(s, 0x54, U(s + 0x1c), U(s + 0x1c));
}

} // namespace h2::impl
