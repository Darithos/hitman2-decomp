// Differential test: CLevelControl_AddItem (0x00507D20) against the original code. __thiscall(this, ref, name), RET 8; g_pSysInterface (0x006A8C64) through tests/lab/sysif.h.
// Mocks (each pops what the real callee pops):
//   direct (thiscall, log ECX + arguments): 0x004206E0 (RET 16) random msg id; 0x00422270 (plain RET) returns the scene-com block; 0x00424330 (RET 4) GeomRefToPtr: the group
//   key -> the group block, the null key -> 0, anything else -> the name record block; 0x00424310 (RET 4) random ref; 0x00508340 (RET 4) zero half of the time;
//   0x00508140 / 0x00507F50 (RET 4) random.
//   virtual: com->vf34(key, &out) (2 args) writes the group key or the null key into *out (the pointer itself is a stack address: not logged);
//   group->vf144(name, 0) (2 args) returns the item block or null; item->vf115(id) (1 arg) and item->vf193() (0 args) return AL zero / non-zero with random upper bits;
//   this[0x6E]->vf71(a, b, c) (3 args) random.
// Names: the name argument is null or a string block; item+4 and record+4 are null ("<NONAME>" 0x00684A94) or a string block. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl_AddItem.cpp"

namespace {
constexpr uint32_t ukd7D20_KG = 0x11110001u, ukd7D20_KN = 0x11110000u;
alignas(16) uint8_t ukd7D20_self[0x100];
alignas(16) uint8_t ukd7D20_com[0x20];
alignas(16) uint8_t ukd7D20_group[0x20];
alignas(16) uint8_t ukd7D20_item[0x100];
alignas(16) uint8_t ukd7D20_rec[0x20];
alignas(16) uint8_t ukd7D20_o71[0x20];
alignas(16) char ukd7D20_str[0x20];
alignas(16) char ukd7D20_str2[0x20];

uint32_t __fastcall ukd7D20_M34(void* self, void*, uint32_t key, uint32_t* out) {
    lab::rec(34, self, key);
    *out = (lab::ret32() % 4 == 0) ? ukd7D20_KN : ukd7D20_KG;
    return lab::ret32();
}
void* __fastcall ukd7D20_M144(void* self, void*, const char* name, uint32_t z) {
    lab::rec(144, self, (uint32_t)(uintptr_t)name, z);
    return (lab::ret32() % 5 < 2) ? nullptr : (void*)ukd7D20_item;
}
uint32_t ukd7D20_al() { const uint32_t r = lab::ret32(); return (r & 0x300) == 0 ? (r & ~0xFFu) : (r | 1u); }
uint32_t __fastcall ukd7D20_M115(void* self, void*, uint32_t id) { lab::rec(115, self, id); return ukd7D20_al(); }
uint32_t __fastcall ukd7D20_M193(void* self, void*) { lab::rec(193, self); return ukd7D20_al(); }
void* __fastcall ukd7D20_M4330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    if (ref == ukd7D20_KG) return ukd7D20_group;
    if (ref == ukd7D20_KN) return nullptr;
    return ukd7D20_rec;
}
void* __fastcall ukd7D20_M2270(void* self, void*) { lab::rec(0x00422270, self); return ukd7D20_com; }
} // namespace

LAB_TEST(0x00507D20, 553, CLevelControl_AddItem) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*);
    const Fn original = (Fn)0x00507D20;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&ukd7D20_M2270);
    cm.mock(0x00424330, (void*)&ukd7D20_M4330);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00508340, (void*)&lab::MockZ<0x00508340, uint32_t>::fn);
    cm.mock(0x00508140, (void*)&lab::MockU32<0x00508140, uint32_t>::fn);
    cm.mock(0x00507F50, (void*)&lab::MockU32<0x00507F50, uint32_t>::fn);
    cm.sites({0x00507D46, 0x00507D63, 0x00507D90, 0x00507DC2, 0x00507DD8, 0x00507E07, 0x00507E34, 0x00507E75, 0x00507EA7, 0x00507EC9, 0x00507ED1, 0x00507EF8,
              0x00507F32});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom, vtGroup, vtItem, vt71;
    vtCom.set(34, (void*)&ukd7D20_M34);
    vtGroup.set(144, (void*)&ukd7D20_M144);
    vtItem.set(115, (void*)&ukd7D20_M115);
    vtItem.set(193, (void*)&ukd7D20_M193);
    vt71.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(ukd7D20_self, sizeof ukd7D20_self);
    sc.add(ukd7D20_com, sizeof ukd7D20_com);
    sc.add(ukd7D20_group, sizeof ukd7D20_group);
    sc.add(ukd7D20_item, sizeof ukd7D20_item);
    sc.add(ukd7D20_rec, sizeof ukd7D20_rec);
    sc.add(ukd7D20_o71, sizeof ukd7D20_o71);
    sys.declare(sc);

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, ukd7D20_self, sizeof ukd7D20_self);
        lab::fill(c.rng, ukd7D20_com, sizeof ukd7D20_com);
        lab::fill(c.rng, ukd7D20_group, sizeof ukd7D20_group);
        lab::fill(c.rng, ukd7D20_item, sizeof ukd7D20_item);
        lab::fill(c.rng, ukd7D20_rec, sizeof ukd7D20_rec);
        lab::fill(c.rng, ukd7D20_o71, sizeof ukd7D20_o71);
        sys.fill(c.rng);
        lab::putp(ukd7D20_com, 0, vtCom.slot);
        lab::putp(ukd7D20_group, 0, vtGroup.slot);
        lab::putp(ukd7D20_item, 0, vtItem.slot);
        lab::putp(ukd7D20_o71, 0, vt71.slot);
        lab::putp(ukd7D20_self, 0x6E, ukd7D20_o71);
        lab::putp(ukd7D20_item, 4, c.rng.coin() ? (void*)ukd7D20_str2 : nullptr);
        lab::putp(ukd7D20_rec, 4, c.rng.coin() ? (void*)ukd7D20_str2 : nullptr);
        const char* name = c.rng.coin() ? ukd7D20_str : nullptr;
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(ukd7D20_self, ref, name); },
                  [&] { return h2::impl::CLevelControl_AddItem(ukd7D20_self, nullptr, ref, name); });
    }
}
