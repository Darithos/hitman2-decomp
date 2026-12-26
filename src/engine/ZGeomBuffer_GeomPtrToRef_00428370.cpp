// ZGeomBuffer_GeomPtrToRef_00428370 -- 0x00428370 -- geombuffer.cpp: convert a geometry pointer to a reference (handle); inverse of ZGeomBuffer_GeomRefToBasePtr (0x00428400).
//
//   uint32_t __thiscall ZGeomBuffer_GeomPtrToRef_00428370(void* this, uint32_t ptr);   // RET 4; ECX read; EAX = 0 / a reference (full EAX: `mov eax,ebx` / `xor eax,eax` on every path)
//
//   if (ptr == 0) return 0;
//   if ([this+0x24] != 0 && ptr >= 0x00472240([this+0x14]) + [this+0x28]) {      // unsigned compare; 0x00472240: __thiscall, plain RET, returns the buffer base
//       ref = 0x004282C0(this, ptr);                                               // __thiscall, RET 4: lookup of an existing handle
//       if (ref == 0) { ref = 0x004282F0(this, ptr); 0x004282D0(this, ptr, ref); } // RET 4 / RET 8: allocate and register a handle (args: ptr, ref)
//       return ref;
//   }
//   return (ptr - 0x00472240([this+0x14])) | 0x40000000;                           // direct offset form
//
// The three callee RETs were read from their asm (calls.txt: 0x4282C0 RET 4, 0x4282F0 RET 4, 0x4282D0 RET 8); 0x4282C0 and 0x4282D0 do not read ECX (the original still loads it: `this` is passed on).
// Verified in the function lab (tests/lab/ZGeomBuffer_GeomPtrToRef_00428370.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_GeomPtrToRef_00428370(void* self, void* /*edx*/, uint32_t ptr) {
    if (ptr == 0u) return 0u;
    if (h2::rd<uint32_t>(self, 0x24) != 0u) {
        const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
        if (ptr >= base + h2::rd<uint32_t>(self, 0x28)) {
            uint32_t ref = h2::callThis<uint32_t>(0x004282C0, self, ptr);
            if (ref == 0u) {
                ref = h2::callThis<uint32_t>(0x004282F0, self, ptr);
                h2::callThis<uint32_t>(0x004282D0, self, ptr, ref);
            }
            return ref;
        }
    }
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    return (ptr - base) | 0x40000000u;
}

} // namespace h2::impl
