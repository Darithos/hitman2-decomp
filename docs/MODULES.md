# Module map

Original source files recovered from `__FILE__` strings embedded in asserts.
`certain` = between the first and last function that references the file's name. `probable` = extended to the
neighbouring anchored files, where the file's remaining functions must sit.

| Source file | certain range | probable range | fns (certain / probable) | classes in range |
|---|---|---|---|---|
| `engine\system\_wintel\sysinterfacewintel.cpp` | 00417F10-0041A2BF | 00417F10-0041BD6F | 17 / 59 | ZTreeGroup, ZWINOBJSPRITEHOLDER |
| `engine\enginedata\enginedatabase.cpp` | 0041BD70-00424B3F | 0041A2C0-0042C42F | 163 / 395 | CMapIconDraw, ZAllocMany, ZHM2BinocularCamera, ZLIGHT, ZParticleController, ZWINOBJSPRITEHOLDER |
| `engine\geomsbase\baseevent.cpp` | 0042C430-0042C75F | 00424B40-0042D28F | 1 / 219 | Z2DOBJ, ZAllocMany, ZBloodSpray, ZBreath, ZHM2BinocularCamera, ZLIGHT |
| `engine\geomsbase\zboneparticle.cpp` | 0042D290-0042EA0F | 0042C760-0043803F | 10 / 153 | Z2DOBJ, ZAllocMany, ZBOUND, ZBOXGATEGROUP, ZBloodSpray, ZBreath ... |
| `engine\geomsbase\zcloth.cpp` | 00438040-0043824F | 0042EA10-0044672F | 2 / 568 | ZBOUND, ZBOXGATEGROUP, ZBloodSpray, ZBreath, ZCAMERA, ZCloth ... |
| `engine\geomsbase\zparticle.cpp` | 00446730-0044758F | 00438250-0044AC9F | 11 / 511 | ZAllocMany, ZCameraOverlay, ZCloth, ZCubeGrid, ZCubeGridParticles, ZDebugGeom ... |
| `engine\geomsbase\zparticlebox.cpp` | 0044ACA0-0044ACCF | 00447590-004523AF | 1 / 204 | CHM2MapRasterScaler, ZAllocMany, ZBloodSplatters, ZBloodSpray, ZBloodStains, ZBoxPrimitive ... |
| `engine\geomsbase\zshape.cpp` | 004523B0-0045266F | 0044ACD0-0045458F | 1 / 170 | CHM2MapRasterScaler, ZBloodSplatters, ZBloodSpray, ZBloodStains, ZBoxPrimitive, ZBulletMarks ... |
| `engine\geomsbase\zsndobj.cpp` | 00454590-0045475F | 00452670-0045B24F | 1 / 162 | ZGEOM, ZGROUP, ZSHAPE, ZSNDOBJ, ZSTDOBJ, ZTreeGroup |
| `engine\geomsextend\zplayer.cpp` | 0045B250-0045EEBF | 00454760-004611EF | 72 / 294 | ZAllocMany, ZCTRLIKLNKOBJ, ZGEOM, ZGROUP, ZLNKOBJ, ZLNKWHANDS ... |
| `engine\geomsextend\zactionarbiter.cpp` | 004611F0-00462FDF | 0045EEC0-0046359F | 35 / 123 | ZActionArbiter, ZAllocMany, ZPlayer |
| `engine\geomsextend\zactor.cpp` | 004635A0-0046ABCF | 00462FE0-0046BEFF | 84 / 124 | ZActionArbiter, ZActor, ZBOXSTDOBJ, ZCTRLIKLNKOBJ, ZConditionList |
| `engine\geomsextend\zconditionlist.cpp` | 0046BF00-0046E2FF | 0046ABD0-0046FFFF | 34 / 112 | ZActor, ZBOXSTDOBJ, ZCTRLIKLNKOBJ, ZConditionList |
| `engine\geomsextend\ziklnkobj.cpp` | 00470000-0047216F | 0046E300-004729EF | 65 / 148 | ZCTRLIKLNKOBJ, ZConditionList, ZIKLNKOBJ |
| `engine\geomsextend\zitem.cpp` | 004729F0-00479C2F | 00472170-0047BACF | 221 / 300 | ZIKLNKOBJ, ZItem, ZItemAmmo, ZItemButton, ZItemContainer, ZItemTemplate ... |
| `engine\geomsextend\zlnkobj.cpp` | 0047BAD0-0047F5DF | 00479C30-0047FF5F | 86 / 142 | ZGEOM, ZItem, ZItemAmmo, ZItemButton, ZItemContainer, ZItemTemplate ... |
| `engine\geomsextend\zlnkwhands.cpp` | 0047FF60-00483A7F | 0047F5E0-004859AF | 62 / 122 | ZENVIRONMENT, ZGEOM, ZLNKOBJ, ZLNKWHANDS |
| `engine\geomsextend\zlnkwhandsactions.cpp` | 004859B0-004860BF | 00483A80-004860BF | 6 / 56 | ZGEOM, ZLNKWHANDS |
| `engine\geomsextend\zpathfinderblocker.cpp` | 004860C0-0048627F | 004860C0-004862CF | 4 / 6 | ZGROUP |
| `engine\geomsextend\zshotobj.cpp` | 004862D0-00487ECF | 00486280-0048905F | 19 / 54 | ZItem, ZSHOTOBJ |
| `engine\eventsbase\action.cpp` | 00489060-004892EF | 00487ED0-0048B81F | 1 / 72 | ZSHOTOBJ |
| `engine\eventsbase\actorcollision.cpp` | 0048B820-0048BCDF | 004892F0-0048C20F | 1 / 52 |  |
| `engine\eventsbase\checkinside.cpp` | 0048C210-0048C36F | 0048BCE0-0048D59F | 1 / 32 |  |
| `engine\eventsbase\checkside.cpp` | 0048D5A0-0048D68F | 0048C370-0048D92F | 1 / 25 |  |
| `engine\eventsbase\checkvisible.cpp` | 0048D930-0048DC7F | 0048D690-00490B3F | 1 / 46 |  |
| `engine\eventsbase\cutsequence.cpp` | 00490B40-0049718F | 0048DC80-0049B06F | 64 / 207 | ZAllocMany |
| `engine\eventsbase\eventsbase.cpp` | 0049B070-0049B8EF | 00497190-0049D3AF | 7 / 162 | ZAllocMany |
| `engine\eventsbase\geomsound.cpp` | 0049D3B0-0049D54F | 0049B8F0-0049DCBF | 1 / 70 | ZPICOBJ |
| `engine\eventsbase\inventory.cpp` | 0049DCC0-0049ECDF | 0049D550-0049F76F | 10 / 44 | ZPICOBJ |
| `engine\eventsbase\pointeroptions.cpp` | 0049F770-0049F90F | 0049ECE0-0049FCAF | 1 / 24 |  |
| `engine\eventsbase\rangenotify.cpp` | 0049FCB0-004A001F | 0049F910-004A218F | 1 / 59 |  |
| `engine\eventsbase\sigtecon.cpp` | 004A2190-004A232F | 004A0020-004A36CF | 1 / 76 |  |
| `engine\eventsbase\soundcontrol.cpp` | 004A36D0-004A9DEF | 004A2330-004AD45F | 88 / 206 |  |
| `engine\eventsbase\stdrouts.cpp` | 004AD460-004AD56F | 004A9DF0-004B304F | 1 / 233 |  |
| `engine\eventsbase\zgeomparticle.cpp` | 004B3050-004B31CF | 004AD570-004B5D8F | 1 / 171 |  |
| `engine\eventsbase\zmatposanim.cpp` | 004B5D90-004B624F | 004B31D0-004B661F | 1 / 39 |  |
| `engine\eventsbase\zparamanim.cpp` | 004B6620-004B666F | 004B6250-004B7ACF | 1 / 33 |  |
| `engine\eventsbase\zshotactivate.cpp` | 004B7AD0-004B7F7F | 004B6670-004C4BCF | 3 / 432 | ZBUTTON, ZCHAROBJ, ZCONTROL, ZExtCharObj, ZFONT, ZFRAME ... |
| `engine\camera\basecamera.cpp` | 004C4BD0-004C4D1F | 004B7F80-004C58BF | 1 / 426 | ZBUTTON, ZCHAROBJ, ZCONTROL, ZExtCharObj, ZFONT, ZFRAME ... |
| `engine\camera\cameracontrol.cpp` | 004C58C0-004C65FF | 004C4D20-004C957F | 10 / 61 | ZWINPIC |
| `engine\camera\newdialogcamera.cpp` | 004C9580-004C9DAF | 004C6600-004CB34F | 1 / 47 |  |
| `hitman2\background\button.cpp` | 004CB350-004CB6FF | 004C9DB0-004CB91F | 4 / 25 |  |
| `hitman2\background\clothbundle.cpp` | 004CB920-004CBBFF | 004CB700-004CCCFF | 4 / 37 |  |
| `hitman2\background\doors.cpp` | 004CCD00-004D05CF | 004CBC00-004D1E4F | 38 / 94 |  |
| `hitman2\background\elevator.cpp` | 004D1E50-004D386F | 004D05D0-004D4EFF | 21 / 93 |  |
| `hitman2\background\hm2events.cpp` | 004D4F00-004D51FF | 004D3870-004D5EEF | 5 / 78 |  |
| `hitman2\background\hm2lights.cpp` | 004D5EF0-004D64EF | 004D5200-004D68FF | 9 / 51 |  |
| `hitman2\background\hm2weaponsallowed.cpp` | 004D6900-004D6A7F | 004D64F0-004D6F9F | 1 / 28 |  |
| `hitman2\background\penetrate.cpp` | 004D6FA0-004D704F | 004D6A80-004D74FF | 1 / 23 |  |
| `hitman2\background\projectilehit.cpp` | 004D7500-004D790F | 004D7050-004D7DCF | 6 / 25 |  |
| `hitman2\background\sniper.cpp` | 004D7DD0-004D7EDF | 004D7910-004D933F | 1 / 62 |  |
| `engine\dynamics\particle3.cpp` | 004D9340-004E3D3F | 004D7EE0-004E414F | 67 / 126 |  |
| `engine\dynamics\rigidbody.cpp` | 004E4150-004E8D0F | 004E3D40-004EADDF | 25 / 67 |  |
| `hitman2\camera\hm2basecamera.cpp` | 004EADE0-004EAEEF | 004E8D10-004EB86F | 1 / 41 |  |
| `hitman2\camera\hm2binocularcam.cpp` | 004EB870-004EBBFF | 004EAEF0-004ECE5F | 5 / 31 | ZHM2BinocularCamera |
| `hitman2\camera\hm2camera1stp.cpp` | 004ECE60-004ECE8F | 004EBC00-004EECAF | 1 / 65 | ZHM2BinocularCamera, ZHM2CameraClass |
| `hitman2\camera\hm2nightvisioncamera.cpp` | 004EECB0-004EED8F | 004ECE90-004EF95F | 1 / 69 | ZHM2BinocularCamera, ZHM2CameraClass, ZHM2NightvisionCamera, ZHM2OverlayCamera |
| `hitman2\camera\hm2scopecamera.cpp` | 004EF960-004F0ADF | 004EED90-004F369F | 9 / 65 | ZHM2BinocularCamera, ZHM2NightvisionCamera, ZHM2OverlayCamera, ZHM2SniperCamera |
| `hitman2\camera\hm2snipercam.cpp` | 004F36A0-004F3C1F | 004F0AE0-004F68DF | 2 / 83 | ZBoid, ZHM2SniperCamera |
| `hitman2\characters\Boid.cpp` | 004F68E0-004F8D8F | 004F3C20-004F937F | 23 / 76 | ZBoid, ZHM2SniperCamera |
| `hitman2\characters\c0_1.cpp` | 004F9380-004F97DF | 004F8D90-004F9E8F | 3 / 16 | ZBoid |
| `hitman2\characters\c0_2.cpp` | 004F9E90-004FA23F | 004F97E0-004FA72F | 2 / 17 |  |
| `hitman2\characters\c1_1.cpp` | 004FA730-004FAB8F | 004FA240-004FAD6F | 3 / 15 |  |
| `hitman2\characters\c2_1.cpp` | 004FAD70-004FB23F | 004FAB90-004FB62F | 4 / 20 |  |
| `hitman2\characters\c2_3.cpp` | 004FB630-004FB6BF | 004FB240-004FBC0F | 1 / 18 |  |
| `hitman2\characters\C2_3PhoneMobile.cpp` | 004FBC10-004FBD8F | 004FB6C0-004FBF9F | 1 / 15 |  |
| `hitman2\characters\c2_4.cpp` | 004FBFA0-004FC1AF | 004FBD90-004FD0DF | 4 / 49 |  |
| `hitman2\characters\c3_3.cpp` | 004FD0E0-004FD61F | 004FC1B0-004FD83F | 2 / 46 |  |
| `hitman2\characters\c3_3LaserDoor.cpp` | 004FD840-004FD99F | 004FD620-004FED6F | 1 / 30 |  |
| `hitman2\characters\C4_1LaundryChute.cpp` | 004FED70-004FF04F | 004FD9A0-004FF2EF | 1 / 30 |  |
| `hitman2\characters\C4_1MetalDetector.cpp` | 004FF2F0-004FF81F | 004FF050-004FF90F | 6 / 16 |  |
| `hitman2\characters\c4_2.cpp` | 004FF910-004FFA5F | 004FF820-0050028F | 1 / 26 |  |
| `hitman2\characters\c5_2.cpp` | 00500290-0050030F | 004FFA60-005005BF | 1 / 29 |  |
| `hitman2\characters\C5_2JeepEngine.cpp` | 005005C0-0050073F | 00500310-00500A3F | 1 / 16 |  |
| `hitman2\characters\c5_3.cpp` | 00500A40-00500ABF | 00500740-00500FDF | 1 / 22 |  |
| `hitman2\characters\c6_2.cpp` | 00500FE0-0050138F | 00500AC0-0050151F | 5 / 23 |  |
| `hitman2\characters\c6_3.cpp` | 00501520-0050181F | 00501390-00501ECF | 1 / 18 |  |
| `hitman2\characters\c7_1.cpp` | 00501ED0-0050209F | 00501820-00503FBF | 1 / 68 | ZHM2ItemTemplateWeapon, ZHM2ItemWeapon |
| `hitman2\characters\hm2weapons.cpp` | 00503FC0-00504F6F | 005020A0-00505E8F | 19 / 95 | ZExplosive, ZHM2ItemTemplateWeapon, ZHM2ItemWeapon, ZPianoWirePart |
| `hitman2\characters\levelcontrol.cpp` | 00505E90-0050864F | 00504F70-005092AF | 22 / 59 | ZExplosive, ZHM2ItemTemplateWeapon, ZHM2ItemWeapon, ZPianoWirePart |
| `hitman2\characters\tracklnk_hm2.cpp` | 005092B0-0050C65F | 00508650-0050D66F | 59 / 105 | ZTRACKLNKHM2 |
| `hitman2\characters\WaypointFollow.cpp` | 0050D670-0050E57F | 0050C660-0050F39F | 9 / 68 | ZCoverBlock, ZTRACKLNKHM2, ZWaypointCover |
| `hitman2\characters\waypointrouts.cpp` | 0050F3A0-0050FEEF | 0050E580-0051082F | 17 / 75 | ZCoverBlock, ZEditorGroup, ZWaypointAlarm, ZWaypointBeacon, ZWaypointCover, ZWaypointHelp |
| `hitman2\characters\zhitman2.cpp` | 00510830-0051F35F | 0050FEF0-005224CF | 122 / 215 | ZCoverBlock, ZHITMAN2, ZWaypointAlarm, ZWaypointBeacon, ZWaypointCover, ZWaypointHelp |
| `hitman2\characters\zhitman2actions.cpp` | 005224D0-00527D5F | 0051F360-0052DA1F | 92 / 225 | ZHITMAN2, ZWaypointAlarm |
| `hitman2\characters\zhitman2visible.cpp` | 0052DA20-0052DB8F | 00527D60-0052DFCF | 1 / 79 |  |
| `hitman2\gui\briefingmenu.cpp` | 0052DFD0-005307CF | 0052DB90-00534CBF | 14 / 137 | CGfxHandlerHitman2, CHM2Button, CHM2ButtonCustom, CHM2Slider |
| `hitman2\gui\guimain.cpp` | 00534CC0-0053D34F | 005307D0-0053D45F | 61 / 179 | CGfxHandlerHitman2, CHM2Button, CHM2ButtonCustom, CHM2Slider |
| `hitman2\gui\infodisplay.cpp` | 0053D460-0053D67F | 0053D350-00543BDF | 1 / 80 | CHM2MapRasterScaler, CMapIconDraw |
| `hitman2\gui\ingamemenu.cpp` | 00543BE0-0054537F | 0053D680-005473DF | 13 / 120 | CHM2MapRasterScaler, CMapIconDraw |
| `hitman2\gui\invdetails.cpp` | 005473E0-0054759F | 00545380-005481BF | 1 / 39 |  |
| `hitman2\gui\inventoryMenu.cpp` | 005481C0-0054A27F | 005475A0-0054CE8F | 13 / 72 | ZLanguageVersion |
| `hitman2\gui\MainMenu.cpp` | 0054CE90-0054D69F | 0054A280-0055110F | 1 / 120 | ZLanguageVersion |
| `hitman2\gui\optionsmenu.cpp` | 00551110-0055123F | 0054D6A0-0055628F | 1 / 174 |  |
| `hitman2\gui\savemenu.cpp` | 00556290-0055635F | 00551240-00558C3F | 1 / 155 |  |
| `hitman2\gui\selectlist.cpp` | 00558C40-00558FEF | 00556360-0055D4EF | 1 / 88 |  |
| `hitman2\gui\statisticsscreen.cpp` | 0055D4F0-0055F4BF | 00558FF0-0055F86F | 16 / 69 |  |
| `hitman2\gui\stressmeter.cpp` | 0055F870-0055F96F | 0055F4C0-00565B1F | 1 / 105 | ZMoveOnSpline, ZOnScreenDisplay |
| `hitman2\_HM2_interfaces\Boid_if.cpp` | 00565B20-00565D9F | 0055F970-0056E98F | 1 / 147 | ZMoveOnSpline, ZOnScreenDisplay |
| `hitman2\_HM2_interfaces\levelcontrol_if.cpp` | 0056E990-0056F8CF | 00565DA0-0057533F | 3 / 87 |  |
| `hitman2\_HM2_interfaces\tracklnk_hm2_if.cpp` | 00575340-0057677F | 0056F8D0-0057A91F | 4 / 62 |  |
| `engine\ScriptInterfaces\dialog_if.cpp` | 0057A920-0057C91F | 00576780-0057F79F | 10 / 70 |  |
| `engine\ScriptInterfaces\item_if.cpp` | 0057F7A0-005800CF | 0057C920-00585C0F | 1 / 86 |  |
| `engine\ScriptInterfaces\actor_if.cpp` | 00585C10-00586BBF | 005800D0-0058833F | 1 / 78 |  |
| `engine\ScriptInterfaces\list_if.cpp` | 00588340-0058880F | 00586BC0-0058ACAF | 1 / 51 |  |
| `engine\ScriptInterfaces\zgeom_if.cpp` | 0058ACB0-0058D63F | 00588810-0058FA6F | 8 / 69 |  |
| `engine\shared\vehicles\car.cpp` | 0058FA70-005919DF | 0058D640-00591E4F | 24 / 75 | ZCar |
| `engine\shared\vehicles\moveonspline.cpp` | 00591E50-0059351F | 005919E0-0059508F | 42 / 90 | ZCar, ZMoveOnSpline |
| `engine\shared\vehicles\vehicle.cpp` | 00595090-005952CF | 00593520-00598B9F | 1 / 155 | ZMoveOnSpline, ZVehicle |
| `engine\pathfinder\timeslicing.cpp` | 00598BA0-00598BBF | 005952D0-00598CCF | 1 / 130 | ZPathfinder3, ZVehicle |
| `engine\pathfinder\timeslicing.h` | 00598CD0-0059EBAF | 00598BC0-0059EBAF | 80 / 86 | ZPathfinder3 |
| `engine\pathfinder\zpathfinder3.cpp` | 00598F40-0059A84F | 00598F40-005C1C1F | 27 / 795 | ZGEOM, ZPathfinder3, ZWINOBJSPRITEHOLDER |
| `engine\zstdlib\zmath.cpp` | 005C1C20-005C1D3F | 0059A850-005D49BF | 1 / 987 | ZGEOM, ZPathfinder3, ZTreeGroup, ZWINOBJSPRITEHOLDER |
| `engine\SDL_Engine\Glacier\scriptdll.cpp` | 005D49C0-005D54CF | 005C1D40-005EE0BF | 10 / 650 | ZGEOM, ZTreeGroup |
| `engine\Audio\soundengine\sound.cpp` | 005EE0C0-005EF4AF | 005D54D0-005FB2CF | 14 / 597 | ZCAMERA, ZGEOM, ZIKLNKOBJ, ZItemTemplate, ZLIST, ZLNKOBJ ... |
| `engine\Audio\soundengine\eventcontroller.cpp` | 005FB2D0-005FB38F | 005EF4B0-00612A8F | 1 / 376 | ZCAMERA, ZIKLNKOBJ, ZItemTemplate, ZLIST, ZLNKOBJ, ZSTDOBJ |
| `engine\drawing\zcollisionbox.cpp` | 00612A90-00612B5F | 005FB390-00612B5F | 1 / 215 |  |

<!-- partition:begin (tools/partition.py --write; everything below is generated) -->

## Partition of all functions (generated by `tools/partition.py --write`)

13943 functions, 2,006,063 bytes of code. Not the game's own code and not to be reimplemented:

| Status | What | Functions | Bytes |
|---|---|---|---|
| `skip:crt` | MSVC 6 runtime | 317 | 48,563 |
| `skip:eh` | compiler-generated EH funclet | 3,247 | 37,664 |
| `skip:lib` | AM:3D DieselPower loader stub | 5 | 1,968 |
| `skip:lib` | DirectX error strings (dxerr8) | 1 | 1,171 |
| `skip:lib` | Ogg Vorbis decoder | 161 | 52,476 |
| `skip:lib` | expat XML parser | 150 | 48,891 |
| `skip:lib` | zlib 1.1.3 | 50 | 18,151 |

Game code: **10,012 functions, 1,797,179 bytes**. Lab-verified: 2,970 functions (29.7%), 334,912 bytes (18.6%). Left: **7,042 functions, 1,462,267 bytes**.

How the module of a function was decided (`module_src` column of `tracking/functions.csv`): `ps2` 2,594, `pc_file` 2,391, `near` 2,322, `fill` 2,133, `callers` 437, `ps2_hdr` 134. `pc_file`/`ps2` are evidence, `fill` follows from the contiguous layout of a translation unit, `callers`/`ps2_hdr`/`near` are estimates (`near`: this module or the next one above it).

| Module | Functions | Bytes | Verified | Verified bytes | Left | Left > 1000 B | Left <= 16 B | PS2 twin |
|---|---|---|---|---|---|---|---|---|
| `engine/audio/soundengine/eventcontroller.cpp` | 35 | 3,825 | 0 | 0 | 35 | 0 | 3 | 0 |
| `engine/audio/soundengine/sound.cpp` | 274 | 40,487 | 4 | 16 | 270 | 6 | 43 | 2 |
| `engine/audio/soundengine/soundgraph.cpp` | 55 | 10,539 | 0 | 0 | 55 | 2 | 10 | 1 |
| `engine/camera/basecamera.cpp` | 14 | 1,642 | 12 | 1,204 | 2 | 0 | 0 | 8 |
| `engine/camera/cameracontrol.cpp` | 74 | 17,010 | 8 | 447 | 66 | 2 | 10 | 33 |
| `engine/camera/newdialogcamera.cpp` | 20 | 7,316 | 3 | 141 | 17 | 2 | 1 | 8 |
| `engine/drawing/ragdoll2.cpp` | 19 | 16,495 | 0 | 0 | 19 | 2 | 1 | 3 |
| `engine/drawing/renderbase.cpp` | 16 | 4,101 | 0 | 0 | 16 | 2 | 2 | 2 |
| `engine/drawing/zbonemodifybase.cpp` | 27 | 5,935 | 0 | 0 | 27 | 2 | 1 | 18 |
| `engine/drawing/zcollisionbox.cpp` | 42 | 17,364 | 0 | 0 | 42 | 5 | 0 | 10 |
| `engine/drawing/zprimcontrolbase.cpp` | 9 | 204 | 0 | 0 | 9 | 0 | 0 | 5 |
| `engine/dynamics/particle3.cpp` | 84 | 44,406 | 55 | 11,039 | 29 | 8 | 2 | 56 |
| `engine/dynamics/rigidbody.cpp` | 39 | 22,237 | 2 | 72 | 37 | 5 | 1 | 13 |
| `engine/enginedata/enginedatabase.cpp` | 246 | 43,476 | 156 | 20,024 | 90 | 9 | 16 | 142 |
| `engine/enginedata/eventlist.cpp` | 14 | 3,860 | 1 | 5 | 13 | 0 | 1 | 2 |
| `engine/enginedata/geombuffer.cpp` | 81 | 14,473 | 0 | 0 | 81 | 1 | 9 | 11 |
| `engine/enginedata/listuser.cpp` | 6 | 1,222 | 0 | 0 | 6 | 0 | 1 | 1 |
| `engine/enginedata/locale.cpp` | 12 | 835 | 0 | 0 | 12 | 0 | 3 | 5 |
| `engine/enginedata/savegame.cpp` | 86 | 8,866 | 66 | 4,028 | 20 | 2 | 3 | 63 |
| `engine/eventsbase/action.cpp` | 84 | 11,603 | 7 | 357 | 77 | 0 | 8 | 31 |
| `engine/eventsbase/actorcollision.cpp` | 19 | 3,761 | 3 | 144 | 16 | 2 | 3 | 4 |
| `engine/eventsbase/checkinside.cpp` | 25 | 4,766 | 4 | 216 | 21 | 0 | 2 | 0 |
| `engine/eventsbase/checkside.cpp` | 5 | 739 | 1 | 36 | 4 | 0 | 0 | 0 |
| `engine/eventsbase/checkvisible.cpp` | 46 | 8,730 | 4 | 217 | 42 | 1 | 4 | 28 |
| `engine/eventsbase/cutsequence.cpp` | 216 | 36,933 | 37 | 1,995 | 179 | 7 | 28 | 84 |
| `engine/eventsbase/eventsbase.cpp` | 108 | 16,079 | 22 | 1,194 | 86 | 1 | 11 | 25 |
| `engine/eventsbase/geomsound.cpp` | 11 | 927 | 2 | 108 | 9 | 0 | 1 | 0 |
| `engine/eventsbase/inventory.cpp` | 35 | 6,836 | 5 | 289 | 30 | 0 | 4 | 9 |
| `engine/eventsbase/pointeroptions.cpp` | 8 | 1,168 | 1 | 36 | 7 | 0 | 0 | 0 |
| `engine/eventsbase/rangenotify.cpp` | 27 | 5,458 | 2 | 105 | 25 | 0 | 1 | 10 |
| `engine/eventsbase/relaymessage.cpp` | 22 | 2,056 | 3 | 144 | 19 | 0 | 2 | 13 |
| `engine/eventsbase/selectnotify.cpp` | 9 | 1,151 | 1 | 36 | 8 | 0 | 0 | 6 |
| `engine/eventsbase/sigtecon.cpp` | 16 | 3,794 | 0 | 0 | 16 | 0 | 0 | 14 |
| `engine/eventsbase/soundcontrol.cpp` | 253 | 39,281 | 44 | 2,362 | 209 | 3 | 38 | 99 |
| `engine/eventsbase/stdrouts.cpp` | 75 | 10,065 | 17 | 883 | 58 | 0 | 8 | 23 |
| `engine/eventsbase/viewnotify.cpp` | 37 | 5,276 | 6 | 288 | 31 | 0 | 3 | 11 |
| `engine/eventsbase/windcontrol.cpp` | 25 | 2,328 | 4 | 214 | 21 | 0 | 3 | 14 |
| `engine/eventsbase/zanimsequence.cpp` | 18 | 1,648 | 1 | 36 | 17 | 0 | 3 | 7 |
| `engine/eventsbase/zattachgeomtobone.cpp` | 13 | 1,533 | 2 | 108 | 11 | 0 | 1 | 8 |
| `engine/eventsbase/zgeomparticle.cpp` | 19 | 7,385 | 3 | 144 | 16 | 1 | 1 | 10 |
| `engine/eventsbase/zgeomspawn.cpp` | 13 | 2,463 | 1 | 36 | 12 | 1 | 0 | 8 |
| `engine/eventsbase/zitemspawn.cpp` | 9 | 827 | 2 | 41 | 7 | 0 | 0 | 3 |
| `engine/eventsbase/zmatposanim.cpp` | 13 | 3,037 | 1 | 36 | 12 | 1 | 0 | 8 |
| `engine/eventsbase/zparamanim.cpp` | 14 | 2,203 | 2 | 108 | 12 | 0 | 1 | 7 |
| `engine/eventsbase/zparticleemitter.cpp` | 16 | 2,841 | 3 | 141 | 13 | 0 | 1 | 7 |
| `engine/eventsbase/zshotactivate.cpp` | 18 | 2,713 | 2 | 106 | 16 | 1 | 2 | 8 |
| `engine/eventsbase/zvertanim.cpp` | 17 | 1,888 | 5 | 190 | 12 | 0 | 4 | 6 |
| `engine/geomsbase/baseevent.cpp` | 7 | 1,215 | 7 | 1,215 | 0 | 0 | 0 | 7 |
| `engine/geomsbase/z2dobj.cpp` | 8 | 1,488 | 7 | 1,477 | 1 | 0 | 1 | 6 |
| `engine/geomsbase/zboneparticle.cpp` | 39 | 9,338 | 21 | 2,197 | 18 | 3 | 7 | 22 |
| `engine/geomsbase/zbound.cpp` | 4 | 255 | 3 | 244 | 1 | 0 | 1 | 2 |
| `engine/geomsbase/zcamera.cpp` | 60 | 23,916 | 37 | 5,263 | 23 | 8 | 2 | 43 |
| `engine/geomsbase/zcloth.cpp` | 29 | 11,446 | 11 | 1,805 | 18 | 2 | 1 | 12 |
| `engine/geomsbase/zcubegrid.cpp` | 15 | 4,578 | 6 | 1,721 | 9 | 0 | 0 | 6 |
| `engine/geomsbase/zdebuggeom.cpp` | 5 | 489 | 4 | 376 | 1 | 0 | 0 | 3 |
| `engine/geomsbase/zenvironment.cpp` | 8 | 988 | 7 | 977 | 1 | 0 | 1 | 6 |
| `engine/geomsbase/zgate.cpp` | 22 | 4,583 | 18 | 1,877 | 4 | 1 | 1 | 17 |
| `engine/geomsbase/zgeom.cpp` | 110 | 12,886 | 103 | 12,507 | 7 | 0 | 0 | 104 |
| `engine/geomsbase/zgroup.cpp` | 110 | 17,828 | 53 | 9,729 | 57 | 1 | 7 | 47 |
| `engine/geomsbase/zhelper.cpp` | 12 | 1,491 | 12 | 1,491 | 0 | 0 | 0 | 11 |
| `engine/geomsbase/zinstance.cpp` | 38 | 1,248 | 25 | 1,094 | 13 | 0 | 13 | 12 |
| `engine/geomsbase/zlight.cpp` | 94 | 8,731 | 82 | 8,015 | 12 | 0 | 8 | 63 |
| `engine/geomsbase/zlist.cpp` | 27 | 3,032 | 20 | 2,204 | 7 | 0 | 0 | 18 |
| `engine/geomsbase/zmaterialdescriptor.cpp` | 10 | 830 | 8 | 807 | 2 | 0 | 2 | 6 |
| `engine/geomsbase/zparticle.cpp` | 33 | 7,463 | 22 | 3,559 | 11 | 1 | 1 | 25 |
| `engine/geomsbase/zparticlebox.cpp` | 33 | 12,082 | 17 | 2,705 | 16 | 4 | 0 | 22 |
| `engine/geomsbase/zpathgroup.cpp` | 8 | 1,014 | 6 | 821 | 2 | 0 | 1 | 3 |
| `engine/geomsbase/zpicobj.cpp` | 12 | 1,745 | 10 | 1,572 | 2 | 0 | 1 | 8 |
| `engine/geomsbase/zprimitive.cpp` | 9 | 867 | 9 | 867 | 0 | 0 | 0 | 7 |
| `engine/geomsbase/zprojectmarks.cpp` | 56 | 8,584 | 37 | 3,223 | 19 | 1 | 8 | 33 |
| `engine/geomsbase/zroom.cpp` | 36 | 4,424 | 29 | 3,279 | 7 | 0 | 1 | 30 |
| `engine/geomsbase/zshape.cpp` | 33 | 19,551 | 16 | 4,106 | 17 | 10 | 0 | 22 |
| `engine/geomsbase/zsndobj.cpp` | 35 | 3,320 | 21 | 2,294 | 14 | 0 | 2 | 22 |
| `engine/geomsbase/zstdobj.cpp` | 13 | 672 | 11 | 649 | 2 | 0 | 2 | 8 |
| `engine/geomsbase/ztreegroup.cpp` | 51 | 8,757 | 42 | 5,951 | 9 | 1 | 1 | 44 |
| `engine/geomsextend/allocmany.cpp` | 40 | 3,378 | 22 | 2,123 | 18 | 0 | 6 | 13 |
| `engine/geomsextend/bonesclass.cpp` | 12 | 1,407 | 4 | 116 | 8 | 0 | 1 | 4 |
| `engine/geomsextend/zactionarbiter.cpp` | 45 | 8,697 | 18 | 4,050 | 27 | 0 | 4 | 19 |
| `engine/geomsextend/zactor.cpp` | 100 | 30,707 | 78 | 8,710 | 22 | 10 | 1 | 85 |
| `engine/geomsextend/zconditionlist.cpp` | 74 | 17,071 | 39 | 11,198 | 35 | 1 | 6 | 38 |
| `engine/geomsextend/zctrliklnkobj.cpp` | 11 | 486 | 9 | 463 | 2 | 0 | 2 | 7 |
| `engine/geomsextend/ziklnkobj.cpp` | 87 | 9,774 | 60 | 6,695 | 27 | 0 | 4 | 70 |
| `engine/geomsextend/ziklnkobjactions.cpp` | 30 | 1,290 | 12 | 582 | 18 | 0 | 13 | 5 |
| `engine/geomsextend/zitem.cpp` | 245 | 31,495 | 213 | 21,384 | 32 | 4 | 2 | 204 |
| `engine/geomsextend/zlightoverlay.cpp` | 15 | 2,004 | 9 | 1,441 | 6 | 0 | 1 | 11 |
| `engine/geomsextend/zlnkobj.cpp` | 102 | 17,964 | 84 | 13,285 | 18 | 1 | 2 | 86 |
| `engine/geomsextend/zlnkwhands.cpp` | 84 | 17,878 | 70 | 8,196 | 14 | 5 | 1 | 78 |
| `engine/geomsextend/zlnkwhandsactions.cpp` | 50 | 5,037 | 1 | 3 | 49 | 0 | 4 | 44 |
| `engine/geomsextend/zmovement.cpp` | 75 | 13,978 | 1 | 37 | 74 | 4 | 17 | 55 |
| `engine/geomsextend/zpathfinderblocker.cpp` | 4 | 313 | 1 | 5 | 3 | 0 | 0 | 1 |
| `engine/geomsextend/zplayer.cpp` | 98 | 18,525 | 81 | 8,114 | 17 | 6 | 2 | 90 |
| `engine/geomsextend/zshotobj.cpp` | 22 | 7,271 | 16 | 2,010 | 6 | 2 | 1 | 16 |
| `engine/pathfinder/timeslicing.cpp` | 1 | 28 | 0 | 0 | 1 | 0 | 0 | 1 |
| `engine/pathfinder/timeslicing.h` | 77 | 24,960 | 10 | 2,129 | 67 | 7 | 2 | 8 |
| `engine/pathfinder/zpathfinder3.cpp` | 33 | 6,386 | 9 | 730 | 24 | 2 | 3 | 18 |
| `engine/scriptinterfaces/actor_if.cpp` | 12 | 2,260 | 0 | 0 | 12 | 0 | 1 | 2 |
| `engine/scriptinterfaces/conditionlist_if.cpp` | 14 | 2,547 | 0 | 0 | 14 | 0 | 1 | 2 |
| `engine/scriptinterfaces/dialog_if.cpp` | 25 | 6,381 | 0 | 0 | 25 | 2 | 4 | 7 |
| `engine/scriptinterfaces/engine_if.cpp` | 17 | 1,831 | 0 | 0 | 17 | 0 | 2 | 2 |
| `engine/scriptinterfaces/item_if.cpp` | 21 | 3,712 | 0 | 0 | 21 | 0 | 2 | 3 |
| `engine/scriptinterfaces/list_if.cpp` | 12 | 1,394 | 0 | 0 | 12 | 0 | 2 | 2 |
| `engine/scriptinterfaces/scene_if.cpp` | 30 | 5,419 | 0 | 0 | 30 | 0 | 2 | 3 |
| `engine/scriptinterfaces/scriptfactory.cpp` | 29 | 6,119 | 0 | 0 | 29 | 0 | 2 | 2 |
| `engine/scriptinterfaces/sound_if.cpp` | 16 | 2,636 | 0 | 0 | 16 | 0 | 2 | 2 |
| `engine/scriptinterfaces/tracklink_if.cpp` | 15 | 1,845 | 0 | 0 | 15 | 0 | 1 | 2 |
| `engine/scriptinterfaces/zgeom_if.cpp` | 19 | 4,329 | 0 | 0 | 19 | 1 | 1 | 2 |
| `engine/sdl_engine/glacier/glacierhost.cpp` | 38 | 6,576 | 0 | 0 | 38 | 0 | 4 | 1 |
| `engine/sdl_engine/glacier/scriptdll.cpp` | 81 | 7,033 | 1 | 5 | 80 | 0 | 23 | 5 |
| `engine/sdl_engine/opaquetype_string.cpp` | 29 | 4,331 | 0 | 0 | 29 | 0 | 1 | 1 |
| `engine/sdl_engine/opaquetype_usertype.cpp` | 71 | 11,017 | 0 | 0 | 71 | 0 | 10 | 1 |
| `engine/sdl_engine/runtime_signature.cpp` | 53 | 7,487 | 1 | 3 | 52 | 1 | 17 | 1 |
| `engine/sdl_engine/scriptengine.cpp` | 111 | 14,631 | 0 | 0 | 111 | 1 | 27 | 8 |
| `engine/sdl_engine/scriptvm.cpp` | 59 | 6,777 | 0 | 0 | 59 | 0 | 11 | 2 |
| `engine/sdl_shared/hostinterface.cpp` | 15 | 2,065 | 0 | 0 | 15 | 0 | 2 | 1 |
| `engine/sdl_shared/opaquetype.cpp` | 32 | 3,521 | 0 | 0 | 32 | 0 | 6 | 5 |
| `engine/sdl_shared/serialize.cpp` | 1 | 28 | 0 | 0 | 1 | 0 | 0 | 1 |
| `engine/sdl_shared/vm_image_info.cpp` | 28 | 7,458 | 0 | 0 | 28 | 2 | 3 | 1 |
| `engine/shared/moveutils/movealongpath.cpp` | 68 | 5,538 | 0 | 0 | 68 | 0 | 5 | 9 |
| `engine/shared/vehicles/car.cpp` | 41 | 9,870 | 23 | 3,813 | 18 | 2 | 3 | 28 |
| `engine/shared/vehicles/car_if.cpp` | 10 | 1,341 | 0 | 0 | 10 | 0 | 1 | 2 |
| `engine/shared/vehicles/moveonspline.cpp` | 45 | 6,204 | 40 | 5,504 | 5 | 0 | 1 | 41 |
| `engine/shared/vehicles/moveonspline_if.cpp` | 11 | 1,619 | 0 | 0 | 11 | 0 | 1 | 2 |
| `engine/shared/vehicles/undercarriagecar.cpp` | 28 | 6,229 | 1 | 40 | 27 | 0 | 3 | 3 |
| `engine/shared/vehicles/vehicle.cpp` | 56 | 6,762 | 12 | 1,372 | 44 | 0 | 6 | 19 |
| `engine/shared/vehicles/vehicle_if.cpp` | 3 | 209 | 0 | 0 | 3 | 0 | 0 | 2 |
| `engine/startup/_ps2/startup.cpp` | 14 | 3,481 | 0 | 0 | 14 | 0 | 2 | 1 |
| `engine/system/_ps2/sysinterfaceps2.cpp` | 15 | 2,742 | 0 | 0 | 15 | 0 | 0 | 1 |
| `engine/system/_ps2/sysmemps2new.cpp` | 57 | 5,554 | 0 | 0 | 57 | 0 | 11 | 1 |
| `engine/system/_wintel/sysinterfacewintel.cpp` | 23 | 3,886 | 2 | 661 | 21 | 0 | 0 | 3 |
| `engine/system/actions.cpp` | 151 | 21,946 | 0 | 0 | 151 | 1 | 17 | 57 |
| `engine/system/cconfiguration.cpp` | 16 | 3,618 | 0 | 0 | 16 | 2 | 2 | 2 |
| `engine/system/configreader.cpp` | 35 | 8,722 | 2 | 2 | 33 | 1 | 2 | 7 |
| `engine/system/sysfile.cpp` | 11 | 1,305 | 1 | 5 | 10 | 0 | 3 | 2 |
| `engine/system/sysinput.cpp` | 14 | 697 | 0 | 0 | 14 | 0 | 3 | 1 |
| `engine/system/sysinputhaptics.cpp` | 93 | 11,814 | 0 | 0 | 93 | 1 | 19 | 1 |
| `engine/system/sysinterface.cpp` | 39 | 6,597 | 1 | 25 | 38 | 2 | 2 | 12 |
| `engine/zstdlib/ccom.cpp` | 53 | 5,600 | 0 | 0 | 53 | 0 | 2 | 8 |
| `engine/zstdlib/dblk.cpp` | 19 | 4,038 | 0 | 0 | 19 | 0 | 4 | 12 |
| `engine/zstdlib/dbread.cpp` | 26 | 3,290 | 0 | 0 | 26 | 0 | 3 | 6 |
| `engine/zstdlib/extpolymath.cpp` | 13 | 5,569 | 0 | 0 | 13 | 1 | 0 | 5 |
| `engine/zstdlib/iozip.cpp` | 126 | 21,838 | 0 | 0 | 126 | 2 | 17 | 4 |
| `engine/zstdlib/octree2.cpp` | 10 | 710 | 0 | 0 | 10 | 0 | 3 | 1 |
| `engine/zstdlib/octreecompiled.cpp` | 12 | 2,949 | 5 | 661 | 7 | 0 | 0 | 1 |
| `engine/zstdlib/quadtree.cpp` | 22 | 4,461 | 0 | 0 | 22 | 1 | 3 | 7 |
| `engine/zstdlib/reftab.cpp` | 122 | 11,631 | 48 | 3,369 | 74 | 1 | 5 | 65 |
| `engine/zstdlib/zanimfile.cpp` | 35 | 6,672 | 0 | 0 | 35 | 1 | 4 | 2 |
| `engine/zstdlib/zbasegeom.cpp` | 94 | 19,715 | 0 | 0 | 94 | 2 | 6 | 43 |
| `engine/zstdlib/zmath.cpp` | 54 | 16,126 | 0 | 0 | 54 | 4 | 4 | 25 |
| `engine/zstdlib/zrunmatposanim.cpp` | 45 | 9,691 | 1 | 12 | 44 | 2 | 2 | 1 |
| `engine/zstdlib/zstring.cpp` | 57 | 6,775 | 0 | 0 | 57 | 0 | 7 | 4 |
| `engine/zwindows/interface.cpp` | 75 | 12,898 | 61 | 9,956 | 14 | 1 | 3 | 57 |
| `engine/zwindows/wingfx.cpp` | 12 | 2,020 | 11 | 2,009 | 1 | 0 | 1 | 9 |
| `engine/zwindows/winsys.cpp` | 51 | 7,939 | 39 | 6,335 | 12 | 0 | 3 | 43 |
| `engine/zwindows/zbutton.cpp` | 15 | 973 | 15 | 973 | 0 | 0 | 0 | 13 |
| `engine/zwindows/zcontrol.cpp` | 47 | 4,835 | 45 | 4,741 | 2 | 0 | 1 | 38 |
| `engine/zwindows/zfont.cpp` | 4 | 125 | 3 | 113 | 1 | 0 | 1 | 1 |
| `engine/zwindows/zlineobj.cpp` | 13 | 1,533 | 12 | 1,440 | 1 | 0 | 0 | 11 |
| `engine/zwindows/zpanel.cpp` | 18 | 2,601 | 15 | 1,147 | 3 | 1 | 2 | 12 |
| `engine/zwindows/zscrollarea.cpp` | 49 | 5,373 | 32 | 3,385 | 17 | 0 | 3 | 30 |
| `engine/zwindows/zslider.cpp` | 20 | 2,624 | 18 | 2,437 | 2 | 0 | 0 | 19 |
| `engine/zwindows/zttfont.cpp` | 18 | 964 | 15 | 853 | 3 | 0 | 2 | 9 |
| `engine/zwindows/zwindow.cpp` | 11 | 856 | 10 | 845 | 1 | 0 | 1 | 8 |
| `engine/zwindows/zwindowspack.cpp` | 2 | 536 | 0 | 0 | 2 | 0 | 0 | 1 |
| `engine/zwindows/zwinpic.cpp` | 5 | 565 | 4 | 516 | 1 | 0 | 0 | 4 |
| `hitman2/_hm2_interfaces/boid_if.cpp` | 21 | 3,153 | 0 | 0 | 21 | 0 | 3 | 3 |
| `hitman2/_hm2_interfaces/guardarbiter_if.cpp` | 13 | 1,436 | 0 | 0 | 13 | 0 | 4 | 2 |
| `hitman2/_hm2_interfaces/gui_if.cpp` | 9 | 1,622 | 0 | 0 | 9 | 0 | 1 | 2 |
| `hitman2/_hm2_interfaces/hm2_event_translators.cpp` | 19 | 6,185 | 0 | 0 | 19 | 1 | 0 | 2 |
| `hitman2/_hm2_interfaces/hm2scriptfactory.cpp` | 11 | 12,516 | 0 | 0 | 11 | 1 | 2 | 1 |
| `hitman2/_hm2_interfaces/levelcontrol_if.cpp` | 19 | 4,984 | 0 | 0 | 19 | 2 | 1 | 5 |
| `hitman2/_hm2_interfaces/tracklnk_hm2_if.cpp` | 31 | 12,662 | 0 | 0 | 31 | 2 | 0 | 4 |
| `hitman2/background/button.cpp` | 9 | 1,422 | 1 | 36 | 8 | 0 | 0 | 1 |
| `hitman2/background/clothbundle.cpp` | 35 | 3,829 | 7 | 443 | 28 | 0 | 6 | 14 |
| `hitman2/background/doors.cpp` | 88 | 20,204 | 3 | 108 | 85 | 3 | 13 | 23 |
| `hitman2/background/elevator.cpp` | 66 | 10,780 | 9 | 466 | 57 | 0 | 7 | 25 |
| `hitman2/background/geometrytoggle.cpp` | 17 | 1,086 | 4 | 249 | 13 | 0 | 3 | 7 |
| `hitman2/background/hm2events.cpp` | 33 | 3,443 | 6 | 321 | 27 | 0 | 3 | 13 |
| `hitman2/background/hm2lights.cpp` | 31 | 2,811 | 3 | 108 | 28 | 0 | 1 | 3 |
| `hitman2/background/hm2weaponsallowed.cpp` | 9 | 794 | 1 | 36 | 8 | 0 | 0 | 5 |
| `hitman2/background/keypressrelay.cpp` | 7 | 536 | 1 | 36 | 6 | 0 | 3 | 3 |
| `hitman2/background/penetrate.cpp` | 14 | 1,220 | 4 | 202 | 10 | 0 | 1 | 5 |
| `hitman2/background/projectilehit.cpp` | 16 | 1,948 | 3 | 144 | 13 | 0 | 1 | 0 |
| `hitman2/background/sniper.cpp` | 30 | 2,759 | 5 | 257 | 25 | 0 | 2 | 1 |
| `hitman2/camera/blankscreencamera.cpp` | 11 | 1,614 | 1 | 36 | 10 | 0 | 2 | 7 |
| `hitman2/camera/hm2basecamera.cpp` | 26 | 6,209 | 0 | 0 | 26 | 1 | 0 | 16 |
| `hitman2/camera/hm2binocularcam.cpp` | 14 | 2,067 | 7 | 1,382 | 7 | 0 | 0 | 10 |
| `hitman2/camera/hm2camera1stp.cpp` | 24 | 4,000 | 1 | 36 | 23 | 0 | 0 | 20 |
| `hitman2/camera/hm2cameraclass.cpp` | 9 | 825 | 8 | 814 | 1 | 0 | 1 | 7 |
| `hitman2/camera/hm2lookaroundcam.cpp` | 27 | 5,414 | 1 | 36 | 26 | 0 | 1 | 16 |
| `hitman2/camera/hm2nightvisioncamera.cpp` | 11 | 1,339 | 9 | 1,233 | 2 | 0 | 1 | 8 |
| `hitman2/camera/hm2overlaycamera.cpp` | 5 | 934 | 4 | 317 | 1 | 0 | 0 | 4 |
| `hitman2/camera/hm2scopecamera.cpp` | 36 | 14,562 | 1 | 36 | 35 | 3 | 0 | 16 |
| `hitman2/camera/hm2snipercam.cpp` | 12 | 3,069 | 5 | 1,040 | 7 | 1 | 0 | 10 |
| `hitman2/camera/hm2sniperscope.cpp` | 16 | 653 | 1 | 73 | 15 | 0 | 9 | 2 |
| `hitman2/camera/hm2stickcam.cpp` | 24 | 4,032 | 3 | 480 | 21 | 0 | 1 | 18 |
| `hitman2/characters/boid.cpp` | 42 | 14,001 | 23 | 3,950 | 19 | 4 | 1 | 38 |
| `hitman2/characters/c0_1.cpp` | 14 | 2,647 | 1 | 36 | 13 | 0 | 0 | 8 |
| `hitman2/characters/c0_2.cpp` | 12 | 2,021 | 1 | 36 | 11 | 0 | 1 | 5 |
| `hitman2/characters/c1_1.cpp` | 16 | 2,183 | 2 | 111 | 14 | 0 | 1 | 11 |
| `hitman2/characters/c2_1.cpp` | 13 | 1,235 | 1 | 36 | 12 | 0 | 0 | 3 |
| `hitman2/characters/c2_2.cpp` | 7 | 474 | 2 | 111 | 5 | 0 | 1 | 2 |
| `hitman2/characters/c2_3.cpp` | 14 | 1,280 | 1 | 36 | 13 | 0 | 1 | 10 |
| `hitman2/characters/c2_3phonemobile.cpp` | 9 | 831 | 2 | 111 | 7 | 0 | 1 | 1 |
| `hitman2/characters/c2_4.cpp` | 10 | 774 | 1 | 36 | 9 | 0 | 1 | 4 |
| `hitman2/characters/c3_1.cpp` | 5 | 387 | 1 | 36 | 4 | 0 | 0 | 1 |
| `hitman2/characters/c3_2a.cpp` | 9 | 613 | 2 | 111 | 7 | 0 | 2 | 1 |
| `hitman2/characters/c3_2b.cpp` | 15 | 1,197 | 3 | 141 | 12 | 0 | 1 | 6 |
| `hitman2/characters/c3_3.cpp` | 12 | 1,676 | 1 | 36 | 11 | 0 | 0 | 1 |
| `hitman2/characters/c3_3laserdoor.cpp` | 14 | 2,334 | 1 | 36 | 13 | 0 | 0 | 0 |
| `hitman2/characters/c4_1.cpp` | 5 | 387 | 1 | 36 | 4 | 0 | 0 | 2 |
| `hitman2/characters/c4_1laundrychute.cpp` | 9 | 2,384 | 1 | 36 | 8 | 0 | 0 | 1 |
| `hitman2/characters/c4_1metaldetector.cpp` | 9 | 1,362 | 1 | 36 | 8 | 0 | 0 | 4 |
| `hitman2/characters/c4_2.cpp` | 7 | 754 | 1 | 36 | 6 | 0 | 0 | 2 |
| `hitman2/characters/c4_3.cpp` | 6 | 509 | 1 | 36 | 5 | 0 | 0 | 3 |
| `hitman2/characters/c5_1.cpp` | 5 | 387 | 1 | 36 | 4 | 0 | 0 | 1 |
| `hitman2/characters/c5_2.cpp` | 7 | 634 | 1 | 36 | 6 | 0 | 0 | 4 |
| `hitman2/characters/c5_2jeepengine.cpp` | 9 | 906 | 1 | 36 | 8 | 0 | 0 | 0 |
| `hitman2/characters/c5_3.cpp` | 7 | 634 | 1 | 36 | 6 | 0 | 0 | 4 |
| `hitman2/characters/c6_1.cpp` | 7 | 474 | 2 | 111 | 5 | 0 | 1 | 2 |
| `hitman2/characters/c6_2.cpp` | 11 | 977 | 1 | 36 | 10 | 0 | 0 | 6 |
| `hitman2/characters/c6_3.cpp` | 19 | 2,358 | 1 | 36 | 18 | 0 | 0 | 15 |
| `hitman2/characters/c7_1.cpp` | 8 | 753 | 1 | 36 | 7 | 0 | 0 | 4 |
| `hitman2/characters/c7_1sniperaim.cpp` | 12 | 2,196 | 1 | 36 | 11 | 0 | 0 | 8 |
| `hitman2/characters/c8_1.cpp` | 11 | 975 | 1 | 36 | 10 | 0 | 0 | 7 |
| `hitman2/characters/disablefrmupdbox.cpp` | 11 | 1,626 | 1 | 36 | 10 | 0 | 0 | 6 |
| `hitman2/characters/fuzzystate.cpp` | 16 | 1,461 | 5 | 191 | 11 | 0 | 6 | 3 |
| `hitman2/characters/hm2weapons.cpp` | 45 | 7,018 | 30 | 3,585 | 15 | 1 | 7 | 28 |
| `hitman2/characters/levelcontrol.cpp` | 56 | 12,232 | 1 | 36 | 55 | 0 | 6 | 44 |
| `hitman2/characters/rubberduck.cpp` | 9 | 1,324 | 1 | 36 | 8 | 0 | 0 | 6 |
| `hitman2/characters/tracklnk_hm2.cpp` | 76 | 15,198 | 63 | 13,172 | 13 | 0 | 1 | 65 |
| `hitman2/characters/trespassbox.cpp` | 9 | 943 | 6 | 454 | 3 | 0 | 0 | 6 |
| `hitman2/characters/waypointfollow.cpp` | 24 | 4,255 | 6 | 221 | 18 | 0 | 5 | 6 |
| `hitman2/characters/waypointrouts.cpp` | 62 | 7,527 | 50 | 5,565 | 12 | 1 | 7 | 41 |
| `hitman2/characters/zhitman2.cpp` | 178 | 68,068 | 51 | 9,954 | 127 | 16 | 4 | 123 |
| `hitman2/characters/zhitman2actions.cpp` | 167 | 24,370 | 1 | 4 | 166 | 0 | 8 | 102 |
| `hitman2/characters/zhitman2autoaim.cpp` | 9 | 1,398 | 0 | 0 | 9 | 0 | 1 | 2 |
| `hitman2/characters/zhitman2controls.cpp` | 16 | 2,594 | 0 | 0 | 16 | 0 | 3 | 1 |
| `hitman2/characters/zhitman2movements.cpp` | 73 | 17,639 | 0 | 0 | 73 | 5 | 14 | 52 |
| `hitman2/characters/zhitman2visible.cpp` | 10 | 1,232 | 1 | 36 | 9 | 0 | 0 | 0 |
| `hitman2/gui/briefingmenu.cpp` | 35 | 12,060 | 1 | 36 | 34 | 4 | 2 | 19 |
| `hitman2/gui/gfxhandler_hitman2.cpp` | 58 | 3,730 | 45 | 2,468 | 13 | 0 | 4 | 37 |
| `hitman2/gui/guimain.cpp` | 75 | 33,819 | 3 | 147 | 72 | 8 | 4 | 28 |
| `hitman2/gui/infodisplay.cpp` | 19 | 3,458 | 2 | 73 | 17 | 0 | 2 | 3 |
| `hitman2/gui/ingamemap.cpp` | 70 | 17,510 | 12 | 835 | 58 | 3 | 10 | 26 |
| `hitman2/gui/ingamemenu.cpp` | 50 | 9,018 | 4 | 183 | 46 | 1 | 3 | 31 |
| `hitman2/gui/invdetails.cpp` | 21 | 7,351 | 2 | 152 | 19 | 2 | 3 | 10 |
| `hitman2/gui/inventorymenu.cpp` | 35 | 11,731 | 4 | 309 | 31 | 2 | 3 | 21 |
| `hitman2/gui/levelmenu.cpp` | 10 | 2,989 | 1 | 36 | 9 | 1 | 0 | 7 |
| `hitman2/gui/mainmenu.cpp` | 92 | 12,021 | 19 | 1,137 | 73 | 1 | 14 | 30 |
| `hitman2/gui/optionsmenu.cpp` | 83 | 9,906 | 10 | 434 | 73 | 0 | 4 | 32 |
| `hitman2/gui/saveinv.cpp` | 69 | 14,185 | 4 | 300 | 65 | 2 | 23 | 26 |
| `hitman2/gui/saveloadmenups2.cpp` | 58 | 8,872 | 6 | 255 | 52 | 0 | 6 | 6 |
| `hitman2/gui/savemenu.cpp` | 3 | 383 | 0 | 0 | 3 | 0 | 0 | 0 |
| `hitman2/gui/selectlist.cpp` | 24 | 8,859 | 1 | 36 | 23 | 2 | 1 | 17 |
| `hitman2/gui/selectlistdraw.cpp` | 39 | 6,832 | 4 | 263 | 35 | 1 | 6 | 27 |
| `hitman2/gui/statisticsscreen.cpp` | 48 | 10,691 | 3 | 108 | 45 | 2 | 1 | 24 |
| `hitman2/gui/stressmeter.cpp` | 19 | 2,856 | 1 | 36 | 18 | 0 | 2 | 13 |
| `hitman2/gui/weaponammo.cpp` | 25 | 4,408 | 1 | 36 | 24 | 0 | 4 | 20 |
| `hitman2/gui/zonscreendisplay.cpp` | 53 | 10,241 | 9 | 1,177 | 44 | 2 | 12 | 18 |
| `inline:baseevent.h` | 4 | 295 | 2 | 164 | 2 | 0 | 0 | 4 |
| `inline:classinfo.h` | 152 | 9,225 | 74 | 4,774 | 78 | 0 | 53 | 40 |
| `inline:hm2weapons.h` | 1 | 6 | 1 | 6 | 0 | 0 | 0 | 1 |
| `inline:interface.h` | 6 | 146 | 5 | 134 | 1 | 0 | 1 | 3 |
| `inline:particle.h` | 8 | 140 | 7 | 57 | 1 | 0 | 0 | 1 |
| `inline:scriptdll.h` | 7 | 876 | 0 | 0 | 7 | 0 | 2 | 1 |
| `inline:sysmemnew.h` | 149 | 15,212 | 47 | 3,149 | 102 | 0 | 46 | 44 |
| `inline:winevents.h` | 30 | 2,157 | 8 | 602 | 22 | 0 | 11 | 8 |
| `inline:winsys.h` | 5 | 127 | 4 | 115 | 1 | 0 | 1 | 2 |
| `inline:zbutton.h` | 2 | 26 | 2 | 26 | 0 | 0 | 0 | 2 |
| `inline:zcontrol.h` | 5 | 82 | 4 | 70 | 1 | 0 | 1 | 3 |
| `inline:zgate.h` | 4 | 22 | 4 | 22 | 0 | 0 | 0 | 4 |
| `inline:zgeom.h` | 6 | 159 | 4 | 136 | 2 | 0 | 2 | 1 |
| `inline:zlight.h` | 6 | 113 | 6 | 113 | 0 | 0 | 0 | 6 |
| `inline:zlineobj.h` | 1 | 7 | 1 | 7 | 0 | 0 | 0 | 1 |
| `inline:zslider.h` | 1 | 53 | 1 | 53 | 0 | 0 | 0 | 1 |
| `inline:zstl_stl_algobase.h` | 5 | 107 | 3 | 83 | 2 | 0 | 2 | 2 |
| `inline:zstl_stl_alloc.h` | 15 | 885 | 7 | 495 | 8 | 0 | 7 | 7 |
| `inline:zstl_stl_uninitialized.h` | 2 | 84 | 1 | 72 | 1 | 0 | 1 | 1 |
| `inline:zwindow.h` | 2 | 54 | 2 | 54 | 0 | 0 | 0 | 2 |
| `src/newlib/libm/math/wf_pow.c` | 4 | 448 | 1 | 69 | 3 | 0 | 1 | 1 |
