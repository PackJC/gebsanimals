// Writes Geb's Animals' Central Economy files into $profile:Gebs/mpmissions/ on server start, next to Gebsfish's.
// Each file's second line is "<!-- Version: x -->", the mod version (constants.c). As in Gebsfish, a file is rewritten
// only when it is missing or that version differs, so admin edits survive restarts until the version changes; bump
// VERSION_GEBSANIMALS whenever this generator's output changes.
//
// Every animal spawns on its own, in groups of its kind, not inside vanilla's herds (GetSpawns): an event of its own in
// gebsanimals-events.xml, which cfgeconomycore.xml registers with gebsanimals-types.xml (the <ce> block in
// gebsanimals-cfgeconomycore.xml), and a territory of its own, which owners paste into cfgenvironment.xml
// (gebsanimals-cfgenvironment.xml), the event's name listed in cfgeventspawns.xml as the maps list their own animals'
// (gebsanimals-cfgeventspawns.xml). The CE pairs a herd's event Animal<Name> with the territory <Name>, and an ambient
// event with the territory of the same name: vanilla's AnimalDeer and Deer, Nasdara's AnimalMouflon and Mouflon,
// AmbientHen and AmbientHen. Each territory reuses the zone file of the vanilla animal it moves like (the cattle's, the
// red deer's ...), so it works on any map that has that file, and names the animal's own group behaviour.
// The mallards, the humpback whale and the crabs are the exceptions: geb_MallardSpawner (scripts/4_world/entities/
// geb_Mallard.c) puts the ducks on ponds and rivers near players, geb_WhaleSpawner (geb_Whale.c) puts whales in the sea
// off them, now and then one stranded on a beach, and geb_CrabSpawner (geb_Crab.c) puts crabs on the beaches near them,
// so they have types entries (nominal 0) but no events. Their switches and numbers are the server's settings instead,
// in $profile:Gebs/gebsanimals-settings.json (geb_GebsAnimalsSettings.c).

// One <child> of an event: how many of a class go into each group.
class geb_GebsAnimalsChild
{
	string AnimalClass;
	int Min;
	int Max;

	void geb_GebsAnimalsChild(string childType, int min, int max)
	{
		AnimalClass = childType;
		Min = min;
		Max = max;
	}
}

// One animal's own spawn: its event, its territory, and the vanilla event whose settings it copies.
class geb_GebsAnimalsSpawn
{
	string Name;			// the territory: "GebBison" (a herd, event AnimalGebBison) or "AmbientGebTurkey" (ambient, the same name)
	string Title;			// for the comments
	string Like;			// the vanilla event it copies: AnimalBear, AnimalDeer, AnimalCow, AnimalWolf, AmbientHen, AmbientHare, AmbientFox
	string Usable;			// the vanilla zone file it lives in: "cattle_territories"
	string Behaviour;		// its group's day: vanilla's or its own
	int Nominal;			// herds: how many groups on the map
	int Min;				// herds: animals in a group
	int Max;				// herds: animals in a group; ambient: the most on the map at once
	ref array<ref geb_GebsAnimalsChild> Children = new array<ref geb_GebsAnimalsChild>();
	string Male;			// ambient: the classes its territory spawns, by agent type
	string Female;
	int FemaleChance = 1;

	bool IsAmbient()
	{
		return Like.IndexOf("Ambient") == 0;
	}

	string EventName()
	{
		if ( IsAmbient() )
			return Name;
		return "Animal" + Name;
	}

	geb_GebsAnimalsSpawn Add(string childType, int min, int max)
	{
		Children.Insert(new geb_GebsAnimalsChild(childType, min, max));
		return this;
	}
}

class geb_GebsAnimalsFiles
{
	protected const string DIRECTORY_PATH = "$profile:Gebs/mpmissions/";
	protected const string VERSION_PREFIX = "<!-- Version: ";
	protected const string LOG_PREFIX = "[GebsAnimals] ";

	protected ref array<ref geb_GebsAnimalsSpawn> m_Spawns;

	void GenerateAll()
	{
		if ( !GetGame() || !GetGame().IsServer() )
			return;

		MakeDirectory("$profile:Gebs");
		MakeDirectory(DIRECTORY_PATH);

		WriteTypes();
		WriteEvents();
		WriteEnvironment();
		WriteEventSpawns();
		WriteEconomyCore();
		RemoveOldFiles();
	}

	// 2.0.0 put the animals into the vanilla events as <child> lines (gebsanimals-events-children.xml). They have their
	// own events now, so that file goes, with a reminder in the log to take the lines out of db/events.xml.
	protected void RemoveOldFiles()
	{
		string old = DIRECTORY_PATH + "gebsanimals-events-children.xml";
		if ( FileExist(old) && DeleteFile(old) )
			Print(LOG_PREFIX + "Removed " + old + ": every animal has its own event and territory now (gebsanimals-events.xml, gebsanimals-cfgenvironment.xml). Take the geb_ <child> lines out of the vanilla events in db/events.xml, or those animals also spawn inside the vanilla herds.");
	}

	// ------------------------------------------------------------------------------------------------------------
	// The animals' own spawns
	// ------------------------------------------------------------------------------------------------------------

	// Each animal's event and territory, in the zones of the vanilla animal it moves like. A herd copies the vanilla
	// herd event's settings (lifetime, safe radius ...) with its own numbers: nominal is how many groups the map keeps,
	// min and max how many animals in each, and each child how many of that class. Ambient animals copy the hens', the
	// hares' or the foxes' event: they come and go near players, and max is the most on the map at once.
	protected array<ref geb_GebsAnimalsSpawn> GetSpawns()
	{
		if ( m_Spawns )
			return m_Spawns;

		m_Spawns = new array<ref geb_GebsAnimalsSpawn>();

		// On the brown bears' land, one to a group (the chimp's AI is built on the bear's)
		AddHerd("GebBlackBear", "American black bear", "AnimalBear", "BlissBearGroupBeh", 2, 1, 1).Add("geb_Blackbear", 1, 1);
		AddHerd("GebPolarBear", "Polar bear", "AnimalBear", "BlissBearGroupBeh", 1, 1, 1).Add("geb_Polarbear", 1, 1);
		AddHerd("GebPandaBear", "Giant panda", "AnimalBear", "BlissBearGroupBeh", 1, 1, 1).Add("geb_Pandabear", 1, 1);
		AddHerd("GebChimp", "Chimpanzee", "AnimalBear", "geb_ChimpGroupBeh", 1, 1, 2).Add("geb_Chimp", 1, 2);
		// On the red deer's land
		AddHerd("GebCamel", "Bactrian camel", "AnimalDeer", "geb_CamelGroupBeh", 2, 2, 4).Add("geb_Camel", 2, 4);
		AddHerd("GebGiraffe", "Giraffe", "AnimalDeer", "DZDeerGroupBeh", 2, 1, 3).Add("geb_Giraffe", 1, 3);
		AddHerd("GebKangaroo", "Red kangaroo", "AnimalDeer", "geb_KangarooGroupBeh", 2, 2, 4).Add("geb_Kangaroo", 2, 4);
		AddHerd("GebGazelle", "Thomson's gazelle", "AnimalDeer", "geb_GazelleGroupBeh", 2, 2, 5).Add("geb_Gazelle", 2, 5);
		// On the cattle's land
		AddHerd("GebElephant", "African elephant, cows and now and then a bull", "AnimalCow", "DZdomesticGroupBeh", 1, 2, 4).Add("geb_Elephant", 0, 1).Add("geb_ElephantCow", 2, 3);
		AddHerd("GebBison", "American bison", "AnimalCow", "DZdomesticGroupBeh", 2, 2, 4).Add("geb_Bison", 2, 4);
		AddHerd("GebWaterBuffalo", "Swamp water buffalo, a bull and his cows", "AnimalCow", "DZdomesticGroupBeh", 1, 2, 4).Add("geb_WaterBuffalo", 1, 1).Add("geb_WaterBuffaloCow", 1, 3);
		AddHerd("GebRiverBuffalo", "River water buffalo, a bull and his cows", "AnimalCow", "DZdomesticGroupBeh", 1, 2, 4).Add("geb_RiverBuffalo", 1, 1).Add("geb_RiverBuffaloCow", 1, 3);
		AddHerd("GebSeaLion", "California sea lions, a bull and his cows", "AnimalCow", "DZdomesticGroupBeh", 1, 2, 5).Add("geb_SeaLion", 1, 1).Add("geb_SeaLionCow", 1, 4);
		// On the wolves' land: a lone cheetah or a pair
		AddHerd("GebCheetah", "Cheetah", "AnimalWolf", "geb_CheetahGroupBeh", 2, 1, 2).Add("geb_Cheetah", 1, 2);
		// ... and, alone, the giant spider (its AI is the wolf's; it hunts at night)
		AddHerd("GebGiantSpider", "Giant spider, alone", "AnimalWolf", "geb_GiantSpiderGroupBeh", 1, 1, 1).Add("geb_GiantSpider", 1, 1);
		// Near players: in the hens' zones by the farms, the hares' and the foxes' across the map
		AddAmbient("AmbientGebTurkey", "Wild turkeys, toms and hens", "AmbientHen", 20, "geb_Turkey", "geb_Female_Turkey", 3).Add("geb_Turkey", 1, 2).Add("geb_Female_Turkey", 1, 4);
		AddAmbient("AmbientGebPeacock", "Peacock, alone", "AmbientHen", 6, "geb_Peacock", "geb_Peacock", 1).Add("geb_Peacock", 1, 1);
		AddAmbient("AmbientGebPenguin", "Emperor penguins", "AmbientHen", 15, "geb_Penguin", "geb_Penguin", 1).Add("geb_Penguin", 1, 4);
		AddAmbient("AmbientGebRabbit", "Cottontail rabbit", "AmbientHare", 20, "geb_Rabbit", "geb_Rabbit", 1).Add("geb_Rabbit", 100, 0);
		AddAmbient("AmbientGebRaccoon", "Raccoon", "AmbientFox", 12, "geb_Racoon", "geb_Racoon", 1).Add("geb_Racoon", 100, 0);

		return m_Spawns;
	}

	protected geb_GebsAnimalsSpawn AddHerd(string name, string title, string like, string behaviour, int nominal, int min, int max)
	{
		geb_GebsAnimalsSpawn spawn = new geb_GebsAnimalsSpawn();
		spawn.Name = name;
		spawn.Title = title;
		spawn.Like = like;
		spawn.Usable = ZoneFile(like);
		spawn.Behaviour = behaviour;
		spawn.Nominal = nominal;
		spawn.Min = min;
		spawn.Max = max;
		m_Spawns.Insert(spawn);
		return spawn;
	}

	protected geb_GebsAnimalsSpawn AddAmbient(string name, string title, string like, int max, string male, string female, int femaleChance)
	{
		geb_GebsAnimalsSpawn spawn = new geb_GebsAnimalsSpawn();
		spawn.Name = name;
		spawn.Title = title;
		spawn.Like = like;
		spawn.Usable = ZoneFile(like);
		spawn.Behaviour = "DZAmbientLifeGroupBeh";
		spawn.Nominal = 0;
		if ( like == "AmbientHen" )
			spawn.Nominal = 3;
		spawn.Min = 0;
		spawn.Max = max;
		spawn.Male = male;
		spawn.Female = female;
		spawn.FemaleChance = femaleChance;
		m_Spawns.Insert(spawn);
		return spawn;
	}

	// The vanilla zone file of the animal whose event an animal copies
	protected string ZoneFile(string like)
	{
		if ( like == "AnimalBear" )
			return "bear_territories";
		if ( like == "AnimalDeer" )
			return "red_deer_territories";
		if ( like == "AnimalCow" )
			return "cattle_territories";
		if ( like == "AnimalWolf" )
			return "wolf_territories";
		if ( like == "AmbientHen" )
			return "hen_territories";
		if ( like == "AmbientHare" )
			return "hare_territories";
		return "fox_territories";
	}

	// ------------------------------------------------------------------------------------------------------------
	// Files
	// ------------------------------------------------------------------------------------------------------------

	protected void WriteTypes()
	{
		string name = "gebsanimals-types.xml";
		FileHandle file = BeginFile(name, "Register with gebsanimals-cfgeconomycore.xml, or merge into db/types.xml.");
		if ( !file )
			return;

		FPrintln(file, "<types>");
		FPrintln(file, "    <!-- The animals (each spawned by its own event in gebsanimals-events.xml; the mallards, whales and crabs by the mod) -->");
		WriteTypeList(file, GetAnimals(), 0, 1800, 0, false, "", "");
		FPrintln(file, "    <!-- From skinning -->");
		WriteTypeList(file, GetMeats(), 0, 14400, 0, true, "food", "");
		FPrintln(file, "    <!-- Pelts -->");
		WriteTypeList(file, GetPelts(), 0, 28800, 0, true, "tools", "");
		FPrintln(file, "    <!-- Tusks and tails -->");
		WriteTypeList(file, GetResources(), 0, 28800, 0, true, "tools", "");
		FPrintln(file, "    <!-- Crafted, and the bears' headdresses -->");
		WriteTypeList(file, GetClothing(), 0, 28800, 0, true, "clothes", "");
		FPrintln(file, "</types>");

		EndFile(file, name);
	}

	// The animals' own events. New event names are safe in a mod's own events file, which the CE reads after
	// db/events.xml (Gebsfish's is registered the same way).
	protected void WriteEvents()
	{
		string name = "gebsanimals-events.xml";
		FileHandle file = BeginFile(name, "Register with gebsanimals-cfgeconomycore.xml. Each event needs its territory from gebsanimals-cfgenvironment.xml.");
		if ( !file )
			return;

		FPrintln(file, "<!-- Each animal's own spawn, in groups of its kind, apart from the vanilla herds. Herds (Animal...): nominal is how");
		FPrintln(file, "     many groups the map keeps, min and max how many animals in each, and each child how many of that class. Ambient");
		FPrintln(file, "     animals (Ambient...) come and go near players as the hens, hares and foxes do: max is the most on the map at once.");
		FPrintln(file, "     Set an event's nominal (herds) or max (ambient) to 0, or active to 0, to switch that animal off. -->");
		FPrintln(file, "<events>");
		array<ref geb_GebsAnimalsSpawn> spawns = GetSpawns();
		foreach (geb_GebsAnimalsSpawn spawn : spawns)
			WriteEvent(file, spawn);
		FPrintln(file, "</events>");

		EndFile(file, name);
	}

	// One event, with the settings of the vanilla event it copies
	protected void WriteEvent(FileHandle file, geb_GebsAnimalsSpawn spawn)
	{
		int lifetime = 180;
		int restock = 0;
		int safeRadius = 200;
		int distanceRadius = 0;
		int cleanupRadius = 0;
		string removeDamaged = "1";
		string limit = "child";
		if ( spawn.IsAmbient() )
		{
			lifetime = 33;
			safeRadius = 0;
			removeDamaged = "0";
			limit = "mixed";
			restock = 15;
			distanceRadius = 60;
			cleanupRadius = 100;
			if ( spawn.Like == "AmbientHare" )
			{
				restock = 30;
				distanceRadius = 20;
				cleanupRadius = 40;
			}
			else if ( spawn.Like == "AmbientFox" )
			{
				restock = 25;
				distanceRadius = 80;
				cleanupRadius = 120;
			}
		}

		FPrintln(file, "    <!-- " + spawn.Title + ": territory " + spawn.Name + " in " + spawn.Usable + " -->");
		FPrintln(file, "    <event name=\"" + spawn.EventName() + "\">");
		FPrintln(file, "        <nominal>" + spawn.Nominal.ToString() + "</nominal>");
		FPrintln(file, "        <min>" + spawn.Min.ToString() + "</min>");
		FPrintln(file, "        <max>" + spawn.Max.ToString() + "</max>");
		FPrintln(file, "        <lifetime>" + lifetime.ToString() + "</lifetime>");
		FPrintln(file, "        <restock>" + restock.ToString() + "</restock>");
		FPrintln(file, "        <saferadius>" + safeRadius.ToString() + "</saferadius>");
		FPrintln(file, "        <distanceradius>" + distanceRadius.ToString() + "</distanceradius>");
		FPrintln(file, "        <cleanupradius>" + cleanupRadius.ToString() + "</cleanupradius>");
		FPrintln(file, "        <flags deletable=\"0\" init_random=\"0\" remove_damaged=\"" + removeDamaged + "\"/>");
		FPrintln(file, "        <position>fixed</position>");
		FPrintln(file, "        <limit>" + limit + "</limit>");
		FPrintln(file, "        <active>1</active>");
		FPrintln(file, "        <children>");
		foreach (geb_GebsAnimalsChild child : spawn.Children)
			FPrintln(file, "            <child lootmax=\"0\" lootmin=\"0\" max=\"" + child.Max.ToString() + "\" min=\"" + child.Min.ToString() + "\" type=\"" + child.AnimalClass + "\"/>");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
	}

	// The animals' territories, for owners to paste into cfgenvironment.xml (a mod can't add territories itself)
	protected void WriteEnvironment()
	{
		string name = "gebsanimals-cfgenvironment.xml";
		FileHandle file = BeginFile(name, "Paste the territory blocks below inside <territories> in your mission's cfgenvironment.xml, after the vanilla ones.");
		if ( !file )
			return;

		FPrintln(file, "<!-- Each animal's own territory, paired with its event in gebsanimals-events.xml (a herd's event is Animal and the");
		FPrintln(file, "     territory's name, an ambient one has the same name). Each lives in the zones of a vanilla animal's file, one");
		FPrintln(file, "     that cfgenvironment.xml already loads (its <file path=\"env/...\"/> lines). If your map has no such file (Sakhal");
		FPrintln(file, "     has no cattle_territories or red_deer_territories), leave that animal out or set its usable to a file it has. -->");
		FPrintln(file, "<territories>");
		array<ref geb_GebsAnimalsSpawn> spawns = GetSpawns();
		foreach (geb_GebsAnimalsSpawn spawn : spawns)
			WriteTerritory(file, spawn);
		FPrintln(file, "</territories>");

		EndFile(file, name);
	}

	// One territory: the zone file, the group's day and, for an ambient animal, the classes it spawns (as vanilla's
	// AmbientHen, AmbientHare and AmbientFox territories do)
	protected void WriteTerritory(FileHandle file, geb_GebsAnimalsSpawn spawn)
	{
		string kind = "Herd";
		if ( spawn.IsAmbient() )
			kind = "Ambient";

		FPrintln(file, "    <!-- " + spawn.Title + ": event " + spawn.EventName() + " -->");
		FPrintln(file, "    <territory type=\"" + kind + "\" name=\"" + spawn.Name + "\" behavior=\"" + spawn.Behaviour + "\">");
		FPrintln(file, "        <file usable=\"" + spawn.Usable + "\" />");
		if ( spawn.IsAmbient() )
		{
			FPrintln(file, "        <agent type=\"Male\" chance=\"1\">");
			FPrintln(file, "            <spawn configName=\"" + spawn.Male + "\" chance=\"1\" />");
			FPrintln(file, "        </agent>");
			FPrintln(file, "        <agent type=\"Female\" chance=\"" + spawn.FemaleChance.ToString() + "\">");
			FPrintln(file, "            <spawn configName=\"" + spawn.Female + "\" chance=\"1\" />");
			FPrintln(file, "        </agent>");
			if ( spawn.Like == "AmbientHen" )
			{
				FPrintln(file, "        <item name=\"globalCountMax\" val=\"" + spawn.Max.ToString() + "\" />");
				FPrintln(file, "        <item name=\"zoneCountMin\" val=\"1\" />");
				FPrintln(file, "        <item name=\"zoneCountMax\" val=\"1\" />");
				FPrintln(file, "        <item name=\"playerSpawnRadiusNear\" val=\"25\" />");
				FPrintln(file, "        <item name=\"playerSpawnRadiusFar\" val=\"75\" />");
			}
			else if ( spawn.Like == "AmbientHare" )
			{
				FPrintln(file, "        <item name=\"zoneTouchDisableEditPeriodSec\" val=\"300\" />");
			}
			else
			{
				FPrintln(file, "        <item name=\"zoneTouchDisableEditPeriodSec\" val=\"450\" />");
			}
		}
		FPrintln(file, "    </territory>");
	}

	// The events' names for cfgeventspawns.xml, with no positions: the territories place the animals
	protected void WriteEventSpawns()
	{
		string name = "gebsanimals-cfgeventspawns.xml";
		FileHandle file = BeginFile(name, "Paste the event lines below inside <eventposdef> in your mission's cfgeventspawns.xml.");
		if ( !file )
			return;

		FPrintln(file, "<!-- No positions: the territories in cfgenvironment.xml place the animals. The maps list their own animals' events");
		FPrintln(file, "     the same way (Sakhal's AnimalReindeer, Nasdara's AnimalMouflon). -->");
		FPrintln(file, "<eventposdef>");
		array<ref geb_GebsAnimalsSpawn> spawns = GetSpawns();
		foreach (geb_GebsAnimalsSpawn spawn : spawns)
			FPrintln(file, "    <event name=\"" + spawn.EventName() + "\" />");
		FPrintln(file, "</eventposdef>");

		EndFile(file, name);
	}

	protected void WriteEconomyCore()
	{
		string name = "gebsanimals-cfgeconomycore.xml";
		FileHandle file = BeginFile(name, "Copy gebsanimals-types.xml and gebsanimals-events.xml into mpmissions/<your mission>/gebsanimals/ and paste the <ce> block inside <economycore> in cfgeconomycore.xml.");
		if ( !file )
			return;

		FPrintln(file, "<economycore>");
		FPrintln(file, "    <ce folder=\"gebsanimals\">");
		FPrintln(file, "        <file name=\"gebsanimals-types.xml\" type=\"types\" />");
		FPrintln(file, "        <file name=\"gebsanimals-events.xml\" type=\"events\" />");
		FPrintln(file, "    </ce>");
		FPrintln(file, "</economycore>");

		EndFile(file, name);
	}

	// ------------------------------------------------------------------------------------------------------------
	// Class lists (from the mod's config; keep in step when classes are added)
	// ------------------------------------------------------------------------------------------------------------

	// All 29 animals (the mallards, the whale and the crabs spawn by script, geb_MallardSpawner, geb_WhaleSpawner and
	// geb_CrabSpawner, not through an event)
	protected TStringArray GetAnimals()
	{
		TStringArray names = {
			"geb_Bison", "geb_Blackbear", "geb_Camel", "geb_Cheetah", "geb_Chimp",
			"geb_Elephant", "geb_Female_Turkey", "geb_Giraffe", "geb_Kangaroo",
			"geb_Pandabear", "geb_Peacock", "geb_Penguin", "geb_Polarbear",
			"geb_Rabbit", "geb_Racoon", "geb_SeaLion", "geb_SeaLionCow", "geb_Turkey", "geb_Mallard",
			"geb_MallardHen", "geb_Whale", "geb_WaterBuffalo", "geb_RiverBuffalo", "geb_WaterBuffaloCow",
			"geb_RiverBuffaloCow", "geb_ElephantCow", "geb_Gazelle", "geb_KingCrabLive", "geb_SnowCrabLive",
			"geb_GiantSpider"
		};
		return names;
	}

	// Meat
	protected TStringArray GetMeats()
	{
		TStringArray names = {
			"geb_BisonMeat", "geb_CamelMeat", "geb_CheetahMeat", "geb_ChimpMeat", "geb_ElephantMeat",
			"geb_GiraffeMeat", "geb_KangarooMeat", "geb_PeacockMeat", "geb_PenguinMeat",
			"geb_RabbitMeat", "geb_RacoonMeat", "geb_SeaLionMeat", "geb_TurkeyMeat", "geb_MallardMeat",
			"geb_WhaleMeat", "geb_WhaleBlubber", "geb_WaterBuffaloMeat", "geb_GazelleMeat", "geb_KingCrabLegMeat",
			"geb_SnowCrabLegMeat", "geb_GiantSpiderMeat"
		};
		return names;
	}

	// Pelts
	protected TStringArray GetPelts()
	{
		TStringArray names = {
			"geb_BisonPelt", "geb_BlackbearPelt", "geb_CamelPelt", "geb_CheetahPelt", "geb_ElephantPelt", "geb_GiraffePelt",
			"geb_KangarooPelt", "geb_PandabearPelt", "geb_PolarbearPelt", "geb_RacoonPelt",
			"geb_SeaLionPelt", "geb_SeaLionCowPelt", "geb_WaterBuffaloPelt", "geb_RiverBuffaloPelt", "geb_GazellePelt"
		};
		return names;
	}

	// Tusks, horns and tails
	protected TStringArray GetResources()
	{
		TStringArray names = {
			"geb_ElephantTusk", "geb_RacoonTail", "geb_WaterBuffaloHorn", "geb_RiverBuffaloHorn"
		};
		return names;
	}

	// The coonskin cap and the bears' head headdresses (from skinning only)
	protected TStringArray GetClothing()
	{
		TStringArray names = {
			"geb_RacoonSkinCap", "geb_Headdress_BlackBear", "geb_Headdress_PolarBear", "geb_Headdress_Panda"
		};
		return names;
	}

	// ------------------------------------------------------------------------------------------------------------
	// Helpers
	// ------------------------------------------------------------------------------------------------------------

	// Opens fileName for writing with the XML/version header. Returns an empty handle when the file is already
	// at the current version (nothing to do) or can't be created.
	protected FileHandle BeginFile(string fileName, string usage)
	{
		FileHandle file;
		string path = DIRECTORY_PATH + fileName;
		if ( IsCurrentVersion(path) )
			return file;

		file = OpenFile(path, FileMode.WRITE);
		if ( !file )
		{
			Print(LOG_PREFIX + "Could not create " + path);
			return file;
		}

		FPrintln(file, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
		FPrintln(file, VERSION_PREFIX + FileStamp() + " -->");
		FPrintln(file, "<!-- Geb's Animals: " + usage + " -->");
		return file;
	}

	protected void EndFile(FileHandle file, string fileName)
	{
		CloseFile(file);
		Print(LOG_PREFIX + fileName + " generated in " + DIRECTORY_PATH);
	}

	protected bool IsCurrentVersion(string path)
	{
		if ( !FileExist(path) )
			return false;

		FileHandle file = OpenFile(path, FileMode.READ);
		if ( !file )
			return false;

		string line;
		string found = "";
		for (int i = 0; i < 5 && FGets(file, line) > 0; i++)
		{
			int start = line.IndexOf(VERSION_PREFIX);
			if ( start == -1 )
				continue;

			string tail = line.Substring(start + VERSION_PREFIX.Length(), line.Length() - start - VERSION_PREFIX.Length());
			int end = tail.IndexOf("-->");
			if ( end != -1 )
				found = tail.Substring(0, end).Trim();
			break;
		}

		CloseFile(file);
		return found == FileStamp();
	}

	// "2.0.1": the mod version
	protected string FileStamp()
	{
		return VERSION_GEBSANIMALS;
	}

	// One <type> per class in the list, all with the same numbers.
	protected void WriteTypeList(FileHandle file, TStringArray classes, int nominal, int lifetime, int min, bool crafted, string category, string usage)
	{
		foreach (string typeName : classes)
			WriteType(file, typeName, nominal, lifetime, min, crafted, category, usage);
	}

	protected void WriteType(FileHandle file, string typeName, int nominal, int lifetime, int min, bool crafted, string category, string usage)
	{
		string craftedFlag = "0";
		if ( crafted )
			craftedFlag = "1";

		FPrintln(file, "    <type name=\"" + typeName + "\">");
		FPrintln(file, "        <nominal>" + nominal.ToString() + "</nominal>");
		FPrintln(file, "        <lifetime>" + lifetime.ToString() + "</lifetime>");
		FPrintln(file, "        <restock>0</restock>");
		FPrintln(file, "        <min>" + min.ToString() + "</min>");
		FPrintln(file, "        <quantmin>-1</quantmin>");
		FPrintln(file, "        <quantmax>-1</quantmax>");
		FPrintln(file, "        <cost>100</cost>");
		FPrintln(file, "        <flags count_in_cargo=\"0\" count_in_hoarder=\"0\" count_in_map=\"1\" count_in_player=\"0\" crafted=\"" + craftedFlag + "\" deloot=\"0\"/>");
		if ( category != "" )
			FPrintln(file, "        <category name=\"" + category + "\"/>");
		if ( usage != "" )
			FPrintln(file, "        <usage name=\"" + usage + "\"/>");
		FPrintln(file, "    </type>");
	}
}
