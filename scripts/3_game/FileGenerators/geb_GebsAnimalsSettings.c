// Server settings for the animals Geb's Animals spawns by itself, near players: the mallards on ponds and rivers
// (geb_MallardSpawner), the humpback whales offshore and now and then one stranded (geb_WhaleSpawner), and the crabs
// on the beaches (geb_CrabSpawner). Every other animal comes through its own event and territory, set in the economy
// files (geb_GebsAnimalsFiles).
//
// $profile:Gebs/gebsanimals-settings.json is written with the defaults on the first start. After that it is read on
// every start and written back only when another version of the mod made it: the admin's values stay, a setting the
// file lacks is added with its default and the help texts are brought up to date. Every setting is a top-level key,
// so one the file lacks keeps its default (the JSON loader leaves a missing key alone, where a missing section would
// come back all zeros, its switches off). Keep each help text under ~900 bytes: the JSON loader crashes on a default
// string of 1024 bytes or more.
class geb_GebsAnimalsSettings
{
	string Version = VERSION_GEBSANIMALS;
	string Info = "Geb's Animals: the animals the mod spawns by itself near players, so they need no event lines. Set a kind's ...Enabled to false and it no longer spawns; the numbers set how many there can be and how often the mod looks to add more (...CheckSeconds, 10-3600). Changes take effect at the next restart. The mod only rewrites this file when it updates, keeping your values.";
	string MallardsInfo = "Mallards on ponds and rivers: every MallardsCheckSeconds, near a few players who have fewer than MallardsMaxNearPlayer ducks within 400 m, a flock of 2-5 lands on open water 120-350 m away. At most MallardsMaxOnServer on the server; ducks nobody has been near for 3 minutes go.";
	bool MallardsEnabled = true;
	int MallardsMaxOnServer = 40;
	int MallardsMaxNearPlayer = 3;
	int MallardsCheckSeconds = 45;
	string WhalesInfo = "Humpback whales offshore: every WhalesCheckSeconds, near a few players who have fewer than WhalesMaxNearPlayer swimming whales within 1.5 km, one is put in sea at least 18 m deep, 250-900 m out. At most WhalesMaxSwimming swimming on the server. Now and then one strands alive on a beach and dies there within a few hours: at most WhalesMaxStranded at once (0: never).";
	bool WhalesEnabled = true;
	int WhalesMaxSwimming = 6;
	int WhalesMaxNearPlayer = 1;
	int WhalesMaxStranded = 1;
	int WhalesCheckSeconds = 60;
	string CrabsInfo = "Red king crabs and snow crabs on the beaches: every CrabsCheckSeconds, near a few players who have fewer than CrabsMaxNearPlayer crabs within 150 m, a group of 1-3 is put on the shore 30-140 m away. At most CrabsMaxOnServer on the server; crabs nobody is within 350 m of go.";
	bool CrabsEnabled = true;
	int CrabsMaxOnServer = 24;
	int CrabsMaxNearPlayer = 5;
	int CrabsCheckSeconds = 45;

	// The numbers kept in range: none below 0, a check every 10 s to an hour
	void Clamp()
	{
		MallardsMaxOnServer = Between(MallardsMaxOnServer, 0, 1000);
		MallardsMaxNearPlayer = Between(MallardsMaxNearPlayer, 0, 1000);
		MallardsCheckSeconds = Between(MallardsCheckSeconds, 10, 3600);
		WhalesMaxSwimming = Between(WhalesMaxSwimming, 0, 1000);
		WhalesMaxNearPlayer = Between(WhalesMaxNearPlayer, 0, 1000);
		WhalesMaxStranded = Between(WhalesMaxStranded, 0, 1000);
		WhalesCheckSeconds = Between(WhalesCheckSeconds, 10, 3600);
		CrabsMaxOnServer = Between(CrabsMaxOnServer, 0, 1000);
		CrabsMaxNearPlayer = Between(CrabsMaxNearPlayer, 0, 1000);
		CrabsCheckSeconds = Between(CrabsCheckSeconds, 10, 3600);
	}

	// True when this was made by another version, or its help texts aren't `fresh`'s
	bool IsStale(geb_GebsAnimalsSettings fresh)
	{
		return Version != fresh.Version || Info != fresh.Info || MallardsInfo != fresh.MallardsInfo || WhalesInfo != fresh.WhalesInfo || CrabsInfo != fresh.CrabsInfo;
	}

	// This version's stamp and help texts, from `fresh`; the settings stay
	void Refresh(geb_GebsAnimalsSettings fresh)
	{
		Version = fresh.Version;
		Info = fresh.Info;
		MallardsInfo = fresh.MallardsInfo;
		WhalesInfo = fresh.WhalesInfo;
		CrabsInfo = fresh.CrabsInfo;
	}

	protected static int Between(int value, int low, int high)
	{
		if ( value < low )
			return low;
		if ( value > high )
			return high;
		return value;
	}
}

// Reads the settings file once (on the server, the first time they're asked for) and keeps them. Kept apart from
// geb_GebsAnimalsSettings so the JSON file holds only the settings.
class geb_GebsAnimalsConfig
{
	protected static const string DIRECTORY_PATH = "$profile:Gebs";
	protected static const string FILE_PATH = "$profile:Gebs/gebsanimals-settings.json";
	protected static const string LOG_PREFIX = "[GebsAnimals] ";

	protected static ref geb_GebsAnimalsSettings s_GebSettings;

	static geb_GebsAnimalsSettings Get()
	{
		if ( !s_GebSettings )
		{
			s_GebSettings = new geb_GebsAnimalsSettings();
			if ( GetGame() && GetGame().IsServer() )
				Load();
		}
		return s_GebSettings;
	}

	protected static void Load()
	{
		if ( !FileExist(FILE_PATH) )
		{
			if ( Save(s_GebSettings) )
				Print(LOG_PREFIX + "gebsanimals-settings.json written with the defaults in " + DIRECTORY_PATH + "/");
			Report();
			return;
		}

		geb_GebsAnimalsSettings loaded = new geb_GebsAnimalsSettings();
		string error;
		if ( !JsonFileLoader<geb_GebsAnimalsSettings>.LoadFile(FILE_PATH, loaded, error) )
		{
			Print(LOG_PREFIX + "gebsanimals-settings.json could not be read, so the defaults are used until it's fixed (the file is left as it is): " + error);
			Report();
			return;
		}

		geb_GebsAnimalsSettings fresh = new geb_GebsAnimalsSettings();
		if ( loaded.IsStale(fresh) )
		{
			loaded.Refresh(fresh);
			if ( Save(loaded) )
				Print(LOG_PREFIX + "gebsanimals-settings.json brought up to date for " + fresh.Version + "; your values kept");
		}
		loaded.Clamp();
		s_GebSettings = loaded;
		Report();
	}

	protected static bool Save(geb_GebsAnimalsSettings settings)
	{
		if ( !FileExist(DIRECTORY_PATH) )
			MakeDirectory(DIRECTORY_PATH);
		string error;
		if ( JsonFileLoader<geb_GebsAnimalsSettings>.SaveFile(FILE_PATH, settings, error) )
			return true;
		Print(LOG_PREFIX + "Could not write " + FILE_PATH + ": " + error);
		return false;
	}

	// One line in the script log with what will spawn
	protected static void Report()
	{
		geb_GebsAnimalsSettings s = s_GebSettings;
		string mallards = "off";
		if ( s.MallardsEnabled )
			mallards = "on (" + s.MallardsMaxOnServer.ToString() + " on the server, " + s.MallardsMaxNearPlayer.ToString() + " near a player, a check every " + s.MallardsCheckSeconds.ToString() + " s)";
		string whales = "off";
		if ( s.WhalesEnabled )
			whales = "on (" + s.WhalesMaxSwimming.ToString() + " swimming, " + s.WhalesMaxNearPlayer.ToString() + " near a player, " + s.WhalesMaxStranded.ToString() + " stranded, a check every " + s.WhalesCheckSeconds.ToString() + " s)";
		string crabs = "off";
		if ( s.CrabsEnabled )
			crabs = "on (" + s.CrabsMaxOnServer.ToString() + " on the server, " + s.CrabsMaxNearPlayer.ToString() + " near a player, a check every " + s.CrabsCheckSeconds.ToString() + " s)";
		Print(LOG_PREFIX + "Mallards " + mallards + "; whales " + whales + "; crabs " + crabs);
	}
}
