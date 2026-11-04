# Wolf animation test

The first test of our own animations in DayZ. It worked in game on 2026-10-24.

`geb_AnimTest_Wolf_Direct` is a white wolf on the vanilla wolf skeleton and AI graph. When it stands still,
it plays our own clip instead of the vanilla idle: head raised about 55°, jaw open, tail wagging fast.
Our own script wrote the clip straight into DayZ's `.anm` format. Workbench wasn't used.

The five standing idles are swapped: `stand_tracking_idle_1/2/3`, `stand_nervous` and
`stand_siege_InPlace_1`. Walking, running, attacking, hits and deaths stay vanilla.

**This is a test only. Delete `data/fauna/animtest` before releasing gebsanimals.**

## Files

- `config.cpp`: the test wolf. It copies the vanilla `enfanimsys` block and points it at its own
  instance file.
- `anims/geb_wolftest_direct.asi`: a copy of the vanilla `Wolf_AnimInstance.asi`. Only the five idle lines
  are changed.
- `anims/geb_wolf_howl_direct.anm`: the test clip.

`gebsanimals/tools/animtest` holds:
- `make_wolf_test.py`: the generator that writes both files.
- `enfanim.py`: the `.anm` reader and writer.
- `compare_anm.py`: compares two clips.
- `fbx_info.py`: an FBX inspector.
- `wolf_test.blend`: the armature with the vanilla idle and the test clip.

## Pack and test

1. Compile gebsanimals as usual. Addon Builder's **List of files to copy directly** must include
   `*.asi;*.anm`, which yours already does. This README isn't packed, because `*.md` is excluded.
2. In COT's object spawner, spawn `geb_AnimTest_Wolf_Direct` 30–50 m away. Spawn a vanilla
   `Animal_CanisLupus_Grey` next to it to compare.
3. Whenever the white wolf stands still, its head points well up, its jaw hangs open and its tail wags
   about twice a second. Everything else is the normal wolf.
