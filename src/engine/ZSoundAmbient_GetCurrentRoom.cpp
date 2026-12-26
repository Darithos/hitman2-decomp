// ZSoundAmbient_GetCurrentRoom -- 0x004AAD50 -- ZSoundAmbient::GetCurrentRoom (soundcontrol.cpp; vtable 0x0064DA58 slot 34): returns the room the listener is in, or the engine's default room.
// It does not use `this` (no ECX read).
//
//   uint32_t __thiscall ZSoundAmbient_GetCurrentRoom(ZSoundAmbient* this);        // plain RET, no stack argument; ECX is never read
//
//   sys   = [0x006A8C64];  obj = sys[0x170C];                      // g_pSysInterface read #1 (EAX stays = sys until the virtual call)
//   a     = obj->vf33(0);                                           // call [vtable+0x84], ONE stack argument 0 (the callee pops it: RET 4), EAX at the call = sys; result = EAX
//   sys   = [0x006A8C64];  eng = sys[0x98];                         // read #2 (after the call)
//   b     = 0x00424330(eng, a);                                     // GeomRefToPtr: __thiscall, ECX = eng, one stack argument (RET 4: `mov ecx,[ecx+4] ; jmp 0x428470`), always writes EAX
//   room  = 0x004355C0(b);                                          // CurrentRoom: __thiscall, ECX = b, no stack argument; `mov eax,[ecx+0x18]` first, always writes EAX
//   if (room != 0) return room;
//   sys   = [0x006A8C64];  return sys[0x98][0xAD8];                 // read #3, `mov ecx,[g] ; mov edx,[ecx+0x98] ; mov eax,[edx+0xAD8]`: EAX = the loaded dword in full
// CALLEE-EAX: the virtual call's result only feeds the argument of 0x00424330 (not EAX), but the slot target may return without writing EAX (the argument would then be the entry EAX = sys), so it goes
// through a naked preload thunk with EAX = sys like the original; the lab mock is a naked pass-through. 0x00424330 and 0x004355C0 write EAX on every path (read from their asm).
// Slot: displacement 0x84 / 4 = 33 of whatever class sys[0x170C] is (a loaded pointer: any class); a one-argument slot with RET 4 is ASSUMED (the caller pushes 0 and never cleans the stack).
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZSoundAmbient_GetCurrentRoom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(obj, slotOff, arg, eaxIn): ECX = obj, EAX = eaxIn, push arg, call [vtable + slotOff] (the callee pops the argument).
__declspec(naked) uint32_t __stdcall ZSoundAmbient_GetCurrentRoom_VcallEax1(void* /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSoundAmbient_GetCurrentRoom(void* /*self*/, void* /*edx*/) {
    void* const sys1 = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(sys1, 0x170C);
    const uint32_t a = ZSoundAmbient_GetCurrentRoom_VcallEax1(obj, 0x84, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys1)));   // slot 33
    void* const sys2 = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys2, 0x98);
    const uint32_t b = h2::callThis<uint32_t>(0x00424330, eng, a);
    const uint32_t room = h2::callThis<uint32_t>(0x004355C0, reinterpret_cast<const void*>(static_cast<uintptr_t>(b)));
    if (room != 0) return room;
    void* const sys3 = h2::gp(0x006A8C64);
    void* const eng3 = h2::rdp(sys3, 0x98);
    return h2::rd<uint32_t>(eng3, 0xAD8);
}

} // namespace h2::impl
