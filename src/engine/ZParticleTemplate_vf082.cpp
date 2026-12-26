// ZParticleTemplate vtable slot 82 -- 0x00446600 -- lazily resolve the template's model/particle reference from its name string at +0x48 into the cached pointer at +0x40.
//
//   uint32_t __thiscall ZParticleTemplate_vf082(ZParticleTemplate* this);        // plain RET; EAX = see below (four different values depending on the path)
//
//   callThis(0x00455290, this);                          // ZSTDOBJ_vf082, result dead (EAX is reloaded right after)
//   if ([0x40] != 0) return [0x40];                      // EAX = the cached pointer (already resolved)
//   name = [0x48];                                       // const char*
//   if (name == 0)  return 0;                            // EAX = name = 0
//   if (byte[name] == 0) return name;                    // empty name: EAX = the (non-zero) name pointer
//   ZString str;                                         // 0x80-byte local on the stack (frame: `sub esp,0x80`, the string sits at the start of it)
//   callThis(0x005B2980, &str, name);                    // ZString::ZString(const char*)   (RET 4)
//   [0x40] = callThis(0x00445E90, &str);                 // looks the name up (plain RET; its two RETs both write all of EAX); the RESULT is stored
//   return callThis(0x005B28D0, &str);                   // ZString::~ZString(): its result is what the last `call` leaves in EAX
//
// EAX AT THE RET: [0x40] / 0 / name / the result of the ZString destructor. 0x005B28D0 writes EAX on its first instruction (`mov eax,[ecx]`), so no entry EAX has to be preloaded and a plain
// call returns exactly what the original returns -- BUT on the path where the string is stored inline (the buffer pointer equals this+4) that result is the address of the stack local, which
// differs between any two calls (stack junk, like every ZString destructor result): bit-identity of that value cannot be tested, the call is reproduced (lab mock returns a scripted value).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZParticleTemplate_vf082.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleTemplate_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00455290, self);
    const uint32_t cached = rd<uint32_t>(self, 0x40);
    if (cached != 0u) return cached;
    const uint32_t name = rd<uint32_t>(self, 0x48);
    if (name == 0u) return 0u;
    if (rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(name)), 0) == 0) return name;
    uint8_t str[0x80];                                      // the original's `sub esp,0x80`: the ZString local (the constructors write the whole object)
    h2::callThis<uint32_t>(0x005B2980, str, name);
    const uint32_t found = h2::callThis<uint32_t>(0x00445E90, str);
    wr<uint32_t>(self, 0x40, found);
    return h2::callThis<uint32_t>(0x005B28D0, str);
}

} // namespace h2::impl
