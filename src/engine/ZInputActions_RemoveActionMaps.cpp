// ZInputActions_RemoveActionMaps -- 0x004082A0 -- actions.cpp: remove every entry of the action-map enumerator at this+0x121C; each removed object is destroyed (0x00409C70) and freed (0x004029D0).
//
//   uint32_t __thiscall ZInputActions_RemoveActionMaps(void* this);   // plain RET, no stack argument; EAX = the caller's EAX when this+0x121C == 0, else 0 (the loop ends on a tested-zero buffer dword)
//
//   e = [this+0x121C];  if (e == 0) return entryEax;           // `jz` to the epilogue with EAX untouched -> second parameter entryEax
//   e.vf18(&buf);                                              // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   edi = [this+0x121C].vf20(&buf);                            // call [vt+0x50], one stack arg; the result is kept in EDI
//   while (dword buf[0] != 0) {                                // mov eax,[esp+8] ; test eax,eax
//       [this+0x121C].vf17(&buf);                              // call [vt+0x44], one stack arg, result ignored
//       if (edi != 0) { 0x00409C70(edi /*ECX*/);  0x004029D0(edi); }   // 0x00409C70: __thiscall, no stack arg, plain RET; 0x004029D0: __cdecl, one argument (RET, caller add esp,4)
//       edi = [this+0x121C].vf20(&buf);
//   }
//   return 0;                                                  // EAX = the tested buffer dword = 0
//
// Slots: the enumerator's (this+0x121C) slots 17 / 18 / 20, class not known (slot = offset/4), mock arity from the pushes. Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// No callee result reaches EAX (the loop's last EAX is the tested-zero buffer dword), so plain calls are enough.
// Verified in the function lab (tests/lab/ZInputActions_RemoveActionMaps.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZInputActions_RemoveActionMaps(void* self, uint32_t entryEax) {
    void* const e = h2::rdp(self, 0x121C);
    if (e == nullptr) return entryEax;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    uint32_t edi = h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 20, static_cast<void*>(buf));
    while (h2::rd<uint32_t>(buf, 0) != 0u) {
        h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 17, static_cast<void*>(buf));
        if (edi != 0u) {
            h2::callThis<uint32_t>(0x00409C70, reinterpret_cast<void*>(static_cast<uintptr_t>(edi)));
            h2::callCdecl<uint32_t>(0x004029D0, edi);
        }
        edi = h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 20, static_cast<void*>(buf));
    }
    return 0u;
}

} // namespace h2::impl
