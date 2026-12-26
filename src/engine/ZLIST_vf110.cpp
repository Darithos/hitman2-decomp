// ZLIST vtable slot 110 (also ZActionArbiter / ZConditionList) -- 0x00445090 -- load the item list from a stream: read the stream's list record into a temporary list, add every
// element that resolves to an object to this list's container (this+0x18), then skip the record.
//
//   uint32_t __thiscall ZLIST_vf110(ZLIST* this, ZStream* stream);     // RET 4; EAX = the result of the LAST call (0x005AE5C0, the temporary list's destructor), see CALLEE-EAX
//
//   0x0047E340(this, stream);                                         // base load: a bare `ret 4` stub in this exe, still called
//   char frame[0xBC]; T = frame + 0x00 (12-byte iterator), tmp = frame + 0x0C (the original keeps the raw allocation there for its SEH unwinder), L = frame + 0x10 (0x1C-byte temporary list)
//   0x005AE590(L);                                                     // ctor of the temporary list (vtable 0x0063B438); plain RET
//   0x005C08F0(stream, L);                                             // stream->ReadList(&L): fills L through L's vtable (slot 1 = add); RET 4
//   if (this->0x18 == 0) {                                             // lazily created container (list class of 0x005ADE50, arguments (0x20, 0))
//       mem = 0x004DFA10(0x1C);  this->0x18 = mem ? 0x005ADE50(mem, 0x20, 0) : 0;
//   }
//   0x005AE270(L, &T);                                                 // iterator init (RET 4); then
//   id = 0x005AE2D0(L, &T);                                            // next element (RET 4: returns the element's dword, or 0); T[0] != 0 = "there was an element"
//   while (T[0] != 0) {
//       if (0x00424330(g_pSysInterface->0x98, id) != 0)                // GeomRefToPtr(engine, id) (RET 4); the global is RE-READ on every iteration
//           (this->0x18)->vf001(id);                                    // slot 1 (RET 4); [this+0x18] is re-read; result dead
//       id = 0x005AE2D0(L, &T);
//   }
//   0x005BF900(stream);                                                // skip the rest of the record (plain RET, result dead: the destructor call below overwrites EAX)
//   return 0x005AE5C0(L);                                              // destructor of the temporary list (plain RET)
//
// STACK (R2): the original reserves 0xBC bytes below its saved registers and passes the addresses of T (12 bytes at +0) and L (0x1C bytes at +0x10) to game code; both live in ONE 0xBC-byte
// array here with the same offsets (a callee that writes more than the 12 / 0x1C bytes it needs overwrites the same neighbours as in the original). The lab mocks write the whole 0xAC bytes
// from L to the end of the frame.
//
// EAX AT THE RET: the result of 0x005AE5C0. It writes EAX on every path (`mov eax,fs:[0]` first, or the result of its last virtual call), so it does not depend on the EAX at its entry (checked with
// tools/audit_callee_eax.py: leaky=False) and a plain call returns what the original returns. KNOWN DIFFERENCE, NOT CHECKABLE IN THE LAB (the lab mocks the destructor): for an EMPTY temporary list
// the destructor leaves `fs:[0]` in EAX, i.e. the address of the innermost SEH record at its entry. In the original that is the record of THIS function's own frame (a stack address,
// different on every call and dead once the function returns); here it is the caller's record. No caller can use either value (a dead stack address); the game ignores the return of this
// virtual method.
// SEH: the original installs an SEH frame (handler 0x0062CAD9: destroys L and frees the unconstructed allocation when a callee throws). It is not reproduced here: if a callee throws, an outer
// handler runs without destroying L (leak of the list nodes) and the allocation `mem` leaks. No callee in this function throws on a normal path.
// Verified in the function lab (tests/lab/ZLIST_vf110.cpp; mocks log the CONTENTS of T and L, never their stack addresses). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_vf110(void* self, void* /*edx*/, void* stream) {
    alignas(4) uint8_t frame[0xBC];                       // the original's `sub esp,0xBC` region
    void* const T = frame;                                // [esp+0xC] in the original (12 bytes)
    void* const L = frame + 0x10;                         // [esp+0x1C] in the original (0x1C bytes)
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    h2::callThis<void>(0x005AE590, L);
    h2::callThis<uint32_t>(0x005C08F0, stream, L);
    if (rd<uint32_t>(self, 0x18) == 0u) {
        void* const mem = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        uint32_t made = 0u;
        if (mem != nullptr) made = h2::callThis<uint32_t>(0x005ADE50, mem, 0x20u, 0u);
        wr<uint32_t>(self, 0x18, made);
    }
    h2::callThis<uint32_t>(0x005AE270, L, T);
    uint32_t id = h2::callThis<uint32_t>(0x005AE2D0, L, T);
    while (rd<uint32_t>(T, 0) != 0u) {
        void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
        if (h2::callThis<uint32_t>(0x00424330, engine, id) != 0u) {
            void* const list = rdp(self, 0x18);
            h2::vcall<uint32_t>(list, 1, id);
        }
        id = h2::callThis<uint32_t>(0x005AE2D0, L, T);
    }
    h2::callThis<void>(0x005BF900, stream);
    return h2::callThis<uint32_t>(0x005AE5C0, L);
}

} // namespace h2::impl
