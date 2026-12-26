// ZAnimFilePack::GetAnimFileName -- 0x005C9B70 -- the address of an animation file's name: the file header is `this->[+4]`; depending on the top two bits of the header's flag dword the name
// either follows the header inline or is reached through an offset stored in it.
//
//   void* __thiscall ZAnimFilePack_GetAnimFileName(void* this);       // plain RET, no stack argument (callers 0x0047C524, 0x0058A1A2, 0x0047F800: `mov ecx,[esi+0x5c] ; call`, EAX read); EAX = the address
//
//   h = [this+4];  f = [h+4] & 0xC0000000;
//   if (f == 0x40000000 || f == 0x80000000 || f == 0xC0000000) return h + [h+8];     // the name is OFFSET-addressed
//   return h + 8;                                                                     // inline name (`lea eax,[ecx+8]`; the dword at h+8 is not read on this path)
//
// EAX is written on every path with the whole address (`lea` / `mov eax,[ecx+8] ; add eax,ecx`).
// Verified in the function lab (tests/lab/ZAnimFilePack_GetAnimFileName.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZAnimFilePack_GetAnimFileName(void* self, void* /*edx*/) {
    const uint32_t h = h2::rd<uint32_t>(self, 4);
    const void* const hp = reinterpret_cast<const void*>(static_cast<uintptr_t>(h));
    const uint32_t f = h2::rd<uint32_t>(hp, 4) & 0xC0000000u;
    if (f == 0x40000000u || f == 0x80000000u || f == 0xC0000000u) return h + h2::rd<uint32_t>(hp, 8);
    return h + 8u;
}

} // namespace h2::impl
