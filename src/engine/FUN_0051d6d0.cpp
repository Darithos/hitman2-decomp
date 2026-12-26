// FUN_0051d6d0 -- 0x0051D6D0 -- zhitman2.cpp: a ZHITMAN2 weapon-selection step. item = the argument, or (when null) the current item this->vf309
// (+0x4D4) which must pass item->vf115(0x1007D2) (+0x1CC, a type test; AL = 0 -> return). mode = 1 / 2 when [this+0x1178] is set and item is
// this->vf311 (+0x4DC) / this->vf310 (+0x4D8). If item->vf206 (+0x338) is 0 or [this+0x1178] & mode: when this 0x0051DB40(item) (the ammo clip count)
// or the byte [[g_pSysInterface+0x98]+0xB98] is non-zero -> "draw" path: unless this->vf239(13) / vf239(12) (+0x3BC) say no, set [this+0x1177] = 1 when
// item->vf206 is 0, this->vf303(item) (+0x4BC), [this+0x1181] = 1, 0x0051DCC0(item), [this+0x1178] &= ~mode. Else ("holster" path): unless item->vf204
// (+0x330), [this+0x1186] == 0, this->vf239(14) or vf239(15) say so, this->vf304(item) (+0x4C0).
//
//   uint32_t __thiscall FUN_0051d6d0(void* item);   // RET 4
//
// EAX AT THE RET: the result of the last call on every early return (item->vf115, item->vf204, this->vf239 with AL != 0), 0 when [this+0x1186] == 0,
// this->vf304's result, or the new [this+0x1178] value. Callee-EAX rule: each virtual call whose result can reach EAX goes through a naked preload thunk
// (U6_VEax0 / U6_VEax1) that enters the callee with the EAX the original has there: item (vf115), [item] (vf204), [this+0x1186] (vf239(14)), [this]
// (vf239(15) / vf239(13)), the previous vf239 result (vf239(12) / vf304). 0x004709E0 (ZHITMAN2's slot 239) is a known partial-EAX callee.
// Slots: this = ZHITMAN2 (data/vtables_raw.json, ZHITMAN2 vtable: 239 = 0x004709E0 RET 4, 303 = 0x00483DB0 RET 4, 304 = 0x00483E50 RET 4,
// 309 / 310 / 311 RET 0); item: 115 (RET 4 in the ZItem family), 204 / 206 (ZItemWeapon 0x00475C20 / 0x00476F10, RET 0; mixed-pop candidates, see the
// report: a popping receiver would also break the original's pop-based epilogue). Direct calls 0x0051DB40 / 0x0051DCC0 (thiscall, RET 4). Global
// 0x006A8C64 (pointer, read once on the draw test).
// Verified in the function lab (tests/lab/FUN_0051d6d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// call [[obj]+off] with ECX = obj and EAX = eaxIn, no stack argument (the callee may return without writing EAX).
__declspec(naked) uint32_t __fastcall U6_VEax0(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        add  eax, dword ptr [esp + 4]
        mov  eax, dword ptr [eax]
        xchg eax, edx
        call edx
        ret  4
    }
}
// call [[obj]+off](arg) with ECX = obj and EAX = eaxIn, one stack argument popped by the callee (RET 4).
__declspec(naked) uint32_t __fastcall U6_VEax1(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        add  eax, dword ptr [esp + 4]
        mov  eax, dword ptr [eax]
        xchg eax, edx
        push dword ptr [esp + 8]
        call edx
        ret  8
    }
}
uint32_t U32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_0051d6d0(void* self, void* /*edx*/, void* item) {
    void* it = item;
    uint32_t eax;
    if (it == nullptr) {
        it = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 309)));      // +0x4D4
        eax = U6_VEax1(it, U32(it), 0x1CC, 0x1007D2u);                                             // item->vf115(0x1007D2)
        if (static_cast<uint8_t>(eax) == 0) return eax;
    }
    uint32_t mode = 0;
    if (rd<uint32_t>(self, 0x1178) != 0) {
        if (U32(it) == h2::vcall<uint32_t>(self, 311)) mode = 1;                                   // +0x4DC
        else if (U32(it) == h2::vcall<uint32_t>(self, 310)) mode = 2;                              // +0x4D8
    }
    bool draw = false;
    if (h2::vcall<uint32_t>(it, 206) == 0 || (rd<uint32_t>(self, 0x1178) & mode) != 0) {          // +0x338
        if (h2::callThis<uint32_t>(0x0051DB40, self, it) != 0) draw = true;
        else if (rd<uint8_t>(rdp(h2::gp(0x006A8C64), 0x98), 0xB98) != 0) draw = true;
    }
    if (!draw) {
        eax = U6_VEax0(it, rd<uint32_t>(it, 0), 0x330);                                            // item->vf204
        if (static_cast<uint8_t>(eax) != 0) return eax;
        eax = rd<uint32_t>(self, 0x1186);
        if (eax == 0) return eax;
        eax = U6_VEax1(self, eax, 0x3BC, 0xE);                                                     // this->vf239(14)
        if (static_cast<uint8_t>(eax) != 0) return eax;
        eax = U6_VEax1(self, rd<uint32_t>(self, 0), 0x3BC, 0xF);                                   // this->vf239(15)
        if (static_cast<uint8_t>(eax) != 0) return eax;
        return U6_VEax1(self, eax, 0x4C0, U32(it));                                                // this->vf304(item)
    }
    eax = U6_VEax1(self, rd<uint32_t>(self, 0), 0x3BC, 0xD);                                       // this->vf239(13)
    if (static_cast<uint8_t>(eax) != 0) return eax;
    eax = U6_VEax1(self, eax, 0x3BC, 0xC);                                                         // this->vf239(12)
    if (static_cast<uint8_t>(eax) != 0) return eax;
    if (h2::vcall<uint32_t>(it, 206) == 0) wr<uint8_t>(self, 0x1177, 1);                          // +0x338
    h2::vcall<uint32_t>(self, 303, it);                                                            // +0x4BC
    wr<uint8_t>(self, 0x1181, 1);
    h2::callThis<uint32_t>(0x0051DCC0, self, it);
    const uint32_t v = rd<uint32_t>(self, 0x1178) & ~mode;
    wr<uint32_t>(self, 0x1178, v);
    return v;
}

} // namespace h2::impl
