/*
	The giraffe runs on the red deer's AI with its own skeleton and clips at its true 4.8 m (tools/giraffe). Its
	hooves keep vanilla's recorded hoof steps; under each footfall it adds the weight of a 1-tonne animal, a soft
	low thud (tools/giraffe/make_sounds.py), and the ground trembles very slightly for the local player within
	20 m - nothing like the elephant. Walking or galloping is told by how far it has gone since its last footfall.
	The small grazing shuffles (9-10) thud softly and don't shake. Step events only fire on clients (DayZAnimal
	registers them off the dedicated server), where the sound and camera are.
*/
class geb_Giraffe extends AnimalBase
{
	static const float GEB_STEP_RANGE = 20;			// metres
	static const float GEB_STEP_WALK = 0.04;		// shake strength right beside a walking footfall
	static const float GEB_STEP_GALLOP = 0.1;		// ... a galloping one; the elephant's are 0.35 and 0.7
	static const float GEB_STEP_DECAY = 12;			// a short tremor for each footfall
	static const float GEB_GALLOP_SPEED = 2.6;		// m/s: faster is a gallop (its clips)

	protected vector m_GebLastStepPos;
	protected float m_GebLastStepTime;

	override void OnStepEvent(int event_id, string event_user_string)
	{
		super.OnStepEvent(event_id, event_user_string);

		if (event_id < 1 || event_id > 10)
			return;

		vector position = GetPosition();
		float now = g_Game.GetTime() * 0.001;
		float elapsed = now - m_GebLastStepTime;
		float speed = 0;
		if (elapsed > 0 && elapsed < 2)
			speed = vector.Distance(position, m_GebLastStepPos) / elapsed;
		m_GebLastStepPos = position;
		m_GebLastStepTime = now;

		string thudSoundSet = "geb_Giraffe_ThudWalk_SoundSet";
		float strength = GEB_STEP_WALK;
		if (speed > GEB_GALLOP_SPEED)
		{
			thudSoundSet = "geb_Giraffe_ThudRun_SoundSet";
			strength = GEB_STEP_GALLOP;
		}
		if (event_id >= 9)
			strength = 0;

		GebPlaySoundSet(thudSoundSet);

		if (strength <= 0)
			return;

		DayZPlayer player = g_Game.GetPlayer();
		if (!player)
			return;

		float distance = vector.Distance(player.GetPosition(), position);
		if (distance >= GEB_STEP_RANGE)
			return;

		DayZPlayerCamera camera = player.GetCurrentCamera();
		if (camera)
		{
			float closeness = 1 - distance / GEB_STEP_RANGE;
			camera.SpawnCameraShake(strength * closeness * closeness, 2, 5, GEB_STEP_DECAY);
		}
	}

	protected void GebPlaySoundSet(string soundSet)
	{
		SoundObjectBuilder builder = AnimSoundObjectBuilderBank.GetInstance().GetBuilder(soundSet);
		if (!builder)
			return;

		builder.AddEnvSoundVariables(GetPosition());
		SoundObject soundObject = builder.BuildSoundObject();
		if (soundObject)
		{
			AttenuateSoundIfNecessary(soundObject);
			PlaySound(soundObject, builder);
		}
	}
};

/*
	The elephant runs on the cow's AI with clips that keep the cow's Step events. Its footsteps come from its own
	footstep tables, one sound set per ground (tools/elephant/make_sounds.py); a ground the tables don't list (a
	modded map's own surface names) gets the nearest of ours by name here. Each footfall also stomps, like
	geb_dino's Monolophosaurus: a heavy padded thud and a camera shake for the local player within 75 m, strongest
	up close. Only footfalls shake: walk steps 1-4 and run steps 5-8. The small grazing shuffles (9-10) thud like a
	walk but don't shake. Step events only fire on clients (DayZAnimal registers them off the dedicated server),
	where the sound and camera are. The model and clips are a 2.83 m elephant; SetScale makes it an average African
	bull, 3.2 m at the shoulder (Cole), and scales the clips' root motion with it, as the bears' does.
*/
class geb_Elephant extends Animal_BosTaurus
{
	static const float GEB_SCALE = 1.13;			// 2.83 m at the shoulder in the model -> 3.2 m
	static const float GEB_STOMP_RANGE = 75;		// metres
	static const float GEB_STOMP_WALK = 0.35;		// shake strength right beside a walking footfall
	static const float GEB_STOMP_RUN = 0.7;			// ... a running one; vanilla bullet hits go up to 1, artillery 4
	static const float GEB_STOMP_DECAY = 9;			// vanilla's shake jitters every frame for 2/6 s (decay 6); 2/9 s keeps
													// each footfall a thump instead of a steady vibration

	override void EEInit()
	{
		super.EEInit();
		SetScale(GEB_SCALE);
	}

	override void OnStepEvent(int event_id, string event_user_string)
	{
		super.OnStepEvent(event_id, event_user_string);

		string surface = GetSurfaceType();
		AnimStepEvent stepEvent = GetCreatureAIType().GetStepEvent(event_id);
		if (stepEvent && !stepEvent.GetSoundBuilder(surface.Hash()))
			GebPlaySoundSet("geb_Elephant_" + GebStepSet(event_id) + "_" + GebGround(surface) + "_SoundSet");

		float strength;
		string stompSoundSet;
		if (event_id >= 1 && event_id <= 4)
		{
			strength = GEB_STOMP_WALK;
			stompSoundSet = "geb_Elephant_StompWalk_SoundSet";
		}
		else if (event_id >= 5 && event_id <= 8)
		{
			strength = GEB_STOMP_RUN;
			stompSoundSet = "geb_Elephant_StompRun_SoundSet";
		}
		else if (event_id == 9 || event_id == 10)
		{
			strength = 0;
			stompSoundSet = "geb_Elephant_StompWalk_SoundSet";
		}
		else
		{
			return;
		}

		GebPlaySoundSet(stompSoundSet);

		if (strength <= 0)
			return;

		DayZPlayer player = g_Game.GetPlayer();
		if (!player)
			return;

		float distance = vector.Distance(player.GetPosition(), GetPosition());
		if (distance >= GEB_STOMP_RANGE)
			return;

		DayZPlayerCamera camera = player.GetCurrentCamera();
		if (camera)
		{
			float closeness = 1 - distance / GEB_STOMP_RANGE;
			camera.SpawnCameraShake(strength * closeness * closeness, 2, 5, GEB_STOMP_DECAY);
		}
	}

	protected void GebPlaySoundSet(string soundSet)
	{
		SoundObjectBuilder builder = AnimSoundObjectBuilderBank.GetInstance().GetBuilder(soundSet);
		if (!builder)
			return;

		builder.AddEnvSoundVariables(GetPosition());
		SoundObject soundObject = builder.BuildSoundObject();
		if (soundObject)
		{
			AttenuateSoundIfNecessary(soundObject);
			PlaySound(soundObject, builder);
		}
	}

	// the step event's sound set (the step classes' tables in the config, by id)
	protected string GebStepSet(int event_id)
	{
		if (event_id <= 4)
			return "Walk";
		if (event_id <= 8)
			return "Run";
		if (event_id <= 10 || event_id >= 18)
			return "Graze";
		if (event_id == 11)
			return "Bodyfall";
		if (event_id == 13)
			return "Rest2standA";
		if (event_id == 14)
			return "Rest2standB";
		if (event_id == 15)
			return "Stand2restA";
		if (event_id == 16)
			return "Stand2restB";
		return "Stand2restC";
	}

	// our ground for a surface name we have no table entry for
	protected string GebGround(string surface)
	{
		surface.ToLower();
		if (surface.Contains("water"))
			return "Water";
		if (surface.Contains("snow"))
			return "Snow";
		if (surface.Contains("ice"))
			return "Ice";
		if (surface.Contains("metal"))
			return "Metal";
		if (surface.Contains("wood") || surface.Contains("plank") || surface.Contains("parquet"))
			return "Wood";
		if (surface.Contains("concrete") || surface.Contains("tile") || surface.Contains("lino"))
			return "Concrete";
		if (surface.Contains("asphalt") || surface.Contains("tarmac") || surface.Contains("road"))
			return "Road";
		if (surface.Contains("gravel") || surface.Contains("rubble") || surface.Contains("pebble"))
			return "Gravel";
		if (surface.Contains("rock") || surface.Contains("stone") || surface.Contains("cliff"))
			return "Rock";
		if (surface.Contains("sand") || surface.Contains("beach"))
			return "Sand";
		if (surface.Contains("forest") || surface.Contains("conifer") || surface.Contains("broadleaf") || surface.Contains("leaves"))
			return "Forest";
		if (surface.Contains("dry") || surface.Contains("stubble") || surface.Contains("field"))
			return "GrassDry";
		if (surface.Contains("grass") || surface.Contains("flower") || surface.Contains("meadow"))
			return "Grass";
		return "Dirt";
	}
};

// The cow (tools/elephant/cow.py): his model with a cow's slimmer, shorter tusks, scaled to an average African cow,
// 2.5 m at the shoulder (the model's 2.83 m x 0.88); she steps and stomps as he does.
class geb_ElephantCow extends geb_Elephant
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.88);
	}
};

/*
	The chimpanzee is an animal on the bear's class with its own skeleton, clips and AI (tools/chimp). The bear's
	script gives it the bear's snarl and roar when it is caught and let go; it calls as a chimp instead.
*/
class geb_Chimp extends Animal_UrsusArctos
{
	override string CaptureSound()
	{
		return "geb_Chimp_Scream_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_Chimp_Bark_SoundSet";
	}
};

/*
	The black bear, polar bear and panda are vanilla's brown bear (model, skeleton and clips) in their own coats with
	their own AI (tools/bears). Each is scaled to its species' size, on server and client; the scale carries the
	clips' root motion with it, so the paws don't slide. Caught and let go, the black bear pops its jaws and huffs and
	the panda bleats; the polar bear keeps the bear's voice.
*/
class geb_Blackbear extends Animal_UrsusArctos
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.75);
	}

	override string CaptureSound()
	{
		return "geb_BlackBear_Pop_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_BlackBear_Huff_SoundSet";
	}
};

class geb_Polarbear extends Animal_UrsusArctos
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(1.12);
	}
};

class geb_Pandabear extends Animal_UrsusArctos
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.7);
	}

	override string CaptureSound()
	{
		return "geb_Panda_Bleat_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_Panda_Bleat_SoundSet";
	}
};

/*
	The rabbit runs on vanilla's hare (AI, skeleton and clips: lagomorphs hop alike) but is a cottontail, a good deal
	smaller than a hare: scaled to about 43 cm long on server and client, which slows its hops with it. It squeals
	when caught and chirps when let go, as the hare does.
*/
class geb_Rabbit extends AnimalBase
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.72);
	}

	override string CaptureSound()
	{
		return "HareSquawk_SoundSet";
	}

	override string ReleaseSound()
	{
		return "HareChirp_SoundSet";
	}
};

/*
	The cheetah (tools/cheetah) is an animal on the wolf's graph with its own skeleton, clips and AI. Like the wolf's
	script it tells attackers where it can be hit and that it is a danger; caught and let go, it hisses and chirps
	instead of having no voice. The model stands 0.80 m at the shoulder; Cole found it too tall, so it is scaled to
	0.72 m, a middling cheetah, on server and client (the scale carries the clips' root motion, so the paws don't
	slide).
*/
class geb_Cheetah extends AnimalBase
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.9);
	}

	override void RegisterHitComponentsForAI()
	{
		m_DefaultHitComponent = "Zone_Chest";
		m_DefaultHitPositionComponent = "Pelvis";

		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Head", 2);
		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Neck", 65);
		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Chest", 50);
		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Legs", 75);
	}

	override bool IsDanger()
	{
		return true;
	}

	override string CaptureSound()
	{
		return "geb_Cheetah_Hiss_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_Cheetah_Chirp_SoundSet";
	}
};

/*
	The American bison (tools/bison) is an animal on the cow's class with its own skeleton, clips and AI. The cow's
	script gives it the cattle's bellow and moo when it is caught and let go; it grunts and snorts as a bison instead.
*/
class geb_Bison extends Animal_BosTaurus
{
	override string CaptureSound()
	{
		return "geb_Bison_Grunt_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_Bison_Snort_SoundSet";
	}
};

/*
	The water buffalo (tools/waterbuffalo) is an animal on the cow's class with its own skeleton, clips and AI, as
	the bison. Caught it grunts and let go it snorts, as a buffalo instead of the cattle's bellow and moo. The black
	river buffalo is the same animal in the other coat, on its own model; their cows are their bulls with slimmer
	horns and an udder, scaled to a cow's size on server and client (550 kg against the bull's 750: 0.92 of him; the
	scale carries the clips' root motion with it, as the bears').
*/
class geb_WaterBuffalo extends Animal_BosTaurus
{
	override string CaptureSound()
	{
		return "geb_WaterBuffalo_Grunt_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_WaterBuffalo_Snort_SoundSet";
	}
};

class geb_RiverBuffalo extends geb_WaterBuffalo
{
};

class geb_WaterBuffaloCow extends geb_WaterBuffalo
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.92);
	}
};

class geb_RiverBuffaloCow extends geb_RiverBuffalo
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.92);
	}
};
