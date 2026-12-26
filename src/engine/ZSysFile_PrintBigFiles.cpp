// ZSysFile_PrintBigFiles -- 0x0040EA30 -- sysfile.cpp: walk the file list of the object at this+4 and call vf5 of every entry with the string 0x0068350C.
//
//   uint32_t __thiscall ZSysFile_PrintBigFiles(void* this);   // plain RET, no stack args (ECX = this read first); EAX = 0 when this+4 was non-null (the loop only ends on a null vf21 result), else the CALLER's EAX
//
//   o = [this+4];  if (o == 0) return entryEax;           // `jz` straight to the epilogue: EAX untouched -> second parameter `entryEax` (the hook stub passes the caller's EAX in EDX)
//   o.vf18(&buf);                                         // call [vt+0x48], one stack arg (the 12-byte local, `sub esp,0xC`), result ignored
//   while ((x = [this+4].vf21(&buf)) != 0) {               // call [vt+0x54], one stack arg; [this+4] is re-read before every call
//       y = [x];  y.vf5(0x0068350C);                       // call [vt+0x14], ECX = y, one stack arg
//   }
//   return 0;                                              // the last vf21 result (tested zero)
//
// Slots are those of the vtable of the object stored at this+4 (class not known here: slot = offset/4). Mock arity read from the pushes (one argument each), not from a real slot target.
// Verified in the function lab (tests/lab/ZSysFile_PrintBigFiles.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSysFile_PrintBigFiles(void* self, uint32_t entryEax) {
    void* o = h2::rdp(self, 4);
    if (o == nullptr) return entryEax;
    uint32_t buf[3];                                       // the original's 12-byte frame
    h2::vcall<uint32_t>(o, 18, static_cast<void*>(buf));
    for (;;) {
        o = h2::rdp(self, 4);
        void* const x = reinterpret_cast<void*>(h2::vcall<uint32_t>(o, 21, static_cast<void*>(buf)));
        if (x == nullptr) return 0u;
        void* const y = h2::rdp(x, 0);
        h2::vcall<uint32_t>(y, 5, static_cast<uint32_t>(0x0068350Cu));
    }
}

} // namespace h2::impl
