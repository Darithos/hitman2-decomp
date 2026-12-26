// ZPlayer vtable slot 103 -- 0x0045C080 -- countdown at this+0xB2A; when it reaches zero run the hook methods and hand the two vectors at this+0xADE / this+0xB02 to vf355 (through a
// helper object when this+0xADA holds a reference).
//
//   uint32_t __thiscall ZPlayer_vf103(ZPlayer* this);            // plain RET; EAX: see below (the caller's EAX on the early exit)
//
// if (--this->0xB2A != 0) return;                                // unaligned dword; EAX untouched: the CALLER's EAX (entryEax)
// 0x004715E0(this);                                              // __thiscall, no stack args, result unused
// this.vf131(); this.vf210();                                    // vtable +0x20C, +0x348: no args, results unused (vf210's target 0x0045C230 can leave EAX untouched: irrelevant, overwritten below)
// ref = this->0xADA;                                             // unaligned dword
// if (ref != 0) {
//     helper = [0x006A8C64]->0x98;                               // g_pSysInterface (global POINTER, used unchecked)
//     obj = 0x00424330(helper /*ECX*/, ref);                     // GeomRefToPtr, __thiscall, 1 stack arg
//     if (obj == 0) return 0;                                    // EAX = 0 (the tested value)
//     obj.vf39(this + 0xADE, this + 0xB02);                      // vtable +0x9C, 2 stack args, result unused
// }
// return this.vf355(this + 0xADE, this + 0xB02);                 // vtable +0x58C, RET 8: EAX = the result of the last call (vf355's targets 0x0045EA30 write the whole of EAX)
// Callee-EAX: slot 355 in ZPlayer's hierarchy resolves to 0x0045EA30 only (audit: not leaky); 0x00424330 -> 0x00428470 writes all of EAX on both paths.
// Global read: 0x006A8C64 (pointer, read once, only on the ref != 0 path). Verified in the function lab (tests/lab/ZPlayer_vf103.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf103(void* self, uint32_t entryEax) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t n = h2::rd<uint32_t>(self, 0xB2A) - 1u;
    h2::wr<uint32_t>(self, 0xB2A, n);
    if (n != 0u) return entryEax;
    h2::callThis<uint32_t>(0x004715E0, self);
    h2::vcall<uint32_t>(self, 131);
    h2::vcall<uint32_t>(self, 210);
    const uint32_t ref = h2::rd<uint32_t>(self, 0xADA);
    if (ref != 0u) {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = h2::callThis<void*>(0x00424330, helper, ref);
        if (obj == nullptr) return 0u;
        h2::vcall<uint32_t>(obj, 39, static_cast<const void*>(s + 0xADE), static_cast<const void*>(s + 0xB02));
    }
    return h2::vcall<uint32_t>(self, 355, static_cast<const void*>(s + 0xADE), static_cast<const void*>(s + 0xB02));
}

} // namespace h2::impl
