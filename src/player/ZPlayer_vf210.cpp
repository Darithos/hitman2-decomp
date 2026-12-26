// ZPlayer vtable slot 210 -- 0x0045C230 -- "leave" half of the nesting counter of ZPlayer_vf209: decrement this+0xB26; on the transition to 0 re-enable a byte flag, clear bit 0x200 of
// this+0x440, ask the scene COM for a "something" object, register a ZMsg and set a byte of the second system global.
//
//   uint32_t __thiscall ZPlayer_vf210(ZPlayer* this);          // plain RET; EAX: the counter did not reach 0 -> the CALLER's EAX is returned unchanged (entryEax: nothing writes EAX);
//                                                              //               it reached 0 -> EAX = the value of global 0x006A8C68 (mov eax,[0x6A8C68]; the stores through it do not change EAX)
// this->+0xB26 -= 1;                                           // `dec dword ptr [esi+0xB26]`, the flags decide
// if (result == 0) {
//     flags = this->+0x440;  this->+0xB10 = 1 (byte);  this->+0x440 = flags & ~0x200;                 // read BEFORE the calls, written BEFORE the calls
//     engine = [g_pSysInterface 0x006A8C64] + 0x98;  com = 0x00422270(engine);                         // __thiscall, RET 0: `lea eax,[ecx+0x1C4B]` (full EAX write)
//     uint32_t local = 0;  com->vf34(0x00684994, &local);                                               // [com]+0x88, RET 8, result ignored
//     if (local != 0) {                                                                                  // edi, read after the call
//         engine = [0x006A8C64] + 0x98;  vt = [this];                                                    // both read here; vt (EBP) is NOT re-read after RegisterZMsg
//         r = 0x004206E0(engine, 0x00686274, 0, 0x00686234, 0x165);                                      // RegisterZMsg, RET 0x10 (4 args); non-leaky result
//         vt[0x11C/4](this, local, r, 0);                                                                // RET 0xC; its third argument is the `push 0` that was pushed before RegisterZMsg's args
//     }
//     p = [0x006A8C68];  [p + 0x28] = 1 (byte);  return p;
// }
// return entryEax;
// Callee-EAX: 0x422270 (lea) and 0x4206E0 (non-leaky per tools/audit_callee_eax.py) do not reach EAX; the returned EAX is the global pointer or the entry EAX.
// Globals: 0x006A8C64 (pointer, read twice), 0x006A8C68 (pointer, byte store, its value returned). Verified in the function lab (tests/lab/ZPlayer_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf210(void* self, uint32_t entryEax) {
    const uint32_t cnt = h2::rd<uint32_t>(self, 0xB26) - 1u;
    h2::wr<uint32_t>(self, 0xB26, cnt);
    if (cnt != 0) return entryEax;
    const uint32_t flags = h2::rd<uint32_t>(self, 0x440);
    h2::wr<uint8_t>(self, 0xB10, 1);
    h2::wr<uint32_t>(self, 0x440, flags & 0xFFFFFDFFu);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = h2::callThis<void*>(0x00422270, engine);
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x00684994), &local);
    const uint32_t edi = *reinterpret_cast<volatile uint32_t*>(&local);
    if (edi != 0) {
        void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, engine2, h2::gaddr(0x00686274), 0u, h2::gaddr(0x00686234), 0x165u);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(self, edi, r, 0u);
    }
    void* const p = h2::gp(0x006A8C68);
    h2::wr<uint8_t>(p, 0x28, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
