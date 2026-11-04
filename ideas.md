# Ideas

Things Geb's Animals could do later. Delete an entry when it ships or is rejected.

## Own spawns for the animals

**Now:** no animal has a spawn of its own. `scripts/3_game/FileGenerators/geb_GebsAnimalsFiles.c` writes
`gebsanimals-events-children.xml`, which server owners merge by hand into `db/events.xml`: each animal becomes a
`<child>` of the vanilla event of the animal whose AI it uses.

| Vanilla event | Geb animals in it |
|---|---|
| AnimalBear | black bear, polar bear, panda, chimp |
| AnimalDeer | camel, giraffe |
| AnimalCow | elephant bull and cow, bison, sea lion bull and cow, both water buffalo, bulls and cows |
| AnimalWolf | cheetah |
| AmbientHen | both turkeys, peacock, penguin |
| AmbientHare | rabbit |
| AmbientFox | raccoon |

**The problem:** in the herd events a `<child>` line is how many of that animal go into every group (a vanilla deer
herd is 1 stag + 1-3 hinds). Ours are 0-1 each, so the animals spawn inside the vanilla groups: a chimp, a polar
bear and a panda alongside a brown bear, giraffes and camels in red deer herds, the elephant and the bison in a cow
herd (each taking a cow's place in its 2-3 count; a herd of bison, cows and calves, would suit the bison far
better), the cheetah in a wolf pack. The group's behaviour also comes from the vanilla
territory's (`BlissBearGroupBeh` for the bear), so the chimp's own group template `geb_ChimpGroupBeh` in
`data/config.cpp` isn't used.

**Who needs it most (the 2026-10-25 rebuilds):**
- **Cheetah:** its own AI (`geb_Cheetah`: shy of people, charges only close in) only works in a group of its own. Inside
  a wolf pack it follows the pack's group template, which hunts people. Its builder recommends an event of 1-2 cheetahs
  (a lone female or a male pair), a handful per map, on the wolf territories.
- **Camel:** its own group day (`geb_CamelGroupBeh`: couched at night and through the midday heat) only runs in a camel
  group; mixed into a red deer herd it isn't clear which group template applies. Recommended: an AnimalCamel event of
  2-5 on the red deer territories.
- **Sea lions** (added 2026-10-25): they run on the cow's AI, so they spawn with the cattle, inland in pastures. A
  California sea lion belongs on the coast: an `AnimalSeaLion` event of 2-8 (mostly cows, a bull or two) on a
  coastal territory would put them on beaches and rocks. No vanilla zone file follows the shore, so this one
  needs its own zones (or a scripted spawner like the mallards', on beach points near players).
- The bears' own AIs and the turkeys', peacock's and raccoon's are per animal and work in the vanilla groups; their
  vanilla group's day still applies.

**The fix:** the CE pairs an `Animal<Name>` event with the `<Name>` territory in `cfgenvironment.xml` (Sakhal's
`AnimalReindeer` and `Reindeer`). So each animal can have its own pair, for example:

- `events.xml`: an `AnimalGebChimp` event with its own nominal, group size and children (one type, or male/female).
- `cfgenvironment.xml`: `<territory type="Herd" name="GebChimp" behavior="geb_ChimpGroupBeh">` reusing an existing
  zone file (`<file usable="bear_territories"/>`, or the wild boar's, deer's ...), so it works on any map with no
  new zone files.

The generator would write the events (a mod's own event names are safe in its own events file, registered through
`gebsanimals-cfgeconomycore.xml`) and a `gebsanimals-cfgenvironment-territories.xml` with the `<territory>` lines
for owners to merge by hand: one more hand merge than now. Update the README, STEAM_DESCRIPTION, docs/index.html
and the changelog with it.

**Check first:** the ambient events (AmbientHen, AmbientHare, AmbientFox) may not spawn from `events.xml` children at
all: their territories in `cfgenvironment.xml` list the classes to spawn as `<agent><spawn configName=...>` lines.
If that's what decides it, the turkeys, peacock, penguin, rabbit and raccoon need `<spawn>` lines there (or their own
ambient territories) to appear.
