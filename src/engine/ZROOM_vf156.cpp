// ZROOM vtable slot 156 -- 0x0044F060 -- sibling of ZROOM_vf157 with one more argument: forward (obj, a2, a3) to the base handler 0x0043FF30; when obj->+0x54 is an object whose +0xC object
// has the type id 0x200015 at +0x23, resolve obj through the engine (0x00424300) and call this->vf207 with the result.
//
//   uint32_t __thiscall ZROOM_vf156(ZROOM* this, void* obj, uint32_t a2, uint32_t a3);      // RET 12; EAX: see below
//
// 0x0043FF30(this, obj, a2, a3);                                 // __thiscall, RET 12, result ignored (EAX is overwritten next)
// p = obj->+0x54;                                                // EAX
// if (p == 0) return 0;                                          // EAX = p = 0
// if ([[p+0xC] + 0x23] != 0x200015) return p;                    // unaligned dword compare; EAX = p (the non-zero pointer)
// engine = [[0x006A8C64] + 0x98];  vt = [this];                  // g_pSysInterface (pointer global, unchecked); vt is kept in EBX (NOT re-read after the next call)
// r = 0x00424300(engine, obj);                                   // __thiscall, RET 4 (`mov ecx,[ecx+4]; jmp 0x428370`), result = EAX (full write; audit: non-leaky)
// return vt[0x33C/4](this, r);                                   // slot 207, RET 4, EAX = its result
// Callee-EAX: slot 207 is called through `this` (ZROOM has no descendants in data/vtables_raw.json): its only target 0x0044EE70 writes EAX on every path (tools/audit_callee_eax.py: not
// leaky), so the plain call returns the original's full EAX; the direct callees 0x0043FF30 (result ignored) and 0x00424300 (full write) do not reach the return value otherwise.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZROOM_vf156.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf156(void* self, void* /*edx*/, void* obj, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043FF30, self, obj, a2, a3);
    const uint32_t p = h2::rd<uint32_t>(obj, 0x54);
    if (p == 0) return p;
    const void* const q = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x0C);
    if (h2::rd<uint32_t>(q, 0x23) != 0x00200015u) return p;
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, engine, obj);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x33C);
    return reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(static_cast<uintptr_t>(fn))(self, r);
}

} // namespace h2::impl
