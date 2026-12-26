// ZWaypointBeacon_SendBeaconLocation -- 0x0050FFD0 -- ZWaypointBeacon::SendBeaconLocation (waypointrouts.cpp; thiscall, one stack argument that the function IGNORES, RET 4): build the two-dword
// message record {msgName = 0x004206C0(eng, word[this+0x1A]), geomRef = 0x00424310(eng, this)} on the stack, resolve the target object X = 0x00424330(eng, dword[this+0x1E]) and post the record with
// the virtual slot 72 (+0x120) of `this`: this->vf72(X, word[this+0x1C], &record). Returns the slot's EAX.
//
//   uint32_t __thiscall ZWaypointBeacon_SendBeaconLocation(void* this, uint32_t /*unused*/);    // RET 4 (the stack argument is never read; caller: ActivateBeacon at 0x0050FFC8)
//
//   eng = [[0x006A8C64]+0x98] (re-read before each of the three lookups, as the original does);
//   rec[0] = 0x004206C0(eng, (uint32_t)word[this+0x1A]);   // __thiscall, one stack argument (RET 4), reads ECX later (indexes a table at ECX)
//   rec[1] = 0x00424310(eng, this);                          // __thiscall, tail jump (`mov ecx,[ecx+4] ; jmp 0x004283E0`), one stack argument
//   X      = 0x00424330(eng, dword[this+0x1E]);              // same shape
//   return this->vf72(X, (uint32_t)word[this+0x1C], &rec);   // `call [edx+0x120]`, THREE stack arguments (pushed &rec, word, X), EAX = X at the call
//
// Callee-EAX: the slot-72 result reaches EAX and a subclass can leave EAX untouched: naked preload thunk with EAX = X (the original's EAX at the call). LOCAL (R2): the original reserves 8 bytes
// (`sub esp,8`) for the record: an 8-byte local. Slot 72 receiver: `this` (a ZWaypointBeacon-family object, stored vtable not visible here: "receiver unknown slot 72"); every push before the call is
// popped by it (the PS2 twin shows the same 3-argument call: vf(this, X, word, &rec)). Globals: 0x006A8C64 (pointer, read three times, unchecked). Size 107.
// Verified in tests/lab/ZWaypointBeacon_SendBeaconLocation.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push a3 ; push a2 ; push a1 ; call edx          (callee pops 12)
__declspec(naked) uint32_t __stdcall ZWBSBL_Call3Eax(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 24]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZWaypointBeacon_SendBeaconLocation(void* self, void* /*edx*/, uint32_t /*unusedArg*/) {
    uint32_t rec[2];
    rec[0] = h2::callThis<uint32_t>(0x004206C0, h2::rdp(h2::gp(0x006A8C64), 0x98), static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1A)));
    rec[1] = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), reinterpret_cast<uint32_t>(self));
    const uint32_t geom = h2::rd<uint32_t>(self, 0x1E);
    const uint32_t x = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), geom);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t w = static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1C));
    return ZWBSBL_Call3Eax(reinterpret_cast<uintptr_t>(h2::rdp(reinterpret_cast<void*>(vt), 0x120)), self, x, w, reinterpret_cast<uint32_t>(&rec[0]), x);
}

} // namespace h2::impl
