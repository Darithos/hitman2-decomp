// ZGeomBuffer_GeomRefToBasePtr -- 0x00428400 -- geombuffer.cpp: convert a geometry reference (handle) to a pointer.
//
//   uint32_t __thiscall ZGeomBuffer_GeomRefToBasePtr(void* this, uint32_t ref);   // RET 4; ECX read; EAX = 0 / a pointer / a table entry (full EAX on every path)
//
//   if (ref == 0) return 0;
//   if (ref & 0x40000000) {                                  // a direct byte offset into the buffer
//       base = 0x00472240(this->[+0x14]);                    // __thiscall, plain RET, no stack arg, result in EAX (4-byte body)
//       p = base + (ref & 0x3FFFFFFF);
//       return ([p+0x3C] & 0x04000000) ? 0 : p;
//   }
//   obj = [this+8] ; if (!(AL of obj->vcall slot 5 (0x14/4, one argument = ref))) return 0;   // only AL is tested
//   obj = [this+8] (re-read) ; return [[this+0xC] + ([obj+0x10] & ref) * 4];                  // table lookup through the index mask
//
// Receiver of the virtual call: [this+8] (a handle table object; class not determinable here: `receiver unknown slot 5`; the one pushed argument is popped by the slot's RET 4 in the
// sibling classes measured by the prep: mixed set [0..4] is the wide list). The callee 0x00472240 returns a full EAX (a pointer: mocked as such).
// Verified in the function lab (tests/lab/ZGeomBuffer_GeomRefToBasePtr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_GeomRefToBasePtr(void* self, void* /*edx*/, uint32_t ref) {
    if (ref == 0) return 0u;
    if ((ref & 0x40000000u) != 0) {
        const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
        const uint32_t p = base + (ref & 0x3FFFFFFFu);
        const uint32_t flags = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x3C);
        if ((flags & 0x04000000u) != 0) return 0u;
        return p;
    }
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 8), 5, ref);   // slot 5 of [this+8]'s vtable
    if ((r & 0xFFu) == 0) return 0u;
    const void* obj = h2::rdp(self, 8);
    const uint32_t mask = h2::rd<uint32_t>(obj, 0x10);
    return h2::rd<uint32_t>(h2::rdp(self, 0xC), static_cast<uintptr_t>(mask & ref) * 4u);
}

} // namespace h2::impl
