// ZEngineDataBase destructor body -- 0x0041C050 -- free the engine tables and destroy the embedded sub-objects.
//
//   uint32_t __thiscall ZEngineDataBase_dtor(ZEngineDataBase* this);        // plain RET; EAX = the result of the LAST call (0x005AEE20), see below
//
//   a = [0xAE0]; if (a) { callThis(0x0042A850, a);  cdecl 0x004029D0(a); }                  // (RET 0 / cdecl add esp,4)
//   callThis(0x00422DC0, this) (FreeRoutsLists);  0x00420070 (DeleteBoundTrees);  0x0041FD30 (DeleteAllGeoms);  0x0041FD80 (FreeLightTable)      // all ECX = this, RET 0
//   L = this + 0x18;                                      // an embedded list object (never null in practice: the original tests the LEA result)
//   if (L) { L.vf18(&cookie);  e = L.vf21(&cookie);       // vtable +0x48 / +0x54, one stack argument: the address of a 12-byte local cookie (the callee may write all 12 bytes)
//            while (e) { o = [e + 0x114]; if (o) o.vf0(1);  e = L.vf21(&cookie); } }       // the list vtable is re-read before every call; o.vf0(1) = scalar-deleting destructor
//   v = [0x1C47]; if (v) { [0x1C47] = 0;  cdecl 0x004029D0(v); }                              // the store comes BEFORE the call here
//   v = [0x40];   if (v) cdecl 0x004029D0(v);
//   callThis(0x00420B20, this) (FreeMsgValues)
//   v = [0xBA1]; if (v) { cdecl 0x004029D0(v); [0xBA1] = 0; }                                // ... and AFTER the call here
//   v = [0xBA5]; if (v) { cdecl 0x004029D0(v); [0xBA5] = 0; }
//   callThis(0x005B12D0, this + 0x1C4B);  callThis(0x005B28D0, this + 0xBB7);  callThis(0x005AE5C0, this + 0xAEC);    // member destructors, RET 0
//   return callThis(0x005AEE20, L);                                                             // the list's destructor (RET 0); ECX = L (EDI)
//
// EAX AT THE RET = the result of the last call 0x005AEE20 (nothing touches EAX afterwards). That callee writes EAX on every path (its prologue loads fs:[0]: `mov eax,fs:[0]`, later paths
// return the scalar-deleting-destructor result, the `mov eax,edi` list cursor or still the fs:[0] value), so a plain call keeps its result; note that the fs:[0] value is the exception
// chain head of the CALLER: in the original that is this function's own exception frame, in the hooked version it is the caller's; callers cannot depend on it (stack junk).
// The virtual calls through the embedded list at +0x18 go to one fixed class (list vtables 0x63B4B0 / 0x63B530 whose slots 18 / 21 write EAX on every path); the loaded element's
// vf0 result is dead. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). R2: the cookie is 12 bytes ( `sub esp,0x10` frame, 4 bytes of it
// are not the cookie).
// Verified in the function lab (tests/lab/ZEngineDataBase_dtor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_dtor(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t a = rd<uint32_t>(self, 0xAE0);
    if (a != 0u) {
        h2::callThis<uint32_t>(0x0042A850, P(a));
        h2::callCdecl<uint32_t>(0x004029D0, a);
    }
    h2::callThis<uint32_t>(0x00422DC0, self);
    h2::callThis<uint32_t>(0x00420070, self);
    h2::callThis<uint32_t>(0x0041FD30, self);
    h2::callThis<uint32_t>(0x0041FD80, self);
    void* const list = base + 0x18;
    if (list != nullptr) {
        uint32_t cookie[3];                                  // the original's 12-byte local (the callee may write all of it)
        h2::vcall<uint32_t>(list, 18, &cookie[0]);
        uint32_t e = h2::vcall<uint32_t>(list, 21, &cookie[0]);
        while (e != 0u) {
            void* const o = rdp(P(e), 0x114);
            if (o != nullptr) h2::vcall<uint32_t>(o, 0, 1u);
            e = h2::vcall<uint32_t>(list, 21, &cookie[0]);
        }
    }
    uint32_t v = rd<uint32_t>(self, 0x1C47);
    if (v != 0u) {
        wr<uint32_t>(self, 0x1C47, 0u);
        h2::callCdecl<uint32_t>(0x004029D0, v);
    }
    v = rd<uint32_t>(self, 0x40);
    if (v != 0u) h2::callCdecl<uint32_t>(0x004029D0, v);
    h2::callThis<uint32_t>(0x00420B20, self);
    v = rd<uint32_t>(self, 0xBA1);
    if (v != 0u) {
        h2::callCdecl<uint32_t>(0x004029D0, v);
        wr<uint32_t>(self, 0xBA1, 0u);
    }
    v = rd<uint32_t>(self, 0xBA5);
    if (v != 0u) {
        h2::callCdecl<uint32_t>(0x004029D0, v);
        wr<uint32_t>(self, 0xBA5, 0u);
    }
    h2::callThis<uint32_t>(0x005B12D0, base + 0x1C4B);
    h2::callThis<uint32_t>(0x005B28D0, base + 0xBB7);
    h2::callThis<uint32_t>(0x005AE5C0, base + 0xAEC);
    return h2::callThis<uint32_t>(0x005AEE20, list);
}

} // namespace h2::impl
