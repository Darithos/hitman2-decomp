// FUN_004cf1f0 -- 0x004CF1F0 (doors.cpp) -- sets this[0x53] = 1, asks the owner for an object (slot 10) and calls its slot 23, optionally releases / re-creates the two gate objects according to the
// mode word this[0x1FB], then tail-jumps to 0x004CE610 on the same object.
//
//   uint32_t __thiscall FUN_004cf1f0(void* this);    // plain RET, no stack argument; ECX = this read first; EAX = the result of 0x004CE610 (tail jump)
//
//   [this+0x53] = 1;                                  // dword store at an unaligned offset
//   o = this.vf10();                                  // slot 10 (+0x28), no argument; vtable = [this] (the receiver is `this`; this function stores no vtable: "receiver unknown slot 10 / 23")
//   o.vf23(0x10, 0);                                  // slot 23 (+0x5C), TWO arguments (pushed 0, 0x10), result ignored
//   v = this[0x1FB];
//   v == 0 : 0x00592AF0(this[0x1FF]);  0x00592AF0(this[0x203]);                // __stdcall (RET 4, no ECX use), result ignored; then fall into the v == 1 code
//   v <= 1 : this[0x207] = 0x004CF790(this, this[0x1EB]);                      // __thiscall, one stack argument, RET 4
//   return 0x004CE610(this);                          // `jmp 0x004CE610` with ECX = this: the target takes no stack arguments (plain RET): tail jmp 0x004CE610 as call, target takes no stack args
// Callee-EAX: 0x004CE610 (a list walk) ends with the result of a virtual call on every reachable path; the entry EAX of the tail jump never reaches the caller. 0x004CF790 writes all of EAX; the slot
// results (10, 23) are not returned (slot 10's result is dereferenced as the object pointer).
// Verified in tests/lab/FUN_004cf1f0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cf1f0(void* self, void* /*edx*/) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                  // `mov eax,[esi]` (the vtable is read before the store; the store cannot alias it)
    (void)vt;
    h2::wr<uint32_t>(self, 0x53, 1u);
    void* const o = h2::vcall<void*>(self, 10);
    h2::vcall<uint32_t>(o, 23, 0x10u, 0u);
    const uint32_t v = h2::rd<uint32_t>(self, 0x1FB);
    if (v == 0u) {
        h2::callStd<uint32_t>(0x00592AF0, h2::rd<uint32_t>(self, 0x1FF));
        h2::callStd<uint32_t>(0x00592AF0, h2::rd<uint32_t>(self, 0x203));
    }
    if (v <= 1u) {
        h2::wr<uint32_t>(self, 0x207, h2::callThis<uint32_t>(0x004CF790, self, h2::rd<uint32_t>(self, 0x1EB)));
    }
    return h2::callThis<uint32_t>(0x004CE610, self);
}

} // namespace h2::impl
