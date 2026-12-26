// ZEngineDataBase::GetGeomFilesData -- 0x0041E140 -- read the geometry files cache file into a caller buffer through g_pSysFile (0x006A8C60).
//
//   uint32_t __thiscall ZEngineDataBase::GetGeomFilesData(ZEngineDataBase* this, void* data, uint32_t size);   // RET 8
//
//   ZString name;                                               // 0x80-byte local
//   callThis(0x0041D0F0, this, &name, 0x00684570);               // CalcCacheFileName(this, MYSTR* out, const char* ext) (RET 8)
//   vt = (*g_pSysFile);  cstr = callThis(0x005B3060, &name);    // ZString::c_str() = dword [name]
//   g_pSysFile->vt[0x5C](cstr, data, size, 0, 0);               // vf23 (RET 0x14); the global is read twice: vtable first, `this` after the c_str call
//   callThis(0x00422CF0, this, 2, 0, 0x3F800000);         // SetAllocSequencePercent (RET 0xC; the float argument is passed as its bits; ST0 result dropped by `FSTP ST0`)
//   return callThis(0x005B28D0, &name);                         // ~ZString; its result is EAX
//
// EAX AT THE RET: the result of ~ZString (0x005B28D0), the last call. It does `mov eax,[ecx]` first and returns that (the string's character pointer = its own inline buffer on the
// stack) or the result of a free call: stack JUNK in the original that cannot be bit-identical in a reimplementation (different frame). The call is reproduced and its result returned; with
// the mocked destructor of the lab it is compared exactly. Callee-EAX: the destructor and 0x00422CF0 write all of EAX on every path; the result of slot 23 of g_pSysFile (0x0040F3C0) is dead.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). R2: the string local has the original's 0x80 bytes. Globals: 0x006A8C60 (pointer, read twice,
// h2::gp) and the .data string address 0x00684570 passed by ADDRESS (h2::gaddr). Verified in the function lab (tests/lab/ZEngineDataBase_GetGeomFilesData.cpp).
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

uint32_t __fastcall ZEngineDataBase_GetGeomFilesData(void* self, void* /*edx*/, void* data, uint32_t size) {
    uint8_t name[0x80];                                     // the original's `sub esp,0x80`: the whole frame below the saved fs:[0] is the ZString
    h2::callThis<uint32_t>(0x0041D0F0, self, A(name), A(h2::gaddr(0x00684570)));
    void* const sys1 = h2::gp(0x006A8C60);
    const uint32_t vt = rd<uint32_t>(sys1, 0);              // the vtable is read BEFORE the c_str call ...
    const uint32_t cstr = h2::callThis<uint32_t>(0x005B3060, name);
    void* const sys2 = h2::gp(0x006A8C60);                  // ... and the global is read AGAIN for `this` of the virtual call
    // slot 23 (+0x5C), __thiscall, five stack arguments (RET 0x14): (name, data, size, 0, 0); the result is dead
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(rd<uint32_t>(P(vt), 0x5C))(sys2, cstr, A(data), size, 0u, 0u);
    h2::callThis<float>(0x00422CF0, self, 2u, 0u, 0x3F800000u);      // SetAllocSequencePercent(this, 2, nullptr, 0x3F800000): the float result is popped (FSTP ST0) and dropped
    return h2::callThis<uint32_t>(0x005B28D0, name);        // ~ZString: its result is the EAX of the whole function
}

} // namespace h2::impl
