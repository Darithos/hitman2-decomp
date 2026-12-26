// ZWINOBJ vtable slot 133 -- 0x004B9CA0 -- release the three allocator-backed arrays of a window object (records, pointer list, pairs) unless the object is flagged (+0x96).
//
//   uint32_t __thiscall ZWINOBJ_vf133(ZWINOBJ* this);           // plain RET; EAX = the last value the original left there, see below
//
// this->0x95 = 0;
// eax = this->0x30;
// if (eax != 0 && this->0x96 == 0) {
//     alloc = [[[0x006A8C64] + 0x18A0] + 0x18];                // g_pSysInterface (global POINTER, used unchecked), re-read for each of the three releases
//     eax = 0x00614B10(alloc /*ECX*/, this->0x30, this->0x34); // __thiscall, 2 stack args (RET 8; tail jmp to 0x00614A90 -> 0x005B06D0): free this->0x30 (n = this->0x34, 40 bytes each)
//     this->0x30 = 0;  this->0x34 = 0;
// }
// if (this->0x3C != 0 && this->0x96 == 0) {
//     n = this->0x38;  i = 0;
//     if (n != 0) do {
//         w = 0x004B9C30();                                    // plain RET (the `ecx` the original has at the call is never used: the callee overwrites it); returns the window object or 0
//         if (w != 0) this.vf129(((uint32_t*)this->0x3C)[i]);  // vtable +0x204, 1 stack arg (result dead: EAX is re-loaded from this->0x38)
//     } while (++i < this->0x38);                              // this->0x38 is re-read after each body
//     0x00614B30(alloc2, this->0x3C, this->0x38);              // 4 bytes per entry (ptr first, then the count)
//     this->0x3C = 0;
// }
// eax = this->0x40;
// if (eax != 0 && this->0x96 == 0) {
//     eax = 0x00614B50(alloc3, this->0x40, this->0x38);        // 8 bytes per entry
//     this->0x40 = 0;  this->0x38 = 0;
// }
// return eax;
//
// Globals: 0x006A8C64 (read, pointer, three times: before each of the three releases).
// EAX AT THE RET: on the last block `mov eax,[esi+0x40]` writes the whole EAX before the final tests, so EAX is either this->0x40 (zero or flag set) or the full result of 0x00614B50 (a tail jump
// into 0x005B06D0, which loads EAX before every ret: audit_callee_eax: not leaky). The result of 0x00614B10 and the vf129 results are dead. 0x004B9C30's `ecx` input is not used (it begins with
// `push ecx` as a stack reservation and loads ECX from the sysinterface), so the direct call is a plain cdecl call here.
// Verified in the function lab (tests/lab/ZWINOBJ_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* Allocator() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18); }     // [[[0x006A8C64] + 0x18A0] + 0x18]
} // namespace

uint32_t __fastcall ZWINOBJ_vf133(void* self, void* /*edx*/) {
    h2::wr<uint8_t>(self, 0x95, 0);
    uint32_t eax = h2::rd<uint32_t>(self, 0x30);
    if (eax != 0 && h2::rd<uint8_t>(self, 0x96) == 0) {
        const uint32_t n = h2::rd<uint32_t>(self, 0x34);
        void* const alloc = Allocator();
        eax = h2::callThis<uint32_t>(0x00614B10, alloc, eax, n);
        h2::wr<uint32_t>(self, 0x30, 0u);
        h2::wr<uint32_t>(self, 0x34, 0u);
    }
    if (h2::rd<uint32_t>(self, 0x3C) != 0 && h2::rd<uint8_t>(self, 0x96) == 0) {
        uint32_t cnt = h2::rd<uint32_t>(self, 0x38);
        if (cnt != 0) {
            uint32_t i = 0;
            do {
                const uint32_t w = h2::callCdecl<uint32_t>(0x004B9C30);
                if (w != 0) {
                    const uint32_t item = h2::rd<uint32_t>(h2::rdp(self, 0x3C), i * 4u);
                    h2::vcall<uint32_t>(self, 129, item);
                }
                cnt = h2::rd<uint32_t>(self, 0x38);
                ++i;
            } while (i < cnt);
        }
        const uint32_t n = h2::rd<uint32_t>(self, 0x38);
        void* const alloc = Allocator();
        const uint32_t list = h2::rd<uint32_t>(self, 0x3C);
        h2::callThis<uint32_t>(0x00614B30, alloc, list, n);
        h2::wr<uint32_t>(self, 0x3C, 0u);
    }
    eax = h2::rd<uint32_t>(self, 0x40);
    if (eax != 0 && h2::rd<uint8_t>(self, 0x96) == 0) {
        const uint32_t n = h2::rd<uint32_t>(self, 0x38);
        void* const alloc = Allocator();
        eax = h2::callThis<uint32_t>(0x00614B50, alloc, eax, n);
        h2::wr<uint32_t>(self, 0x40, 0u);
        h2::wr<uint32_t>(self, 0x38, 0u);
    }
    return eax;
}

} // namespace h2::impl
