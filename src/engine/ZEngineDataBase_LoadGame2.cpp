// ZEngineDataBase::LoadGame2 -- 0x0041C9D0 -- second half of loading a saved game: with a pending load request (sys[0x18A8] != 0) build a local ZLoadGame object O, let the world objects
// restore themselves from it, destroy it, clear the request and re-activate the engine's object list.
//
//   uint32_t __thiscall ZEngineDataBase_LoadGame2(ZEngineDataBase* this);        // plain RET, no stack args
//
//   EAX: sys = [0x006A8C64] when sys[0x18A8] == 0 (nothing else is done: `mov eax,[g]` is the last write to EAX); otherwise the result of the destructor call 0x0042B7D0 (ZLoadGame::~ZLoadGame
//   = `mov [ecx],vtable; jmp 0x0042B7E0 FreeAll`, which writes EAX on every path: EAX = O[0x10] (0 or the result of 0x004029D0 when O[0x10] != 0)).
//
//   if (sys[0x18A8] == 0) return sys;
//   buf = 0x004DFA10(10000000);                                  // cdecl allocator front end
//   sys.vf4();                                                   // slot 4 (+0x10), no args
//   O = ZLoadGame: 0x0042B790(&O, buf, 10000000); 0x0042B9B0(&O, 5, 0x14); 0x0042B800(&O, sys[0x18A8], 3);     // thiscall, RET 8 each
//   if (sys[0x18A0]) sys[0x18A0].vf16(&O);   if (sys[0x189C]) sys[0x189C].vf34(&O);                            // +0x40 / +0x88, RET 4
//   0x00426D30(ECX = this[4], &O);                               // thiscall RET 4
//   if (sys[0x18A0]) sys[0x18A0].vf17(&O);   if (g[0x006A8C7C]) g[0x006A8C7C].vf51(&O);                        // +0x44 / +0xCC, RET 4  (sys[0x18A0] and the second global RE-READ)
//   0x0042B9D0(&O, 10);  sys[0x1704].vf35(&O);  0x0041C280(&O);                                               // thiscall RET 4 / vf35 (+0x8C) RET 4 / thiscall no args
//   sys[0x18A8] = 0;  sys.vf3();                                 // +0x0C, no args
//   this[0xBAA] = 0 (byte);  0x004029D0(buf);                    // cdecl, 1 arg
//   0x00425530(ECX = this[0xC4]);                                // thiscall no args
//   A = sys[0x98][0xAD8][8];                                     // first item of the engine's list (kept in the frame slot A)
//   while (A != 0) {                                             // do-while: A is tested once first
//       f = A[0x3C];  if ((f & 0x4000) && (f & 0x40000) && !(f & 0x2C00)) sys[0x98][0x5D1B].vf0(A);        // slot 0, RET 4 (unaligned pointer read)
//       sys[0x98][0xAD8].vf21(&A);                               // +0x54, RET 4; A re-read afterwards
//   }
//   return 0x0042B7D0(&O);
//
// FRAME (R2): the original reserves 0x28 bytes of locals: [0] = A (the iterator slot), [4..0x28) = O (0x24 bytes: the callees may use all of it). `frame[0x28]` has the same layout.
// The SEH frame (push -1 / handler / fs:[0], state variable) is not reproduced (unobservable without an exception).
// UNCHECKED by the lab: the RET counts of the virtual slots (assumed to pop exactly the pushed arguments), the real class of the list (vf21) and of sys[0x98][0x5D1B] (vf0).
// Globals read: 0x006A8C64 (sys pointer, re-read before every use like the original), 0x006A8C7C (pointer).
// Verified in the function lab (tests/lab/ZEngineDataBase_LoadGame2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadGame2(void* self, void* /*edx*/) {
    {
        void* const sys0 = h2::gp(0x006A8C64);
        if (h2::rd<uint32_t>(sys0, 0x18A8) == 0) return A(sys0);
    }
    uint8_t frame[0x28];
    uint8_t* const Ac = frame;
    uint8_t* const O = frame + 4;
    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, 0x989680u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 4);
    h2::callThis<uint32_t>(0x0042B790, O, buf, 0x989680u);
    h2::callThis<uint32_t>(0x0042B9B0, O, 5u, 0x14u);
    h2::callThis<uint32_t>(0x0042B800, O, h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x18A8), 3u);
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0)) h2::vcall<uint32_t>(o, 16, A(O));
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C)) h2::vcall<uint32_t>(o, 34, A(O));
    h2::callThis<uint32_t>(0x00426D30, h2::rdp(self, 4), A(O));
    if (void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0)) h2::vcall<uint32_t>(o, 17, A(O));
    if (void* const o = h2::gp(0x006A8C7C)) h2::vcall<uint32_t>(o, 51, A(O));
    h2::callThis<uint32_t>(0x0042B9D0, O, 10u);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 35, A(O));
    h2::callThis<uint32_t>(0x0041C280, O);
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x18A8, 0u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 3);
    h2::wr<uint8_t>(self, 0xBAA, 0);
    h2::callCdecl<uint32_t>(0x004029D0, buf);
    h2::callThis<uint32_t>(0x00425530, h2::rdp(self, 0xC4));
    {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t first = h2::rd<uint32_t>(h2::rdp(eng, 0xAD8), 8);
        h2::wr<uint32_t>(Ac, 0, first);
        uint32_t it = first;
        if (it != 0) {
            do {
                const uint32_t f = h2::rd<uint32_t>(P(it), 0x3C);
                if ((f & 0x4000u) && (f & 0x40000u) && !(f & 0x2C00u)) {
                    void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
                    h2::vcall<uint32_t>(h2::rdp(e2, 0x5D1B), 0, it);
                }
                void* const e3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
                h2::vcall<uint32_t>(h2::rdp(e3, 0xAD8), 21, A(Ac));
                it = h2::rd<uint32_t>(Ac, 0);
            } while (it != 0);
        }
    }
    return h2::callThis<uint32_t>(0x0042B7D0, O);
}

} // namespace h2::impl
