// FUN_0040fc50 -- 0x0040FC50 -- zgroup.cpp: build two paths from the save-game root string of the system interface and hand them to virtual methods of this:
//   root  = 0x005B3060([[0x006A8C64] + 0x120])             // the root CStr's char* (thiscall plain RET)
//   buf1  = root + "Save" "game" "\"                        // ten bytes copied from the globals 0x00683550 / 0x00683554 (dwords) and 0x00683558 (word)
//   this->vf19(buf1)                                       // +0x4C, ONE argument (pops 1)
//   buf1 += a3;  this->vf19(buf1)
//   buf2  = buf1 + word[0x00683514] + dword[0x00683540] + dword[0x00683544] + dword[0x00683548] + byte[0x0068354C]   // 2 + 13 bytes: the sub-path and file name constants
//   this->vf24(buf2, a4, a5, 0)                            // +0x60, FOUR arguments (pops 4)
//   return 0;
//
//   uint32_t __thiscall FUN_0040fc50(void* this, uint32_t a1, uint32_t a2, const char* a3, uint32_t a4, uint32_t a5);   // RET 0x14; a1 / a2 are never read; EAX = 0
//
// Two 0x104-byte stack buffers on one 0x208-byte frame (buf2 directly after buf1), as in the original (R2); the string copies are the inline strcpy (byte loop incl. the NUL) and strcat (strlen scan + the
// same copy); the constants are appended with the original's dword / word / byte stores (unaligned stores through memcpy). Receiver of the virtual calls is `this` (the group's owner object; vtable not named
// in this wave: receiver unknown slots 19 / 24, pops 1 / 4 from the pushes). Verified in the function lab (tests/lab/FUN_0040fc50.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void fc50_put32(uint8_t* p, uint32_t v) { std::memcpy(p, &v, 4); }
void fc50_put16(uint8_t* p, uint16_t v) { std::memcpy(p, &v, 2); }
uint8_t* fc50_end(uint8_t* s) { while (*s) ++s; return s; }
void fc50_copy(uint8_t* d, const uint8_t* s) { uint8_t ch; do { ch = *s++; *d++ = ch; } while (ch); }
}

uint32_t __fastcall FUN_0040fc50(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, const char* a3, uint32_t a4, uint32_t a5) {
    uint8_t frame[0x208];
    uint8_t* const buf1 = frame;
    uint8_t* const buf2 = frame + 0x104;
    const uint8_t* const root = reinterpret_cast<const uint8_t*>(h2::callThis<const char*>(0x005B3060, static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x120));
    fc50_copy(buf1, root);
    {
        const uint32_t g54 = h2::g<uint32_t>(0x00683554);
        const uint32_t g50 = h2::g<uint32_t>(0x00683550);
        const uint16_t g58 = h2::g<uint16_t>(0x00683558);
        uint8_t* const e = fc50_end(buf1);
        fc50_put32(e, g50);
        fc50_put32(e + 4, g54);
        fc50_put16(e + 8, g58);
    }
    h2::vcall<uint32_t>(self, 19, reinterpret_cast<uintptr_t>(buf1));
    fc50_copy(fc50_end(buf1), reinterpret_cast<const uint8_t*>(a3));
    h2::vcall<uint32_t>(self, 19, reinterpret_cast<uintptr_t>(buf1));
    fc50_copy(buf2, buf1);
    {
        const uint16_t g14 = h2::g<uint16_t>(0x00683514);
        fc50_put16(fc50_end(buf2), g14);
        const uint32_t g48 = h2::g<uint32_t>(0x00683548);
        uint8_t* const e = fc50_end(buf2);
        const uint32_t g40 = h2::g<uint32_t>(0x00683540);
        const uint32_t g44 = h2::g<uint32_t>(0x00683544);
        const uint8_t g4c = h2::g<uint8_t>(0x0068354C);
        fc50_put32(e, g40);
        fc50_put32(e + 4, g44);
        fc50_put32(e + 8, g48);
        e[12] = g4c;
    }
    h2::vcall<uint32_t>(self, 24, reinterpret_cast<uintptr_t>(buf2), a4, a5, 0u);
    return 0u;
}

} // namespace h2::impl
