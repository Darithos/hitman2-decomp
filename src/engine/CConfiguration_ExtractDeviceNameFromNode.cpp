// CConfiguration_ExtractDeviceNameFromNode -- 0x00415BC0 -- look a device node id up in a {key, value} table of the exe's .data (stride 8, terminated by key 0).
//
//   uint32_t __fastcall F(uint32_t node /*ECX*/);          // plain RET, no stack argument: the node id is passed in ECX (a register-argument free function; the
//                                                          //   only caller, 0x00415E49, does `mov ecx,[[esi]] ; call ; push eax`). EAX = the value, or 0x00680EBC.
//
// key = [0x006837E8]; i = 0;
// while (key != 0) { if (key == node) return [0x006837EC + 8*i]; key = [0x006837F0 + 8*i]; ++i; }
// return 0x00680EBC;                                     // the ADDRESS of a string constant in .data ("Unknown" + 1), not a read
// The original also has `test eax,eax ; jz found` inside the loop: it can never be taken (the loop is only entered with a non-zero key), so it is not reproduced.
// EAX is written in full on every path (mov eax,[table] / mov eax,0x680EBC). Globals read: the table 0x006837E8.. (key at +0, value at +4 of each 8-byte entry).
// The PS2 twin (ExtractDeviceNameFromNode(int)) has the same table walk; the PC asm is the spec.
// Verified in the function lab (tests/lab/CConfiguration_ExtractDeviceNameFromNode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CConfiguration_ExtractDeviceNameFromNode(uint32_t node, void* /*edx*/) {
    uint32_t key = h2::g<uint32_t>(0x006837E8);
    uint32_t i = 0;
    while (key != 0u) {
        if (key == node) return h2::g<uint32_t>(0x006837EC + 8u * i);
        key = h2::g<uint32_t>(0x006837F0 + 8u * i);
        ++i;
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680EBC)));
}

} // namespace h2::impl
