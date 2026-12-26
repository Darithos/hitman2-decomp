// CMAINCAMERACONTROL_Save -- 0x004C6600 -- cameracontrol.cpp: clear flag bit 6 of this->8, then stream the camera control's fields into the save stream.
//
//   uint32_t __thiscall CMAINCAMERACONTROL_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST 0x0042BDC0 call
//
//   [this+8] &= 0xFFFFFFBF;
//   stream << dword[+0x72] << byte[+0x76] << byte[+0x77];  stream.Write(this+0x78, 0x10)   // vtable slot 4 of the stream (call [eax+0x10], 2 args)
//   stream << dword[+0x88] << byte[+0x92] << dword[+0x93] << dword[+0x97] << dword[+0xA1]
//          << word[+0xA5] << word[+0xA7] << word[+0xA9] << word[+0xAB];  stream << REFTAB(this+0xC1)     // 0x0042BFF0
//   stream << dword[+0x16D] << dword[+0x171] << dword[+0x177] << dword[+0x17B] << dword[+0x17F];  return (r & ~0xFF) | 1
//   (the fields sit at odd offsets: packed struct; PS2 offsets differ, the PC asm is the truth.)
//
// Callees (all __thiscall on the stream, one stack argument, RET 4; each ends `mov eax,esi` = the stream pointer, so EAX is fully written on their single path and a plain call is enough):
//   0x0042BDC0 dword (virtual slot 4 with 4 bytes), 0x0042BE00 byte (1 byte), 0x0042BD80 word (2 bytes), 0x0042BFF0 reftab (virtual slot 8).
// The write slot of the stream is read from the stream's own vtable (stream is a loaded argument: any class); the `mov al,1` at the end keeps bits 8..31 of the last call's EAX.
// Verified in the function lab (tests/lab/CMAINCAMERACONTROL_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMAINCAMERACONTROL_Save(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x76)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x77)));
    h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(t + 0x78), 0x10u);            // stream vtable slot 4 (call [eax+0x10]): write(ptr, 16 bytes)
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x88));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x92)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x93));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x97));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xA1));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0xA5)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0xA7)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0xA9)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0xAB)));
    h2::callThis<uint32_t>(0x0042BFF0, stream, static_cast<const void*>(t + 0xC1));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x16D));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x171));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x177));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x17B));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x17F));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
