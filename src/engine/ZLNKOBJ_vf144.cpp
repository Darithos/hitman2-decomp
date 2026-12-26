// ZLNKOBJ vtable slot 144 -- 0x0047F620 -- look up two named geometry references (two scene-COM strings) and store them at this+0xE9 and this+0xED; when the first one is not found,
// ask the engine object's helper (engine+0xAD8) vf144 for a replacement.
//
//   uint32_t __thiscall ZLNKOBJ_vf144(ZLNKOBJ* this);          // plain RET; EAX: see below
//
// engine = [0x006A8C64]->0x98;                                  // g_pSysInterface is a global POINTER (unchecked); re-read before EVERY call below (five reads in all)
// com = 0x00422270(engine);                                     // `lea eax,[ecx+0x1C4B]` (scene COM object; RET 0, full write)
// local = 0;  com->vf34(0x00687850, &local);                    // vtable +0x88, __thiscall, RET 8; result ignored; `local` is the 4 bytes of the pushed ECX slot
// esi = 0x00424330(engine', local);                             // GeomRefToPtr: __thiscall, 1 stack arg (RET 4); kept in ESI
// com = 0x00422270(engine'');  local = 0;  com->vf34(0x0068783C, &local);
// ebx = 0x00424330(engine''', local);                           // kept in EBX; EAX == EBX here
// if (esi) { this->0xE9 = esi; }                                // EAX stays = ebx
// else     { eax = engine''''->0xAD8->vf144(0x00687850, 0);     // vtable +0x240 of the object stored at engine+0xAD8: __thiscall, RET 8; EAX = ITS result
//            this->0xE9 = eax; }
// if (ebx) this->0xED = ebx;
// return eax;                                                   // = ebx on the esi path, else the vf144 result
// EAX AT THE RET / callee-EAX: the vf144 callee is a virtual method of an unknown class (receiver loaded from engine+0xAD8) and tools/audit_callee_eax.py finds one leaky slot-144
// target (0x0043BA90: it can return after writing only AL), so its result's bits 8..31 may be the EAX AT THE CALL: the original does `mov eax,[ecx]` (the vtable pointer) and
// calls with ECX = the object, EDX = the engine object. The call goes through a naked thunk that preloads ECX, EAX and EDX like that. The other calls (0x00424330, 0x00422270)
// are non-leaky (their EAX is only kept in ESI/EBX or tested).
// Globals: 0x006A8C64 (pointer, read 5 times; address-of 0x00687850 / 0x0068783C passed as ADDRESSES). Verified in the function lab (tests/lab/ZLNKOBJ_vf144.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push b ; push a ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX (RET 8)
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf144_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf144(void* self, void* /*edx*/) {
    uint32_t local = 0;
    const void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com1 = h2::callThis<const void*>(0x00422270, e1);
    local = 0;
    h2::vcall<uint32_t>(com1, 0x88 / 4, h2::gaddr(0x00687850), &local);
    const uint32_t ref1 = *reinterpret_cast<volatile uint32_t*>(&local);
    const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t esi = h2::callThis<uint32_t>(0x00424330, e2, ref1);
    const void* const e3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com2 = h2::callThis<const void*>(0x00422270, e3);
    local = 0;
    h2::vcall<uint32_t>(com2, 0x88 / 4, h2::gaddr(0x0068783C), &local);
    const uint32_t ref2 = *reinterpret_cast<volatile uint32_t*>(&local);
    const void* const e4 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ebx = h2::callThis<uint32_t>(0x00424330, e4, ref2);
    uint32_t eax;
    if (esi != 0) {
        h2::wr<uint32_t>(self, 0xE9, esi);
        eax = ebx;
    } else {
        const void* const e5 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const obj = h2::rdp(e5, 0xAD8);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);                                  // mov eax,[ecx]: the vtable pointer is EAX at the call
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x240);
        eax = ZLNKOBJ_vf144_CallEax2(static_cast<uintptr_t>(fn), ptrBits(obj), vt, ptrBits(e5), ptrBits(h2::gaddr(0x00687850)), 0u);
        h2::wr<uint32_t>(self, 0xE9, eax);
    }
    if (ebx != 0) h2::wr<uint32_t>(self, 0xED, ebx);
    return eax;
}

} // namespace h2::impl
