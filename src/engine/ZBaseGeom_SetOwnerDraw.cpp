// ZBaseGeom_SetOwnerDraw -- 0x005BE310 -- ZBaseGeom::SetOwnerDraw(bool) (zbasegeom.cpp; PS2 twin, the names below are the PS2 build's):
// switch the "owner draw" control bit 0x200000 of [this+0x3C] (m_lControl).
//   on:  DetachFromRoomsDrawLists(0) (0x005BAD80); if dynamic (0x40000): when [this+0x64] (m_pDynId) is set and the low control byte is not 0,
//        the dynamic container (0x005BDAC0 on [[this+0x50]+0x54] (or [this+0x50] = 0: the original then reads page 0) + 8) gets vf193(this)
//        and m_pDynId = 0; FreeRoomList: the room list 0x005BB0F0() is detached room by room (0x005BF290([list]) while its count byte
//        [list+0x1C] is not 0) and released through [[g_pSysInterface+0x98]+4]->vf021(list), then 0x005BB120(0); then SetControl(0x200000, 0)
//        (0x005BBFA0).
//   off: SetControl(0, 0x200000); unless (control & 0x200C00): if dynamic: when m_pDynId is 0 and the low control byte is not 0,
//        m_pDynId = container->vf191(this); AssignToRooms (0x005BE4D0); then AttachToRoomsDrawLists(0) (0x005BAA80).
//   then (both): when the extra geom [this+0x54] has class flag 0x100000, every child in its list ([extra+0x50], next at +0x60) gets
//        SetOwnerDraw(arg) (recursion through the original 0x005BE310); SetPrim: when [this+0x68] and the word [this+0x5A] are not 0 and
//        the extra geom's class flags lack 0x800000, [[g_pSysInterface]+0x170C]->vf132(this, [this+0x68]); finally control |= 0x100000 when
//        [this+0x68] changed.
//
//   uint32_t __thiscall ZBaseGeom_SetOwnerDraw(ZBaseGeom* this, uint32_t bOwnerDraw);   // RET 4, ECX = this; only the low byte is tested,
//   // the whole dword is passed to the recursive calls (`push ebx`)
//
// EAX at return (tracked through the body as `eax`): the control dword on the early returns; else the extra geom pointer, the last recursive
// call's EAX, the extra geom's class flags (or 0x200002 without one), or vf132's EAX. vf132 is called through a naked preload thunk with the
// original's EAX (0x006A8C64, the dword at 0x006643D8) and EDX (the vtable) (callee-EAX rule); vf191's result is stored in m_pDynId, so it is
// called through a preload thunk too (EAX = the container, as in the original).
// The global system interface is reached through the .rdata dword 0x006643D8 (= 0x006A8C64): read [0x006643D8] (constant), then the global
// 0x006A8C64, as the original does at each use.
// Receivers: the container is the 0x005BDAC0 result, which passed IsA(0x100020) = ZTreeGroup: slots 191 (0x00456B00) and 193 (0x00456CD0),
// both RET 4, are the same targets in ZTreeGroup (vtable 0x00646278) and ZROOM (0x00645888) (data/vtables_raw.json), so the prep's mixed-pop
// candidates (ZItem family at 0x005BE366 / 0x005BE421) cannot reach these sites. receiver unknown slot 21 ([[sys+0x98]+4], 1 push) and
// receiver unknown slot 132 ([sys+0x170C], 2 pushes): arities from the stack balance (the original's frame only balances with these pops).
// cov_waiver +0x7D..+0x7E (`xor eax,eax` at 0x005BE38D, not reproduced): the `jbe` before it tests the flags of `test al,al` that just found AL != 0
// (CF = 0, ZF = 0): never taken. pad 005BE45D(3 bytes, executed once per child list: `lea ecx,[ecx]` before the loop head, not reproduced).
// Globals: 0x006A8C64 (pointer, read through [0x006643D8]); 0x006643D8 (.rdata constant).
// Verified in the function lab (tests/lab/ZBaseGeom_SetOwnerDraw.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// container->vf191(arg) entered with EAX = container and EDX = its vtable, as the original (`mov edx,[eax] ; push esi ; mov ecx,eax`).
__declspec(naked) uint32_t __fastcall ZBaseGeom_SetOwnerDraw_Vf191(void* /*obj*/, void* /*edx*/, void* /*arg*/) {
    __asm {
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 4]
        call dword ptr [edx + 0x2FC]
        ret  4
    }
}
// obj->vf132(a, b) entered with EAX = eaxIn and EDX = its vtable, as the original (`mov eax,[0x6643D8] ... mov edx,[ecx] ; push ; push`).
__declspec(naked) uint32_t __fastcall ZBaseGeom_SetOwnerDraw_Vf132(void* /*obj*/, uint32_t /*eaxIn*/, void* /*a*/, void* /*b*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x210]
        ret  8
    }
}

inline void* SysIfp() { return h2::gp(h2::g<uint32_t>(0x006643D8)); }

inline uint32_t ClassFlags(void* extra) { return extra ? h2::rd<uint32_t>(h2::rdp(extra, 0xC), 0x23) : 0x200002u; }

inline void* Container(void* self) {
    void* e = h2::rdp(self, 0x50);
    if (e) e = h2::rdp(e, 0x54);
    return h2::callThis<void*>(0x005BDAC0, h2::rdp(e, 8));
}
} // namespace

uint32_t __fastcall ZBaseGeom_SetOwnerDraw(void* self, void* /*edx*/, uint32_t bOwnerDraw) {
    uint8_t* const t = (uint8_t*)self;
    uint32_t eax = h2::rd<uint32_t>(t, 0x3C);
    if ((uint8_t)bOwnerDraw != 0) {
        if (eax & 0x200000u) return eax;
        h2::callThis<uint32_t>(0x005BAD80, self, 0u);
        const uint32_t f = h2::rd<uint32_t>(t, 0x3C);
        if (f & 0x40000u) {
            if (h2::rd<uint32_t>(t, 0x64) != 0 && (uint8_t)f != 0) {
                void* const c = Container(self);
                if (c) {
                    h2::vcall<uint32_t>(c, 193, self);
                    h2::wr<uint32_t>(t, 0x64, 0);
                }
            }
            uint8_t* const list = h2::callThis<uint8_t*>(0x005BB0F0, self);
            if (list) {
                while (h2::rd<uint8_t>(list, 0x1C) != 0)
                    h2::callThis<uint32_t>(0x005BF290, self, h2::rd<uint32_t>(list, 0));
                h2::vcall<uint32_t>(h2::rdp(h2::rdp(SysIfp(), 0x98), 4), 21, list);
                h2::callThis<uint32_t>(0x005BB120, self, 0u);
            }
        }
        h2::callThis<uint32_t>(0x005BBFA0, self, 0x200000u, 0u);
    } else {
        if (!(eax & 0x200000u)) return eax;
        h2::callThis<uint32_t>(0x005BBFA0, self, 0u, 0x200000u);
        const uint32_t f = h2::rd<uint32_t>(t, 0x3C);
        if (f & 0x200C00u) return f;
        if (f & 0x40000u) {
            if (h2::rd<uint32_t>(t, 0x64) == 0 && (uint8_t)f != 0) {
                void* const c = Container(self);
                if (c) h2::wr<uint32_t>(t, 0x64, ZBaseGeom_SetOwnerDraw_Vf191(c, nullptr, self));
            }
            h2::callThis<uint32_t>(0x005BE4D0, self);
        }
        h2::callThis<uint32_t>(0x005BAA80, self, 0u);
    }

    void* const extra = h2::rdp(t, 0x54);
    eax = (uint32_t)(uintptr_t)extra;
    if (ClassFlags(extra) & 0x100000u) {
        for (void* ch = h2::rdp(extra, 0x50); ch != nullptr; ch = h2::rdp(ch, 0x60))
            eax = h2::callThis<uint32_t>(0x005BE310, ch, bOwnerDraw);
    }
    const uint32_t prim = h2::rd<uint32_t>(t, 0x68);
    if (prim != 0 && h2::rd<uint16_t>(t, 0x5A) != 0) {
        eax = ClassFlags(h2::rdp(t, 0x54));
        if (!(eax & 0x800000u)) {
            const uint32_t k = h2::g<uint32_t>(0x006643D8);
            eax = ZBaseGeom_SetOwnerDraw_Vf132(h2::rdp(h2::gp(k), 0x170C), k, self, (void*)(uintptr_t)prim);
        }
    }
    if (h2::rd<uint32_t>(t, 0x68) != prim) h2::wr<uint32_t>(t, 0x3C, h2::rd<uint32_t>(t, 0x3C) | 0x100000u);
    return eax;
}

} // namespace h2::impl
