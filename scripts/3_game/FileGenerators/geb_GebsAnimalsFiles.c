// Writes Geb's Animals' Central Economy files into $profile:Gebs/mpmissions/ on server start, next to Gebsfish's.
// Each file's second line is "<!-- Version: x -->", the mod version (constants.c). As in Gebsfish, a file is rewritten
// only when it is missing or that version differs, so admin edits survive restarts until the version changes; bump
// VERSION_GEBSANIMALS whenever this generator's output changes.
//
// Server owners copy gebsanimals-types.xml into mpmissions/<mission>/gebsanimals/ and register it with the block in
// gebsanimals-cfgeconomycore.xml. Each animal spawns through the vanilla event whose animal shares its AI (bears with
// the bear, camels and gazelles with the red deer, the cheetah with the wolves ...), so it uses that animal's territories on any
// map: the <child> lines in gebsanimals-events-children.xml are merged into those events by hand. The mallards, the
// humpback whale and the crabs are the exceptions: geb_MallardSpawner (scripts/4_world/entities/geb_Mallard.c) puts the
// ducks on ponds and rivers near players, geb_WhaleSpawner (geb_Whale.c) puts whales in the sea off them, now and then
// one stranded on a beach, and geb_CrabSpawner (geb_Crab.c) puts crabs on the beaches near them, so they have types
// entries (nominal 0) but no event lines. Their switches and numbers are the server's settings instead, in
// $profile:Gebs/gebsanimals-settings.json (geb_GebsAnimalsSettings.c).
class geb_GebsAnimalsFiles
{
	protected const string DIRECTORY_PATH = "$profile:Gebs/mpmissions/";
	protected const string VERSION_PREFIX = "<!-- Version: ";
	protected const string LOG_PREFIX = "[GebsAnimals] ";

	void GenerateAll()
	{
		if ( !GetGame() || !GetGame().IsServer() )
			return;

		MakeDirectory("$profile:Gebs");
		MakeDirectory(DIRECTORY_PATH);

		WriteTypes();
		WriteEventChildren();
		WriteEconomyCore();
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
		FPrintln(file, "    <!-- The animals (spawned through the vanilla events in gebsanimals-events-children.xml) -->");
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

	// The <child> lines to add to vanilla events. A mod can't safely redefine a vanilla event from its own events
	// file, so these are merged by hand into db/events.xml.
	protected void WriteEventChildren()
	{
		string name = "gebsanimals-events-children.xml";
		FileHandle file = BeginFile(name, "Merge each event's <child> lines into the <children> of the vanilla event of the same name in db/events.xml.");
		if ( !file )
			return;

		FPrintln(file, "<merge>");
		FPrintln(file, "    <!-- Bears with the brown bear (same AI and territories), and the chimp, whose AI is built on the bear's -->");
		FPrintln(file, "    <event name=\"AnimalBear\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetBearEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"1\" min=\"0\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- Camels, giraffes, kangaroos and gazelles run with the red deer herds (red deer AI) -->");
		FPrintln(file, "    <event name=\"AnimalDeer\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetDeerEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"1\" min=\"0\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- Elephants, bison, water buffalo and sea lions with the cattle (cattle AI) -->");
		FPrintln(file, "    <event name=\"AnimalCow\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetCowEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"1\" min=\"0\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- The cheetah hunts with the wolves (wolf AI) -->");
		FPrintln(file, "    <event name=\"AnimalWolf\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetWolfEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"1\" min=\"0\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- Turkeys, peacocks and penguins with the farm hens (hen AI) -->");
		FPrintln(file, "    <event name=\"AmbientHen\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetHenEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"2\" min=\"0\"");
		WriteChildren(file, GetHenEventLoners(), "lootmax=\"0\" lootmin=\"0\" max=\"1\" min=\"0\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- Rabbits with the hares (hare AI) -->");
		FPrintln(file, "    <event name=\"AmbientHare\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetHareEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"0\" min=\"100\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "    <!-- Raccoons with the foxes (fox AI) -->");
		FPrintln(file, "    <event name=\"AmbientFox\">");
		FPrintln(file, "        <children>");
		WriteChildren(file, GetFoxEventAnimals(), "lootmax=\"0\" lootmin=\"0\" max=\"0\" min=\"100\"");
		FPrintln(file, "        </children>");
		FPrintln(file, "    </event>");
		FPrintln(file, "</merge>");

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
			"geb_RiverBuffaloCow", "geb_ElephantCow", "geb_Gazelle", "geb_KingCrabLive", "geb_SnowCrabLive"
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
			"geb_SnowCrabLegMeat"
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

	// Into AnimalBear
	protected TStringArray GetBearEventAnimals()
	{
		TStringArray names = {
			"geb_Blackbear", "geb_Polarbear", "geb_Pandabear", "geb_Chimp"
		};
		return names;
	}

	// Into AnimalDeer
	protected TStringArray GetDeerEventAnimals()
	{
		TStringArray names = {
			"geb_Camel", "geb_Giraffe", "geb_Kangaroo", "geb_Gazelle"
		};
		return names;
	}

	// Into AnimalCow (the sea lions and water buffalo too: their AI is the cow's)
	protected TStringArray GetCowEventAnimals()
	{
		TStringArray names = {
			"geb_Elephant", "geb_Bison", "geb_SeaLion", "geb_SeaLionCow", "geb_WaterBuffalo", "geb_RiverBuffalo",
			"geb_WaterBuffaloCow", "geb_RiverBuffaloCow", "geb_ElephantCow"
		};
		return names;
	}

	// Into AnimalWolf
	protected TStringArray GetWolfEventAnimals()
	{
		TStringArray names = {
			"geb_Cheetah"
		};
		return names;
	}

	// Into AmbientHen
	protected TStringArray GetHenEventAnimals()
	{
		TStringArray names = {
			"geb_Turkey", "geb_Female_Turkey", "geb_Penguin"
		};
		return names;
	}

	// Into AmbientHen, at most one per group: a peacock struts alone, not in a flock
	protected TStringArray GetHenEventLoners()
	{
		TStringArray names = {
			"geb_Peacock"
		};
		return names;
	}

	// Into AmbientHare
	protected TStringArray GetHareEventAnimals()
	{
		TStringArray names = {
			"geb_Rabbit"
		};
		return names;
	}

	// Into AmbientFox
	protected TStringArray GetFoxEventAnimals()
	{
		TStringArray names = {
			"geb_Racoon"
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

	// <child> lines for one vanilla event: every class in the list with the same attributes.
	protected void WriteChildren(FileHandle file, TStringArray classes, string attributes)
	{
		foreach (string childType : classes)
			FPrintln(file, "            <child " + attributes + " type=\"" + childType + "\"/>");
	}

	protected void WriteEconomyCore()
	{
		string name = "gebsanimals-cfgeconomycore.xml";
		FileHandle file = BeginFile(name, "Copy gebsanimals-types.xml into mpmissions/<your mission>/gebsanimals/ and paste the <ce> block inside <economycore> in cfgeconomycore.xml.");
		if ( !file )
			return;

		FPrintln(file, "<economycore>");
		FPrintln(file, "    <ce folder=\"gebsanimals\">");
		FPrintln(file, "        <file name=\"gebsanimals-types.xml\" type=\"types\" />");
		FPrintln(file, "    </ce>");
		FPrintln(file, "</economycore>");

		EndFile(file, name);
	}
}
