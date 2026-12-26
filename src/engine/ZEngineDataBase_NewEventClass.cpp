// ZEngineDataBase::NewEventClass(ZEventBase*) -- 0x0041C1D0 -- register a new event object at the head of the engine's event list.
// 
//   ZEventBase* __thiscall ZEngineDataBase_NewEventClass(ZEngineDataBase* this, ZEventBase* ev);   // RET 4; RETURNS ev (EAX = the argument), callers use it
//
//   ev->+0x4E = this->+0x0C (serial);  this->+0x0C++;  this->+0x5D17++ (event count);
//   head = this->+0x5D13;  if (head) head->+0x52 = ev (prev);  ev->+0x52 = 0;  ev->+0x56 = this->+0x5D13 (next = old head);
//   dbg = byte this->+0xBAC;  this->+0x5D13 = ev;  if (dbg) ev->+0x08 |= 0x10.
//
// Verified in the function lab (tests/lab/ZEngineDataBase_NewEventClass.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_NewEventClass(void* self, void* /*edx*/, void* ev) {
    wr<uint32_t>(ev, 0x4E, rd<uint32_t>(self, 0x0C));
    wr<uint32_t>(self, 0x0C, rd<uint32_t>(self, 0x0C) + 1);
    wr<uint32_t>(self, 0x5D17, rd<uint32_t>(self, 0x5D17) + 1);
    void* head = rdp(self, 0x5D13);
    if (head) wr<uint32_t>(head, 0x52, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ev)));
    wr<uint32_t>(ev, 0x52, 0);
    wr<uint32_t>(ev, 0x56, rd<uint32_t>(self, 0x5D13));
    const uint8_t debugFlag = rd<uint8_t>(self, 0xBAC);
    wr<uint32_t>(self, 0x5D13, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ev)));
    if (debugFlag) wr<uint32_t>(ev, 0x08, rd<uint32_t>(ev, 0x08) | 0x10);
    return ev;                                                         // EAX = ev on every path (loaded from [esp+4] at the start, never overwritten)
}

} // namespace h2::impl
