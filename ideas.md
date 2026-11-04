# Ideas

Things Geb's Animals could do later. Delete an entry when it ships or is rejected.

## Sea lions on the coast

**Now:** every animal has its own event and territory (since 2026-11-04,
`scripts/3_game/FileGenerators/geb_GebsAnimalsFiles.c`), each on the zone file of the vanilla animal it moves like. The
sea lions run on the cow's AI, so theirs (`AnimalGebSeaLion`, territory `GebSeaLion`) uses `cattle_territories`: they
live inland in pastures, by the cattle's water zones.

**Better:** a California sea lion belongs on the coast, a bull and a few cows on beaches and rocks. No vanilla zone file
follows the shore, so this needs either
- a zone file of their own per map (`env/gebsanimals_sealion_territories.xml` with Graze/Rest/Water zones on beaches,
  loaded by a `<file path>` line in `cfgenvironment.xml` and named in their territory's `usable`), which only covers
  the maps it's made for; or
- a scripted spawner like the crabs' (`geb_CrabSpawner`: beach points near players), with its own settings in
  `gebsanimals-settings.json`, which works on any map; the sea lions would then drop their event and territory.

## Zones of their own

The other animals borrow vanilla's zones too: the giraffes, camels, kangaroos and gazelles graze where the red deer do,
the elephants, bison and water buffalo where the cattle do, the polar bear where the brown bear does. Zone files of
their own (open plains for the grazers, the north for the polar bear) would place them better, per map.
