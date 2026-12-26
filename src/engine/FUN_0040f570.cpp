// FUN_0040f570 -- 0x0040F570 -- vtable method: open a file through slot 3, write a buffer through slot 14, close the handle through slot 7.
//
//   uint32_t __thiscall FUN_0040f570(void* this, uint32_t path, uint32_t buf, uint32_t count);      // RET 0xC: three stack arguments; vtable slot 25 of the class at 0x0063BA40 (data ref 0x0063BAA4)
//
//   h = this.vf3(path);                                              // call [vt+0x0C], ECX = this, 1 stack argument (0x0040EDD0: open for writing, returns the handle or 0)
//   if (h == 0) return 0;                                            // EAX = EDI = 0
//   this.vf14(h, buf, count);                                        // call [vt+0x38], 3 stack arguments pushed count, buf, h (0x0040F1C0: WriteFile wrapper); the result is dead
//   return this.vf7(h);                                              // call [vt+0x1C], 1 stack argument (0x0040EE10 = jmp CloseHandle); its EAX is the function's EAX
//
// The vtable pointer is re-read before every virtual call (`mov edx,[esi]`). `h` is kept in EDI across the calls (never re-read from memory).
// EAX AT THE RET: the slot-7 result in full (0x0040EE10 jumps into KERNEL32!CloseHandle, which writes all of EAX; no other vtable holds this class's slot 3, so no subclass overrides slot 7: a plain
// virtual call is enough, no EAX preload), or 0 when the open failed.
// Verified in the function lab (tests/lab/FUN_0040f570.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f570(void* self, void* /*edx*/, uint32_t path, uint32_t buf, uint32_t count) {
    const uint32_t h = h2::vcall<uint32_t>(self, 3, path);
    if (h == 0u) return 0u;
    h2::vcall<uint32_t>(self, 14, h, buf, count);
    return h2::vcall<uint32_t>(self, 7, h);
}

} // namespace h2::impl
