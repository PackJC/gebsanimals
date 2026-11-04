modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();

		// Economy files for server owners, written to $profile:Gebs/mpmissions/ (skipped when already current)
		geb_GebsAnimalsFiles files = new geb_GebsAnimalsFiles();
		files.GenerateAll();

		// The animals the mod spawns by itself. Each can be switched off or given its numbers in
		// $profile:Gebs/gebsanimals-settings.json (scripts/3_game/FileGenerators/geb_GebsAnimalsSettings.c)

		// Mallards on the ponds and rivers near players (scripts/4_world/entities/geb_Mallard.c)
		geb_MallardSpawner.Start();

		// Humpback whales offshore near players, now and then one stranded (scripts/4_world/entities/geb_Whale.c)
		geb_WhaleSpawner.Start();

		// Crabs on the beaches near players (scripts/4_world/entities/geb_Crab.c)
		geb_CrabSpawner.Start();
	}
};
