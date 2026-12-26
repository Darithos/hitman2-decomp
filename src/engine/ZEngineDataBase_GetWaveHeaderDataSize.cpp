// ZEngineDataBase::GetWaveHeaderDataSize -- 0x0041DE40 -- size of the wave header data cache file: build the cache file name, ask g_pSysFile (0x006A8C60) for it.
//
//   uint32_t __thiscall ZEngineDataBase::GetWaveHeaderDataSize(ZEngineDataBase* this);   // plain RET (no stack arguments)
//
//   ZString name;                                               // 0x80-byte local
//   callThis(0x0041D0F0, this, &name, 0x00684568);               // CalcCacheFileName(this, MYSTR* out, const char* ext) (RET 8)
//   vt = (*g_pSysFile);  cstr = callThis(0x005B3060, &name);    // ZString::c_str() = dword [name]
//   r = g_pSysFile->vt[0x30](cstr, 0);                          // vf12 (RET 8); the global is read twice: vtable first, `this` after the c_str call
//   callThis(0x005B28D0, &name);                                // ~ZString
//   return r;
//
// EAX AT THE RET: the result of the virtual call (kept in ESI across the destructor). Callee-EAX: g_pSysFile is only ever a ZSysFile (vtable 0x0063BA40, set by its ctor 0x0040EB00); its
// slot 12 (0x0040F000, RET 8) starts with `mov al,[ebp+0xC]` but overwrites ALL of EAX (`mov eax,[esi]`) before any ret on every path, so the entry EAX is dead and a plain call is exact
// (0x0040F000 and the destructor 0x005B28D0 reported safe by the audit_callee_eax dataflow).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). R2: the string local has the original's 0x80 bytes. Globals: 0x006A8C60 (pointer, read twice,
// h2::gp) and the .data string address 0x00684568 passed by ADDRESS (h2::gaddr). Verified in the function lab (tests/lab/ZEngineDataBase_GetWaveHeaderDataSize.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_GetWaveHeaderDataSize(void* self, void* /*edx*/) {
    uint8_t name[0x80];                                     // the original's `sub esp,0x80`: the whole frame below the saved fs:[0] is the ZString
    h2::callThis<uint32_t>(0x0041D0F0, self, A(name), A(h2::gaddr(0x00684568)));
    void* const sys1 = h2::gp(0x006A8C60);
    const uint32_t vt = rd<uint32_t>(sys1, 0);              // the vtable is read BEFORE the c_str call ...
    const uint32_t cstr = h2::callThis<uint32_t>(0x005B3060, name);
    void* const sys2 = h2::gp(0x006A8C60);                  // ... and the global is read AGAIN for `this` of the virtual call
    const uint32_t r = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(rd<uint32_t>(P(vt), 0x30))(sys2, cstr, 0u);
    h2::callThis<uint32_t>(0x005B28D0, name);               // result dead (the Size variants return the vf12 result, kept in ESI)
    return r;
}

} // namespace h2::impl
