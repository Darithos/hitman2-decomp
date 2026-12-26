// ZLIST vtable slot 6 -- 0x00444F50 -- load: the base load (0x0043BC30), then drop the two list sub-objects (+0x18, +0x1C) and re-create them from the load game when their "present" flags are set.
//
//   uint32_t __thiscall ZLIST_vf006(ZLIST* this, ZLoadGame* load);                    // RET 4; EAX see below
//
// r = 0x0043BC30(this, load)                    (__thiscall, RET 4; AL = 0 stops the load)
// if (AL(r) == 0) return r;                                                           // EAX = the full result of that call (the callee writes bits 8..31 itself before its `mov al,1`)
// if (this[0x18]) { vf0(this[0x18], 1);  this[0x18] = 0; }                           // scalar deleting destructor (slot 0, one stack arg 1)
// if (this[0x1C]) { vf0(this[0x1C], 1);  this[0x1C] = 0; }
// load.vf5(&flag);                                                                    // slot 5 (0x14): `flag` is the ARGUMENT SLOT of the original (`lea ecx,[esp+0x24]`): it still holds `load` if the callee writes nothing
// if (flag != 0) {                                                                    // (re-read from the slot after the call)
//     load.vf6(&a, 4);  load.vf6(&b, 4);                                              // slot 6 (0x18) twice (RET 8): a = first read (frame slot E-0x14), b = second (E-0x18)
//     p = cdecl 0x004DFA10(0x1C);  p = p ? thiscall 0x005ADE50(p, a, b - 1) : 0;      // list constructor (RET 8): args (a, b - 1); its result (= its ECX) is stored
//     this[0x18] = p;  load.vf10(p);                                                  // slot 10 (0x28), one stack arg; result ignored (EAX is overwritten by the next call setup)
// }
// load.vf5(&flag);                                                                    // the SAME slot again (no re-initialisation)
// if (flag != 0) {
//     p = cdecl 0x004DFA10(0x1C);  p = p ? thiscall 0x005ADE50(p, 2, 1) : 0;
//     this[0x1C] = p;  r = load.vf10(p);                                              // EAX AT THE RET = (r & 0xFFFFFF00) | 1  (`mov al,1`)
//     return (r & 0xFFFFFF00) | 1;
// }
// return 1;                                                                           // flag == 0: EAX = flag = 0, then `mov al,1`
//
// EAX AT THE RET: early exit = the full EAX of 0x0043BC30. flag == 0 second time: 1 (EAX = 0 from the `test eax,eax`, then `mov al,1`). Otherwise `mov al,1` follows the slot-10 call, so
// bits 8..31 are what that call left in EAX: a slot-10 method that returns without writing EAX hands back the EAX it was called with, which in the original is `p` (the list object that is
// also its stack argument). The receiver is an argument (the only stream class seen is ZLoadGame, slot 10 = 0x0042BAD0), so this call goes through a naked thunk that loads ECX, EAX and
// the stack argument like the original (ZLIST_vf006_CallThisEax1; the vtable slot is read right before the call, like the original's `mov edx,[esi]`). Every other call result is overwritten
// or ignored before the ret. Calls whose results are used: 0x0043BC30 (writes all of EAX before `mov al,1` on every path), 0x004DFA10 (allocator, tested/stored), 0x005ADE50 (always ends with
// EAX = ECX).
// Stack slots: the original passes the address of its own argument slot (flag) and of two frame slots (a at E-0x14, b at E-0x18; 12 bytes of room) to slot 5 / slot 6; they are local arrays here.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZLIST_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLIST_vf006_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLIST_vf006(void* self, void* /*edx*/, void* load) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BC30, self, load);
    if ((r0 & 0xFFu) == 0u) return r0;
    if (rd<uint32_t>(self, 0x18) != 0u) {
        h2::vcall<uint32_t>(rdp(self, 0x18), 0, 1u);
        wr<uint32_t>(self, 0x18, 0u);
    }
    if (rd<uint32_t>(self, 0x1C) != 0u) {
        h2::vcall<uint32_t>(rdp(self, 0x1C), 0, 1u);
        wr<uint32_t>(self, 0x1C, 0u);
    }
    uint32_t flag[4] = {u32(load), 0u, 0u, 0u};        // slot 0 = the original's argument slot (holds `load` until a callee writes it)
    uint32_t loc[3] = {0u, 0u, 0u};                      // loc[1] = the first 4-byte read (E-0x14), loc[0] = the second (E-0x18)
    h2::vcall<uint32_t>(load, 5, u32(flag));
    if (flag[0] != 0u) {
        h2::vcall<uint32_t>(load, 6, u32(&loc[1]), 4u);
        h2::vcall<uint32_t>(load, 6, u32(&loc[0]), 4u);
        uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        if (p != 0u) {
            p = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), loc[1], loc[0] - 1u);
        }
        wr<uint32_t>(self, 0x18, p);
        h2::vcall<uint32_t>(load, 10, p);
    }
    h2::vcall<uint32_t>(load, 5, u32(flag));
    if (flag[0] != 0u) {
        uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        if (p != 0u) {
            p = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 2u, 1u);
        }
        wr<uint32_t>(self, 0x1C, p);
        const uint32_t r = ZLIST_vf006_CallThisEax1(rd<uint32_t>(rdp(load, 0), 10u * 4u), u32(load), p, p);
        return (r & 0xFFFFFF00u) | 1u;
    }
    return 1u;
}

} // namespace h2::impl
