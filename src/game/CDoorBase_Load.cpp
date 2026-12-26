// CDoorBase_Load -- 0x004CE330 -- doors.cpp: CDoorBase::Load(ZLoadGame* s, DBREAD& d) (PS2 twin: same name, same call sequence), restores a door from a save stream.
//
//   uint32_t __thiscall CDoorBase_Load(CDoorBase* this, ZLoadGame* s, DBREAD* d);   // RET 8
//   EAX at the RET: AL = 1 over the last count the original had in EAX (`mov al,1`): the second count when it is <= 0, else 0 (the loop counter at its end).
//
// Calls (all thiscall): 0x004CC9F0 ZOpeningBase::Load(s, d) (RET 8, ECX = this handed on); 0x0042BE20 s >> bool&, 0x0042BFA0 s >> char*&, 0x0042BDE0 s >> int& (RET 4 each,
// ECX = s); 0x004D05D0 this->AddProtector(id) (RET 4); 0x00424320 [sys+0x98]->GeomRefToBasePtr(ref) (RET 4 through its tail jmp 0x00428400); vf1 of the REFTAB embedded at
// this+0x6B (REFTAB::Add(ref) in the PS2 twin; the original's frame arithmetic after the call shows it pops one dword; no vtable is stored in this function);
// 0x004D0CD0 CDoorAnim::LoadDoorAnim(ECX = s, EDX = geom, this+0x20) (RET 4).
// 0x004D0CD0 takes EDX as an input (rule (ap)): it is entered through the naked tail-jump thunk CDoorBase_Load_LoadAnim (`__fastcall(s, geom, arg)`: ECX and EDX are loaded by the
// compiler, the stack argument and the return address are the caller's, the target pops the argument itself), so no dword sits between its return address and its argument
// (rule (x)). The original keeps the two counts and the reference id in the caller's argument slots (frame reuse, not observable after its RET 8); here they are locals.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, re-read on every iteration of the second loop as the original does).
// Verified in the function lab (tests/lab/CDoorBase_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t CDoorBase_Load_tgt = 0;
// ECX = s, EDX = geom, one stack argument: jump straight into 0x004D0CD0 (it returns to our caller and pops the argument: RET 4)
__declspec(naked) uint32_t __fastcall CDoorBase_Load_LoadAnim(void* /*s*/, uint32_t /*geom*/, void* /*pos*/) {
    __asm { jmp dword ptr [CDoorBase_Load_tgt] }
}
} // namespace

uint32_t __fastcall CDoorBase_Load(void* self, void* /*edx*/, void* s, void* d) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004CC9F0, self, s, d);                     // ZOpeningBase::Load
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x260);
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x261);
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x2C);
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x263);
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x262);
    h2::callThis<uint32_t>(0x0042BFA0, s, t + 0x4E);
    h2::callThis<uint32_t>(0x0042BE20, s, t + 0x265);
    static const uint16_t kInts[] = {0x39, 0x3D, 0x53, 0x57, 0x1F7, 0x1FB, 0x1FF, 0x203, 0x207, 0x5B, 0x5F, 0x63, 0x49};
    for (uint16_t off : kInts) h2::callThis<uint32_t>(0x0042BDE0, s, t + off);

    int32_t n = 0;
    h2::callThis<uint32_t>(0x0042BDE0, s, &n);
    while (n > 0) {                                                     // protectors
        uint32_t id = 0;
        h2::callThis<uint32_t>(0x0042BDE0, s, &id);
        h2::callThis<uint32_t>(0x004D05D0, self, id);                  // AddProtector
        --n;
    }

    h2::callThis<uint32_t>(0x0042BDE0, s, &n);
    if (n <= 0) return ((uint32_t)n & 0xFFFFFF00u) | 1u;
    void* const reftab = t + 0x6B;
    CDoorBase_Load_tgt = h2::resolveCall(0x004D0CD0);
    do {                                                                // door animations
        uint32_t ref = 0;
        h2::callThis<uint32_t>(0x0042BDE0, s, &ref);
        void* const db = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t geom = h2::callThis<uint32_t>(0x00424320, db, ref);   // GeomRefToBasePtr
        uint32_t* const slot = h2::vcall<uint32_t*>(reftab, 1, ref);           // REFTAB::Add
        *slot = CDoorBase_Load_LoadAnim(s, geom, t + 0x20);                    // CDoorAnim::LoadDoorAnim
        --n;
    } while (n > 0);
    return 1u;                                                          // (0 & 0xFFFFFF00) | 1
}

} // namespace h2::impl
