// ZLIST vtable slot 130 -- 0x00445330 -- convert its argument with the helper kept at g_pSysInterface+0x98 and hand the result to this object's own virtual method (slot 131).
//
//   uint32_t __thiscall ZLIST_vf130(ZLIST* this, void* p);          // RET 4; EAX = the result of the virtual call (see Callee-EAX)
//
// vt = *(uint32_t*)this;                                     (`mov edi,[esi]`: read BEFORE the helper call and kept in EDI: the helper cannot change which method is called)
// r = 0x00424310(g_pSysInterface->0x98 /*ECX*/, p);          // __thiscall, 1 stack arg (GeomPtrToRef -> 0x004283E0: returns 0 / the result of 0x00428370: a full-EAX writer on every path)
// return this.vf131(r);                                    // `call [edi+0x20C]`, __thiscall, 1 stack arg (RET 4), EAX = its result
// Callee-EAX: the receiver is `this`, so only ZLIST and the classes sharing this method (ZConditionList, ZActionArbiter; no subclass exists in datatables_raw.json) can be the target. Their slot-131
// methods are 0x00445300 (ZLIST/ZConditionList) and 0x00463420 (ZActionArbiter): every one of them writes EAX before any `ret` (`mov eax,fs:[0]` / `mov eax,[esi+0x18]` / `mov eax,[esi+0x40]` ... and then
// their own calls), so the result does not depend on the EAX at the entry: a plain call result is the original's EAX and no thunk is needed. The lab mock writes a full random EAX.
// Global read: 0x006A8C64 (pointer, read once, unchecked).
// Verified in the function lab (tests/lab/ZLIST_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIST_vf130(void* self, void* /*edx*/, void* p) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, p);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x20C);
    return reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(static_cast<uintptr_t>(fn))(self, r);
}

} // namespace h2::impl
