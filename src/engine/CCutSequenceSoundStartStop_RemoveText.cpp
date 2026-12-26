// CCutSequenceSoundStartStop_RemoveText -- 0x00495B00 -- cutsequence.cpp: remove the text overlay of the sequence. When the "text shown" byte at this+0x24D is set: look up the scene object by
// name (scene.vf34(0x00686370, &id)), resolve it to a geom pointer (stored at this+0x145), register the message 0x00688B18 (line 0xBD7) into the word this+0x143, tell that geom about it
// (vf72) and clear the byte.
//
//   uint32_t __thiscall CCutSequenceSoundStartStop_RemoveText(void* this);      // plain RET, no stack argument; `entryEax`: the byte-clear path returns the caller's EAX with AL = 0
//
//   if (byte[this+0x24D] == 0) return;                         // EAX = (entryEax & 0xFFFFFF00) | 0     (`mov al,[esi+0x24D] ; test al,al ; jz`)
//   E = [g_pSysInterface+0x98];  scene = 0x00422270(E);        // `lea eax,[ecx+0x1C4B]`, thiscall, RET 0
//   id = 0;  scene.vf34(0x00686370, &id);                      // slot 34 (+0x88), two stack args popped by the callee (RET 8); `id` is the 4-byte local of the leading `push ecx`
//   [this+0x145] = 0x00424330([g]+0x98, id);                   // GeomRefToPtr, thiscall, RET 4, all of EAX
//   msg = 0x004206E0([g]+0x98, 0x00688B18, 0, 0x006886C0, 0xBD7);   // RegisterZMsg, thiscall, RET 0x10; EAX kept in full, AX stored to the word [this+0x143]
//   if ((geom = [this+0x145]) != 0) r = geom->vf72(geom, msg, 0);   // call [edx+0x120]: 3 stack args (geom, the full EAX of RegisterZMsg, 0), ECX = geom, EAX = msg at the call
//   byte[this+0x24D] = 0;   return EAX;                        // vf72's result, or RegisterZMsg's when the geom is null
//
// Callee-EAX: the vf72 receiver is a loaded geom pointer (any ZGEOM-family class; slot 72 = 0x0043E420 RET 0xC in every ZGEOM vtable), so the call goes through a naked preload thunk with EAX =
// the RegisterZMsg result, and the lab mock is a naked pass-through that sometimes returns its entry EAX. Receiver of slot 34: the embedded scene object (class unidentified; the same call is
// verified in FUN_00567870), 2 stack args: `receiver unknown slot 34`. PS2 twin (same name, high) agrees. The global is read before the first call, again after the vf34 call and again for
// RegisterZMsg; this+0x145 is re-read after RegisterZMsg.
// Verified in the function lab (tests/lab/CCutSequenceSoundStartStop_RemoveText.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a3 ; push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- three stack arguments (RET 0xC)
__declspec(naked) uint32_t __stdcall CCSSSRT_CallEax3(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall CCutSequenceSoundStartStop_RemoveText(void* self, uint32_t entryEax) {
    const uint8_t on = h2::rd<uint8_t>(self, 0x24D);
    if (on == 0) return (entryEax & 0xFFFFFF00u) | on;
    void* const engine0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t scene = h2::callThis<uint32_t>(0x00422270, engine0);
    uint32_t id = 0;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(scene)), 34, 0x00686370u, reinterpret_cast<uint32_t>(&id));
    const uint32_t ref = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id);
    h2::wr<uint32_t>(self, 0x145, ref);
    uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x00688B18u, 0u, 0x006886C0u, 0xBD7u);
    const uint32_t msg = r;
    const uint32_t geom = h2::rd<uint32_t>(self, 0x145);
    h2::wr<uint16_t>(self, 0x143, static_cast<uint16_t>(msg));
    if (geom != 0) {
        const uintptr_t vt = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(geom)), 0));
        const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(vt), 0x120));
        r = CCSSSRT_CallEax3(fn, geom, msg, geom, msg, 0u);
    }
    h2::wr<uint8_t>(self, 0x24D, 0);
    return r;
}

} // namespace h2::impl
