// ZTARGET_CallBackAndRemove -- 0x0046FF10 -- ziklnkobj.cpp, drains the target's pending callback records: repeatedly asks 0x0046FCC0 for the next record, and for every record that carries a
// callback runs `0x0046FC90(this, 0, 0, 0, -1)` (a "remove" call with an all-default range) and then the callback itself with ECX = record.ptr4 + offset (the function's own argument).
//
//   uint32_t __thiscall ZTARGET_CallBackAndRemove(void* this, uint32_t offset);       // RET 4
//
//   for (;;) {
//       rec = 0x0046FCC0(this, buf);                 // __thiscall, ONE stack argument = the 16-byte out buffer buf[4] (the original's local at [esp+0x14]), RET 4; returns a record pointer
//       fn = rec[0];  p4 = rec[1];  buf[2] = rec[2];  buf[3] = rec[3];        // the original copies fields +8/+0xC of the record into the buffer's dwords 2 and 3 (never read again)
//       if (fn == 0) return rec;                     // EAX = the record pointer of the LAST 0x0046FCC0 call
//       0x0046FC90(this, 0, 0, 0, 0xFFFFFFFF);       // __thiscall, four stack arguments (the original pushes a 16-byte block {0,0,0,-1}), RET 16
//       fn(p4 + offset);                             // `mov eax,[esp+0x28] ; lea ecx,[ebx+eax] ; call edi`: [esp+0x28] after the block was popped is the function's own stack argument;
//                                                    // fn is a method pointer read from the record, ECX = p4 + offset, no stack argument
//   }
//
// EAX: the record pointer returned by the last 0x0046FCC0 call (it is dereferenced, so it is the callee's own full EAX). The callback's result is ignored. The callback pop count is not known (it
// is a pointer from data): the original pushes nothing for it, so it is called with no stack argument. Alignment filler inside the size, NOT reproduced: pad 0x0046FF1D(3 bytes `lea ecx,[ecx]`,
// executed once before the loop). Callers: thiscall (ECX read first), RET 4 (ZTARGET_Remove 0x0046FF80 pushes one argument). Size 109.
// Verified in the function lab (tests/lab/ZTARGET_CallBackAndRemove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTARGET_CallBackAndRemove(void* self, void* /*edx*/, uint32_t offset) {
    uint32_t buf[4];                                                  // the 16 bytes at [esp+0x14] of the original (the callee fills them)
    for (;;) {
        void* const rec = h2::callThis<void*>(0x0046FCC0, self, static_cast<void*>(buf));
        const uint32_t fn = h2::rd<uint32_t>(rec, 0);
        const uint32_t p4 = h2::rd<uint32_t>(rec, 4);
        buf[2] = h2::rd<uint32_t>(rec, 8);
        buf[3] = h2::rd<uint32_t>(rec, 0xC);
        if (fn == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
        h2::callThis<uint32_t>(0x0046FC90, self, 0u, 0u, 0u, 0xFFFFFFFFu);
        reinterpret_cast<void(__fastcall*)(void*)>(static_cast<uintptr_t>(fn))(reinterpret_cast<void*>(static_cast<uintptr_t>(p4 + offset)));
    }
}

} // namespace h2::impl
