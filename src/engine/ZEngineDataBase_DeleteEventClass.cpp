// ZEngineDataBase::DeleteEventClass -- 0x0041C220 -- unlink an event from the engine's doubly linked event list, notify the object at this+8 and decrement the event count.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteEventClass(ZEngineDataBase* this, ZEventBase* ev);    // RET 4; EAX = the NEW event count (this[0x5D17] after the decrement)
//
//   prev = ev[0x52]; next = ev[0x56];                      // (fields at unaligned byte offsets)
//   if (prev != 0) prev[0x56] = ev[0x56];                  // unlink: previous.next = ev.next
//   else           this[0x5D13] = ev[0x56];                // no previous: list head = ev.next
//   if (ev[0x56] != 0) ev[0x56 -> next][0x52] = ev[0x52];  // next.prev = ev.prev   (ev[0x56] / ev[0x52] are RE-READ here: the store above may have aliased them)
//   flags = ev[8] & 0x10;  (read BEFORE the two stores below)
//   ev[0x52] = 0; ev[0x56] = 0;
//   if (flags == 0 && this[8] != 0)                        // object at this+8 (virtual slot 1, RET 4: the target of `call [edx+4]`)
//       this[8].vf1(ev[0x4E]);                             // ev[0x4E] read just before the call (dword)
//   this[0x5D17] = this[0x5D17] - 1;  return this[0x5D17] - 1;   // the counter is RE-READ after the virtual call (it may change it); EAX = the decremented value
//
// No globals, no local buffers. The virtual call's result is ignored (EAX is overwritten by `mov eax,[esi+0x5D17]`), so no callee-EAX concern.
// Verified in the function lab (tests/lab/ZEngineDataBase_DeleteEventClass.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall ZEngineDataBase_DeleteEventClass(void* self, void* /*edx*/, void* ev) {
    const uint32_t prev = h2::rd<uint32_t>(ev, 0x52);
    if (prev != 0) {
        const uint32_t nx = h2::rd<uint32_t>(ev, 0x56);
        h2::wr<uint32_t>(P(prev), 0x56, nx);
    } else {
        const uint32_t nx = h2::rd<uint32_t>(ev, 0x56);
        h2::wr<uint32_t>(self, 0x5D13, nx);
    }
    const uint32_t next = h2::rd<uint32_t>(ev, 0x56);
    if (next != 0) {
        const uint32_t pv = h2::rd<uint32_t>(ev, 0x52);
        h2::wr<uint32_t>(P(next), 0x52, pv);
    }
    const bool noNotify = (h2::rd<uint8_t>(ev, 8) & 0x10) == 0;
    h2::wr<uint32_t>(ev, 0x52, 0u);
    h2::wr<uint32_t>(ev, 0x56, 0u);
    if (noNotify) {
        const uint32_t obj = h2::rd<uint32_t>(self, 8);
        if (obj != 0) {
            const uint32_t arg = h2::rd<uint32_t>(ev, 0x4E);
            h2::vcall<uint32_t>(P(obj), 1, arg);
        }
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x5D17) - 1u;
    h2::wr<uint32_t>(self, 0x5D17, cnt);
    return cnt;
}

} // namespace h2::impl
