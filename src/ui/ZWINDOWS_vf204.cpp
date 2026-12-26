// ZWINDOWS vtable slot 204 -- 0x004BE1D0 -- create an entry in the list object at this+0x98 (vf32) after notifying this.vf205, then fill the entry; returns the entry.
//
//   void* __thiscall ZWINDOWS_vf204(ZWINDOWS* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = the entry pointer
//
// r  = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, a3);        // GeomPtrToRef, __thiscall, 1 stack arg; full-EAX writer; kept in EBX
// vt = this->vtable;                                            // ebp = [esi]: read BEFORE the next calls and used for vf205 even if the table pointer changes meanwhile
// copy = a2 via 0x005E5F20(&slot /*ECX*/, &a2);                 // a copy constructor for the by-value argument: `*(uint32_t*)ecx = **(uint32_t**)(esp+4)`, RET 4; the dword slot was pushed
//                                                               // with the garbage ECX of the previous call and is overwritten by the copy
// vt[205](this, a1, copy, a3);                                  // vtable +0x334, 3 stack args (RET 0xC: the slot and a3 were pushed before the copy call and are consumed here); result ignored
// e = (this+0x98).vf32(a1, a4, 0);                              // vtable +0x80 of the object at this+0x98 (its vtable pointer read after vf205), 3 stack args (RET 0xC)
// e->0x4 = a1;  e->0xC = (uint8_t)a5;  e->0x0 = r;  e->0x8 = a2;   // in this order; e is used unchecked
// return e;
// Callee-EAX: the result of vf32 is a record pointer that is written through at once (a callee that returned without writing EAX would corrupt memory), so it is a full-EAX writer; the
// vf205 result is overwritten. 0x00424310 -> 0x004283E0 / 0x00428370 write the full EAX on every path; 0x005E5F20 returns ECX (not used here).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZWINDOWS_vf204.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZWINDOWS_vf204(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, eng, a3);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                          // mov ebp,[esi]
    uint32_t copy = 0u;
    h2::callThis<uint32_t>(0x005E5F20, &copy, &a2);
    reinterpret_cast<void(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(
        h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x334))(self, a1, copy, a3);
    void* const sub = static_cast<uint8_t*>(self) + 0x98;
    void* const e = h2::vcall<void*>(sub, 32, a1, a4, 0u);
    h2::wr<uint32_t>(e, 0x4, a1);
    h2::wr<uint8_t>(e, 0xC, static_cast<uint8_t>(a5));
    h2::wr<uint32_t>(e, 0x0, r);
    h2::wr<uint32_t>(e, 0x8, a2);
    return e;
}

} // namespace h2::impl
