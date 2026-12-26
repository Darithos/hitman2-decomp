// ZLNKOBJ vtable slot 181 -- 0x0047F480 -- store a flag byte at +0x70; when it is CLEARED, register a ZMsg name and send the "object changed" message (vf71) to this.
//
//   uint32_t __thiscall ZLNKOBJ_vf181(ZLNKOBJ* this, uint32_t flag);       // RET 4; only the low byte of `flag` is read; EAX: see below. `entryEax` = the caller's EAX at the call
//
// al = (uint8)flag;  this->0x70 = al;                                   // `mov al,[esp+4]; mov [esi+0x70],al`
// if (al != 0) return (entryEax & 0xFFFFFF00) | al;                     // AL is the only register written on this path: bits 8..31 are the CALLER's EAX
// id  = 0x004206E0([0x006A8C64]->0x98, 0x00687824, 0, 0x006877F4, 0x681);   // RegisterZMsg: __thiscall, 4 stack args (RET 0x10); kept in EDI, FULL EAX (arguments are address-of globals)
// com = 0x00422270([0x006A8C64]->0x98);                                 // `lea eax,[ecx+0x1C4B]`: the scene COM object (RET 0, full write)
// local = 0;                                                            // the original reuses its own argument slot as a 4-byte out-parameter
// com->vf34(0x006862B0, &local);                                        // vtable +0x88, __thiscall, RET 8; result ignored
// vt = this->vtable;                                                    // `mov ebx,[esi]`: read BEFORE the next call, not re-read after it
// ref = 0x00424310([0x006A8C64]->0x98, this);                           // GeomPtrToRef: __thiscall, 1 stack arg (RET 4); a full write of EAX
// return vt[0x11C/4](this, local /*re-read after the call*/, id, ref);  // __thiscall, RET 0xC (3 stack args); its result stays in EAX
// g_pSysInterface (0x006A8C64, a global POINTER) is read three times (once before each of the three engine-object calls).
// Callee-EAX: this->vf71 (receiver `this`: ZLNKOBJ and descendants; tools/audit_callee_eax.py finds no leaky slot-71 target in that hierarchy) and 0x004206E0 / 0x00424310 / 0x00422270
// (audit: all non-leaky) write the whole EAX on every path, so plain calls give the original's EAX. The only partial-EAX path is the AL one above (entryEax).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf181.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf181(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t al = static_cast<uint8_t>(flag);
    h2::wr<uint8_t>(self, 0x70, al);
    if (al != 0) return (entryEax & 0xFFFFFF00u) | al;
    const void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, e1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00687824))), 0u,
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006877F4))), 0x681u);
    const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com = h2::callThis<const void*>(0x00422270, e2);
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x006862B0), &local);
    const void* const e3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, e3, self);
    const uint32_t loc = *reinterpret_cast<volatile uint32_t*>(&local);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
    return reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(self, loc, id, ref);
}

} // namespace h2::impl
