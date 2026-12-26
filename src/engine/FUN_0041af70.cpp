// FUN_0041af70 -- 0x0041AF70 -- sysmemps2new.cpp: for every entry returned by the enumerator object at this+0x20, build a 50-character '.'/'x' map of its flag dwords in a 0x40-byte frame buffer.
//
//   uint32_t __thiscall FUN_0041af70(void* this, uint32_t unused);   // RET 4 (the stack argument is never read); EAX = 0 when the enumerator exists (the loop ends on a 0 vf21 result), else the CALLER's EAX
//
//   o = [this+0x20];  if (o == 0) return entryEax;       // `jz` straight to the epilogue: EAX untouched -> second parameter `entryEax` (the hook stub passes the caller's EAX in EDX)
//   o.vf18(&buf);                                          // call [vt+0x48], one stack arg (the 0x40-byte local, `sub esp,0x40`), result ignored
//   while ((x = [this+0x20].vf21(&buf)) != 0) {             // call [vt+0x54], one stack arg; [this+0x20] is re-read before every call
//       p = [x+0xC];  for (i = 0; i != 0x32; ++i) { buf[0x0C+i] = ([p+4*i] == 0) ? '.' : 'x'; }     // bytes at [esp+i+0x10] with the frame base = esp+4
//   }
//   return 0;
//
// Slots are those of the vtable of the object stored at this+0x20 (class not known: slot = offset/4); mock arity from the pushes. Frame room: the original's 0x40 bytes (R2); the mocks fill all 0x40.
// Verified in the function lab (tests/lab/FUN_0041af70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041af70(void* self, uint32_t entryEax, uint32_t /*unused*/) {
    void* o = h2::rdp(self, 0x20);
    if (o == nullptr) return entryEax;
    uint8_t buf[0x40];
    h2::vcall<uint32_t>(o, 18, static_cast<void*>(buf));
    for (;;) {
        o = h2::rdp(self, 0x20);
        void* const x = reinterpret_cast<void*>(h2::vcall<uint32_t>(o, 21, static_cast<void*>(buf)));
        if (x == nullptr) return 0u;
        void* const p = h2::rdp(x, 0xC);
        for (uint32_t i = 0; i != 0x32u; ++i) {
            buf[0x0C + i] = (h2::rd<uint32_t>(p, 4u * i) == 0u) ? '.' : 'x';
        }
    }
}

} // namespace h2::impl
