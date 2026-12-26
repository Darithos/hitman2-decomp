// CSharedCom_GetVal -- 0x005B0C60 -- ccom.cpp: read a boolean value record by name: *pval = (stored value != 0), keeping the old value when the record does not exist.
//
//   uint32_t __thiscall CSharedCom_GetVal(CSharedCom* this, const char* name, uint8_t* pval);       // RET 8; EAX = the record's payload size (rec[2]), or 0 when the record does not exist
//
//   val = *pval (zero-extended) ;  rec = this.vt[0xB0/4 = 44](name, 0) (GetpVal; CCom vtable 0x0063B2C0 slot 44 = 0x005B1790, RET 8) ;  if (rec == 0) { *pval = (val != 0) ; return 0 }
//   if ((byte)rec[1]->[0x10] & 1) == 0)  sys.vt[0x24/4 = 9](sys, 0x00699938, name)  (a `__cdecl` print: 3 stack arguments, `add esp,0xC`; sys = **[0x006643D0] = *(0x006A8C5C) = g_pSysCom)
//   n = rec[2] ;  memcpy(&val, rec + rec[0] + 0xC, n) (`rep movsd` n/4 dwords then `rep movsb` n&3, into the original's own argument slot: n > 4 overruns the stack in the ORIGINAL too; the lab drives n <= 4) ;
//   *pval = (val != 0) ;  return n.
// EAX AT THE RET: found: `mov eax,[esi+8]` = n in full (nothing after it writes EAX); not found: the slot-44 result, which is 0 (`test esi,esi ; jnz`): 0 in full. The slot-44 result reaching EAX is exactly 0, so no
// partial-EAX issue. Receiver family (rule (m)): own `this`, slot 44 = 0x005B1790 (RET 8) in CCom (vtable 0x0063B2C0, stored by the CCom constructor/destructor); the abstract base CSharedCom's vtable 0x0063B380 has a
// purecall stub (0x005A0E2D, pops 0) there and is never the receiver of a constructed object. Verified in tests/lab/CSharedCom_GetVal.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CSharedCom_GetVal(void* self, void* /*edx*/, const char* name, uint8_t* pval) {
    uint32_t val = *pval;
    const uint32_t recAddr = h2::vcall<uint32_t>(self, 44, name, 0u);               // slot 0xB0 / 4
    if (recAddr == 0) {
        *pval = (val != 0) ? 1 : 0;
        return 0;
    }
    uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(recAddr));
    const uint32_t info = h2::rd<uint32_t>(rec, 4);
    if ((h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(info)), 0x10) & 1u) == 0) {
        void* const sys = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643D0))));
        void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(sys, 0)));
        reinterpret_cast<void(__cdecl*)(void*, const void*, const char*)>(vt[9])(sys, h2::gaddr(0x00699938), name);
    }
    const uint32_t n = h2::rd<uint32_t>(rec, 8);
    const uint8_t* const data = rec + h2::rd<uint32_t>(rec, 0) + 0xC;
    std::memcpy(&val, data, n);
    *pval = (val != 0) ? 1 : 0;
    return n;
}

} // namespace h2::impl
