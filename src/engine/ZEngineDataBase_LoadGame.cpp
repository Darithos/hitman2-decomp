// ZEngineDataBase::LoadGame -- 0x0041C780 -- open a save game slot with a ZLoadGame reader, check its 0x40 marker, read the scene name, reload the scenes and register the slot.
//
//   uint32_t __thiscall ZEngineDataBase_LoadGame(ZEngineDataBase* this, uint32_t slot);        // RET 4; EAX = bool in AL, upper bits = the ZLoadGame destructor result, see below
//
//   frame (the original: `mov eax,0x755C; call __chkstk` = a 0x755C-byte frame between the compare slot and the saved fs:[0]):
//       +0x0000 char* name   +0x0004 int marker   +0x0008 ZLoadGame rd (0x24 bytes)   +0x002C char buf[0x7530]
//   callThis(0x0042B790, &rd, buf, 0x7530);                      // ZLoadGame::ZLoadGame(buf, size)      RET 8
//   callThis(0x0042B800, &rd, slot, 1);                          // ZLoadGame::Load(slot, 1)             RET 8
//   callThis(0x0042B9B0, &rd, 0, 0);                             // SetBufferRange(0, 0)                 RET 8
//   callThis(0x0042B9D0, &rd, 0);                                // SetBufferNr(0): tail jmp 0x0042B9E0, RET 4
//   callThis(0x0042BDE0, &rd, &marker);                          // operator>>(int*)                     RET 4
//   if (marker == 0x40) { name = 0; callThis(0x0042BFA0, &rd, &name); }      // operator>>(char**)     RET 4  (name = 0 first)
//   if (marker == 0x40 && name != 0) {
//       callThis(0x0041CD80, this);                              // PopAllScenes                         RET 0
//       callThis(0x0041CC70, this, name);                        // PushScene(name)                      RET 4, result dead
//       [[0x006A8C64] + 0x18A8] = slot;                          // g_pSysInterface (pointer, used unchecked)
//       callCdecl(0x004029D0, name);                             // free(name): caller pops 4
//       r = callThis(0x0042B7D0, &rd);  return (r & 0xFFFFFF00) | 1;     // ~ZLoadGame, then `mov al,1`
//   }
//   r = callThis(0x0042B7D0, &rd);  return r & 0xFFFFFF00;                 // ~ZLoadGame, then `xor al,al`
//
// EAX AT THE RET: only AL is written (mov al,1 / xor al,al); bits 8..31 are the EAX the destructor 0x0042B7D0 left (the original never touches EAX between that call and the ret).
// Callee-EAX: 0x0042B7D0 is `mov [ecx],vtable; jmp 0x0042B7E0` (FreeAll), which writes EAX first thing on EVERY path (mov eax,[esi+0x10]; optionally the result of 0x004029D0), so it never
// returns the caller's EAX and a plain call keeps the full result. The other results are dead (the next instruction after each overwrites EAX or ignores it).
// R2: the frame is 0x755C bytes (the reader object has 0x24 bytes of room before the buffer, the buffer ends at the saved fs:[0] slot). The chkstk probe is not reproduced (the compiler adds its own).
// Global: 0x006A8C64 (g_pSysInterface), read once, only on the success path, used unchecked (a dword store at +0x18A8).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZEngineDataBase_LoadGame.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadGame(void* self, void* /*edx*/, uint32_t slot) {
    uint8_t frame[0x755C];                                  // the original's frame: name@0, marker@4, ZLoadGame@8 (0x24 bytes), buffer@0x2C (0x7530 bytes, ends at the fs:[0] slot)
    uint8_t* const rdr = frame + 8;
    uint8_t* const buf = frame + 0x2C;
    h2::callThis<uint32_t>(0x0042B790, rdr, A(buf), 0x7530u);
    h2::callThis<uint32_t>(0x0042B800, rdr, slot, 1u);
    h2::callThis<uint32_t>(0x0042B9B0, rdr, 0u, 0u);
    h2::callThis<uint32_t>(0x0042B9D0, rdr, 0u);
    h2::callThis<uint32_t>(0x0042BDE0, rdr, A(frame + 4));
    if (rd<uint32_t>(frame, 4) == 0x40u) {
        wr<uint32_t>(frame, 0, 0u);
        h2::callThis<uint32_t>(0x0042BFA0, rdr, A(frame));
        if (rd<uint32_t>(frame, 0) != 0u) {
            h2::callThis<uint32_t>(0x0041CD80, self);
            h2::callThis<uint32_t>(0x0041CC70, self, rd<uint32_t>(frame, 0));
            wr<uint32_t>(h2::gp(0x006A8C64), 0x18A8, slot);
            h2::callCdecl<uint32_t>(0x004029D0, rd<uint32_t>(frame, 0));
            const uint32_t r = h2::callThis<uint32_t>(0x0042B7D0, rdr);
            return (r & 0xFFFFFF00u) | 1u;
        }
    }
    const uint32_t r = h2::callThis<uint32_t>(0x0042B7D0, rdr);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
