// SaveZShotActivateList -- 0x0041C2B0 -- write the ZShot activate list (a 0x20-byte global block and two global dwords) to a save-game stream.
//
//   uint32_t __fastcall SaveZShotActivateList(ZSaveGame* save);       // ECX = save; no stack args; EAX = the result of the last operator<< (the save object itself)
//
// save.vf4(0x006A8350, 0x20);                                         // vtable +0x10, __thiscall, 2 stack args: the ADDRESS of a global 0x20-byte block and its length
// save << [0x006A834C];                                               // 0x0042BDC0 (ZSaveGame::operator<<(int), __thiscall, RET 4): the dword is read right before its call
// return save << [0x006A8348];                                        // the last call's result stays in EAX (0x0042BDC0 returns ESI = this on its only path)
// Globals: 0x006A8348, 0x006A834C (dwords, read); 0x006A8350..0x006A836F (0x20 bytes, passed by address: the callee reads them, the lab test declares them so they are random).
// Verified in the function lab (tests/lab/SaveZShotActivateList.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall SaveZShotActivateList(void* save, void* /*edx*/) {
    h2::vcall<uint32_t>(save, 4, h2::gaddr(0x006A8350), 0x20u);
    h2::callThis<uint32_t>(0x0042BDC0, save, h2::g<uint32_t>(0x006A834C));
    return h2::callThis<uint32_t>(0x0042BDC0, save, h2::g<uint32_t>(0x006A8348));
}

} // namespace h2::impl
