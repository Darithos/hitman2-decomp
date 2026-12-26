// ZShotActivate::RegisterMessages -- 0x004B7AD0 -- (zshotactivate.cpp, called from ReadInput 0x004B7A5F) register three message names with the engine object g_pSysInterface+0x98 and
// remember the returned ids in three word globals.
//
//   uint32_t __cdecl ZShotActivate_RegisterMessages(void);        // plain RET, no stack argument, ECX / EDX never read (a free function); EAX = the result of the LAST registration in full
//
//   id = 0x004206E0([g_pSysInterface+0x98], 0x00686740, 0, 0x0068A920, 0x44);   [0x006ADAB4] = (uint16_t) id;       // __thiscall, FOUR stack arguments (RET 0x10)
//   id = 0x004206E0([g_pSysInterface+0x98], 0x0068671C, 0, 0x0068A920, 0x45);   [0x006ADAB2] = (uint16_t) id;
//   id = 0x004206E0([g_pSysInterface+0x98], 0x0068A90C, 0, 0x0068A920, 0x46);   [0x006ADAB0] = (uint16_t) id;
//   return id;                                                                  // EAX = the third result (0x004206E0 starts with `mov eax,fs:[0]`: it always writes EAX); `mov [..],ax` does not change EAX
//
// The four immediates 0x00686740 / 0x0068671C / 0x0068A90C / 0x0068A920 point into .data: the ADDRESS is passed (h2::gaddr), never read. The system-interface pointer is re-read before each
// of the three calls (`mov ecx,[0x006A8C64]` after the first / second call, before the word store). Verified in the function lab (tests/lab/ZShotActivate_RegisterMessages.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl ZShotActivate_RegisterMessages() {
    const void* sys = h2::gp(0x006A8C64);
    const void* helper = h2::rdp(sys, 0x98);
    uint32_t id = h2::callThis<uint32_t>(0x004206E0, helper, reinterpret_cast<uint32_t>(h2::gaddr(0x00686740)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068A920)), 0x44u);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006ADAB4, static_cast<uint16_t>(id));
    helper = h2::rdp(sys, 0x98);
    id = h2::callThis<uint32_t>(0x004206E0, helper, reinterpret_cast<uint32_t>(h2::gaddr(0x0068671C)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068A920)), 0x45u);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006ADAB2, static_cast<uint16_t>(id));
    helper = h2::rdp(sys, 0x98);
    id = h2::callThis<uint32_t>(0x004206E0, helper, reinterpret_cast<uint32_t>(h2::gaddr(0x0068A90C)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068A920)), 0x46u);
    h2::gset<uint16_t>(0x006ADAB0, static_cast<uint16_t>(id));
    return id;
}

} // namespace h2::impl
