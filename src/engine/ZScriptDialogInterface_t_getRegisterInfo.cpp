// ZScriptDialogInterface_t::getRegisterInfo() -- 0x0057AAC0 (dialog_if.cpp) -- registers the seven dialog messages with the engine database
// (ZEngineDataBase::RegisterZMsg 0x004206E0(name, 0, __FILE__ 0x00695FEC, line 0x178..0x17E); the 16-bit message ids go to this->0x93, 0x91,
// 0x9D, 0xA3, 0xA5, 0xA7, 0x8F) and looks up three scene values through the scene com (GetSceneCom 0x00422270, then com->vf34(name, &out)): the
// first and third are turned into pointers with GeomRefToPtr 0x00424330 (this->0x95, this->0x9F), the second is stored as it is (this->0x99).
//
//   uint32_t __thiscall ZScriptDialogInterface_t_getRegisterInfo(ZScriptDialogInterface_t* this);   // plain RET, no stack arguments
//
// g_pSysInterface (0x006A8C64) is re-read before every engine call, as the original does; the engine is [g_pSysInterface+0x98].
// EAX at return: the last GeomRefToPtr result (0x00424330: `mov ecx,[ecx+4] ; jmp 0x00428470`, which writes all of EAX on both its paths).
// The scene com is a CCom (engine+0x1C4B); its slot 34 (+0x88) takes two arguments (name, &out) and fills out (as in
// CLevelControl02_ProceedToNextLevel); the out dword is set to 0 before each call, as in the original.
// Callees: 0x004206E0 __thiscall RET 0x10, 0x00422270 __thiscall plain RET, 0x00424330 __thiscall RET 4 (through its tail jump).
// Verified in the function lab (tests/lab/ZScriptDialogInterface_t_getRegisterInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* UicDlgEngine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZScriptDialogInterface_t_getRegisterInfo(void* self, void* /*edx*/) {
    struct Msg { uint32_t name, line, field; };
    static const Msg kMsgs[7] = {
        {0x00688B18u, 0x178u, 0x93u}, {0x00688B08u, 0x179u, 0x91u}, {0x0068BE34u, 0x17Au, 0x9Du}, {0x0068B270u, 0x17Bu, 0xA3u},
        {0x0068B25Cu, 0x17Cu, 0xA5u}, {0x0068B248u, 0x17Du, 0xA7u}, {0x0069601Cu, 0x17Eu, 0x8Fu},
    };
    for (const Msg& m : kMsgs) {
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, UicDlgEngine(), h2::gaddr(m.name), 0u, h2::gaddr(0x00695FEC), m.line);   // RegisterZMsg
        h2::wr<uint16_t>(self, m.field, (uint16_t)id);
    }
    uint32_t out = 0;
    void* com = h2::callThis<void*>(0x00422270, UicDlgEngine());                // GetSceneCom
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00686370), &out);
    h2::wr<uint32_t>(self, 0x95, h2::callThis<uint32_t>(0x00424330, UicDlgEngine(), out));   // GeomRefToPtr

    com = h2::callThis<void*>(0x00422270, UicDlgEngine());
    out = 0;
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00686370), &out);
    h2::wr<uint32_t>(self, 0x99, out);

    com = h2::callThis<void*>(0x00422270, UicDlgEngine());
    out = 0;
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00688B2C), &out);
    const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, UicDlgEngine(), out);
    h2::wr<uint32_t>(self, 0x9F, ptr);
    return ptr;
}

} // namespace h2::impl
