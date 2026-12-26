// ZHITMAN2 vtable slot 380 -- 0x00521230 -- creates the three sub-objects of the player's control state and registers them (vtable slot 379 = "register at index"), then caches
// the objects found at index 3, 5 and 2 (vtable slot 386 = "get registered object").
//
//   uint32_t __thiscall ZHITMAN2_vf380(ZHITMAN2* this);        // plain RET; EAX = the result of the LAST virtual call (slot 386 with argument 2: the object stored at index 2)
//
//   callThis(0x0045F5E0, this);                                                 // ZPlayer_vf380 (resets the registry), result ignored
//   for each (size, ctor, k, field) in { (0x5E, 0x0052B900, 9, +0x124A), (0x847, 0x0052BA90, 8, +0x124E), (0x254, 0x0052C220, 10, +0x1252) }:
//       p = cdecl 0x004DFA10(size);
//       o = p ? thiscall ctor(p, this, k) : 0;                                  // RET 8; every ctor writes EAX = this-of-the-new-object on its only path
//       vt = [this];  [this+field] = o;  vcall slot 379 (vtable +0x5EC)(this, o);      // __thiscall, 1 stack arg, result ignored
//   vt = [this]; r = slot386(3)  (vtable +0x608);   [this+0x1242] = r;
//   vt = [this]; r = slot386(5);                    [this+0x1256] = r;
//   vt = [this]; r = slot386(2);                    [this+0x125A] = r;   return r;
// Callee EAX: slot 386 resolves to 0x0045F5D0 in ZHITMAN2 (the only class whose vtable holds this method; no derived class): `mov eax,[esp+4]; mov eax,[ecx+eax*4+0x9B9]; ret 4` writes
// all of EAX, so the plain vcall result is the original's EAX. The three constructors end in MOV EAX,ESI. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced.
// Verified in the function lab (tests/lab/ZHITMAN2_vf380.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall ZHITMAN2_vf380(void* self, void* /*edx*/) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0045F5E0, self);

    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x5Eu);
    uint32_t o = 0u;
    if (p != 0u) o = h2::callThis<uint32_t>(0x0052B900, P(p), me, 9u);
    h2::wr<uint32_t>(self, 0x124A, o);
    h2::vcall<uint32_t>(self, 379, o);

    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x847u);
    o = 0u;
    if (p != 0u) o = h2::callThis<uint32_t>(0x0052BA90, P(p), me, 8u);
    h2::wr<uint32_t>(self, 0x124E, o);
    h2::vcall<uint32_t>(self, 379, o);

    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x254u);
    o = 0u;
    if (p != 0u) o = h2::callThis<uint32_t>(0x0052C220, P(p), me, 10u);
    h2::wr<uint32_t>(self, 0x1252, o);
    h2::vcall<uint32_t>(self, 379, o);

    uint32_t r = h2::vcall<uint32_t>(self, 386, 3u);
    h2::wr<uint32_t>(self, 0x1242, r);
    r = h2::vcall<uint32_t>(self, 386, 5u);
    h2::wr<uint32_t>(self, 0x1256, r);
    r = h2::vcall<uint32_t>(self, 386, 2u);
    h2::wr<uint32_t>(self, 0x125A, r);
    return r;
}

} // namespace h2::impl
