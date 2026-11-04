/*
	The crabs (tools/crab): Gebsfish's red king crab and snow crab as live animals, on the chickens' AI graph with their
	own clips (walking sideways, feeding claw to mouth, the threat display, scuttling off). Gebsfish keeps its crabs as
	catches; these are geb_KingCrabLive and geb_SnowCrabLive.
	- The pinch: a player who comes within 2 m gets pinched. The server turns the crab's claws on them (its front is the
	  entity's right side: a crab walks sideways, so the AI moves it along its left) and sends the jump command; the
	  chickens' graph plays one jump clip for any jump, and the crab's jump clip is the pinch: it rears, lunges and
	  snaps both claws shut 20 frames in (PINCH_AT). Then, if the player is still in reach, the pinch lands: a hit on
	  a foot (CfgAmmo geb_CrabPinch: the flinch, the foot's wear, boots soften it) and 5 health off. At most one pinch
	  every PINCH_EVERY seconds; the AI has the crab back when the clip is over.
	- geb_CrabSpawner keeps a few crabs on the beaches near players: small groups of one kind, on sand or shingle within
	  a few metres of the sea, out of sight of the player; it takes away crabs nobody is near.
*/
class geb_KingCrabLive extends AnimalBase
{
	static const float PINCH_RANGE = 2.0;		// m: this close, it pinches
	static const float PINCH_REACH = 2.4;		// ... and the pinch lands if they're still this close when it snaps
	static const float PINCH_AT = 0.667;		// s into the clip the claws snap shut (tools/crab/export_anms.py PINCH_SNAP)
	static const float PINCH_LEN = 1.9;			// s: the clip (the chickens' jump slot, 57 frames)
	static const float PINCH_EVERY = 2.5;		// s from one pinch to the next at the soonest
	static const float PINCH_HEALTH = 5.0;		// health a pinch takes
	static const float LOOK_EVERY = 0.25;		// s between looks for someone in reach

	protected float m_GebPinchT = -1;			// s into the pinch, -1 when not pinching
	protected float m_GebSincePinch = 100;
	protected float m_GebLookIn;
	protected bool m_GebLanded;
	protected PlayerBase m_GebTarget;

	override void EEInit()
	{
		super.EEInit();
		if (g_Game.IsServer())
			geb_CrabSpawner.Add(this);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (g_Game.IsServer())
			geb_CrabSpawner.Remove(this);
	}

	// server, every frame: looks for a player in reach, and runs the pinch
	override bool ModCommandHandlerBefore(float pDt, int pCurrentCommandID, bool pCurrentCommandFinished)
	{
		if (!g_Game.IsServer() || !IsAlive())
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		DayZAnimalInputController controller = GetInputController();
		if (!controller)
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		m_GebSincePinch += pDt;
		if (m_GebPinchT < 0)
		{
			m_GebLookIn -= pDt;
			if (m_GebLookIn <= 0 && m_GebSincePinch >= PINCH_EVERY)
			{
				m_GebLookIn = LOOK_EVERY;
				PlayerBase who = GebPlayerInReach(PINCH_RANGE);
				if (who)
				{
					m_GebTarget = who;
					m_GebPinchT = 0;
					m_GebSincePinch = 0;
					m_GebLanded = false;
					GebFace(controller);
					controller.OverrideMovementSpeed(true, 0);
					controller.OverrideJump(true, 101, 0);
				}
			}
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		}
		m_GebPinchT += pDt;
		controller.OverrideJump(false, 0, 0);
		controller.OverrideMovementSpeed(true, 0);
		if (m_GebPinchT < PINCH_AT)
			GebFace(controller);
		if (!m_GebLanded && m_GebPinchT >= PINCH_AT)
		{
			m_GebLanded = true;
			GebLand();
		}
		if (m_GebPinchT >= PINCH_LEN)
		{
			m_GebPinchT = -1;
			m_GebTarget = null;
			controller.OverrideMovementSpeed(false, 0);
			controller.OverrideHeading(false, 0);
		}
		return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
	}

	// the claws (its front, the entity's right side) turned on the target
	protected void GebFace(DayZAnimalInputController controller)
	{
		if (!m_GebTarget)
			return;
		vector to = m_GebTarget.GetPosition() - GetPosition();
		float yaw = Math.Atan2(to[0], to[2]) * Math.RAD2DEG - 90.0;
		controller.OverrideHeading(true, yaw * Math.DEG2RAD);
	}

	protected void GebLand()
	{
		PlayerBase p = m_GebTarget;
		if (!p || !p.IsAlive() || p.GetParent())
			return;
		vector d = p.GetPosition() - GetPosition();
		if (Math.AbsFloat(d[1]) > 1.2)
			return;
		d[1] = 0;
		if (d.Length() > PINCH_REACH)
			return;
		string zone = "LeftFoot";
		if (Math.RandomInt(0, 2) == 1)
			zone = "RightFoot";
		p.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, zone, "geb_CrabPinch", "0 0.05 0", 1.0);
		p.AddHealth("", "Health", -PINCH_HEALTH);
	}

	// the nearest player on foot within `range` (across the ground, and not far above or below)
	protected PlayerBase GebPlayerInReach(float range)
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		vector here = GetPosition();
		PlayerBase best;
		float bestD = range;
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent())
				continue;
			vector d = p.GetPosition() - here;
			if (Math.AbsFloat(d[1]) > 1.2)
				continue;
			d[1] = 0;
			float dist = d.Length();
			if (dist <= bestD)
			{
				bestD = dist;
				best = p;
			}
		}
		return best;
	}
};

class geb_SnowCrabLive extends geb_KingCrabLive
{
};

// How many crabs (CrabsMaxOnServer, CrabsMaxNearPlayer within NEAR of a player), how often it looks
// (CrabsCheckSeconds) and the switch (CrabsEnabled) are the server's settings (geb_GebsAnimalsSettings).
class geb_CrabSpawner
{
	static const float NEAR = 150.0;
	static const float GONE = 350.0;		// nobody within this: it goes (dead ones too)

	static ref array<EntityAI> s_GebAll;

	static void Start()
	{
		if (!g_Game.IsServer())
			return;
		geb_GebsAnimalsSettings settings = geb_GebsAnimalsConfig.Get();
		if (!settings.CrabsEnabled)
			return;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(Tick, settings.CrabsCheckSeconds * 1000, true);
	}

	static void Add(EntityAI crab)
	{
		if (!s_GebAll)
			s_GebAll = new array<EntityAI>();
		s_GebAll.Insert(crab);
	}

	static void Remove(EntityAI crab)
	{
		if (!s_GebAll)
			return;
		int i = s_GebAll.Find(crab);
		if (i >= 0)
			s_GebAll.Remove(i);
	}

	static int Count(vector pos, float radius)
	{
		if (!s_GebAll)
			return 0;
		int n = 0;
		foreach (EntityAI crab : s_GebAll)
		{
			if (crab && (radius <= 0 || vector.Distance(crab.GetPosition(), pos) <= radius))
				n++;
		}
		return n;
	}

	static float NearestPlayer(vector pos)
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		float best = 100000;
		foreach (Man man : players)
		{
			if (man)
				best = Math.Min(best, vector.Distance(man.GetPosition(), pos));
		}
		return best;
	}

	static void Tick()
	{
		// crabs nobody is near go
		if (s_GebAll)
		{
			array<EntityAI> gone = new array<EntityAI>();
			foreach (EntityAI crab : s_GebAll)
			{
				if (crab && NearestPlayer(crab.GetPosition()) > GONE)
					gone.Insert(crab);
			}
			foreach (EntityAI g : gone)
				g.Delete();
		}
		geb_GebsAnimalsSettings settings = geb_GebsAnimalsConfig.Get();
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		int checked = 0;
		foreach (Man man : players)
		{
			if (!man || checked >= 4)
				continue;
			if (Math.RandomFloat(0, 1) < 0.5)
				continue;
			checked++;
			vector pos = man.GetPosition();
			if (Count(pos, 0) >= settings.CrabsMaxOnServer || Count(pos, NEAR) >= settings.CrabsMaxNearPlayer)
				continue;
			vector spot;
			if (FindShore(pos, spot))
				SpawnGroup(spot);
		}
	}

	static float Depth(float x, float z)
	{
		float ground = g_Game.SurfaceY(x, z);
		return Math.Max(0, g_Game.GetWaterDepth(Vector(x, ground, z)));
	}

	// a spot on the shore 30-140 m from `around`: dry, gentle ground at most 3 m above the sea, the sea within 8 m,
	// no player within 25 m
	static bool FindShore(vector around, out vector spot)
	{
		float sea = g_Game.SurfaceGetSeaLevel();
		for (int i = 0; i < 24; i++)
		{
			float a = Math.RandomFloat(0, Math.PI2);
			float dist = Math.RandomFloat(30, 140);
			float x = around[0] + Math.Sin(a) * dist;
			float z = around[2] + Math.Cos(a) * dist;
			float y = g_Game.SurfaceY(x, z);
			if (Depth(x, z) > 0.02 || y - sea > 3.0 || y < sea - 0.2)
				continue;
			vector n = g_Game.SurfaceGetNormal(x, z);
			if (n[1] < 0.85)
				continue;
			bool shore = false;
			for (int k = 0; k < 8 && !shore; k++)
			{
				float b = k * Math.PI2 / 8;
				for (float r = 2; r <= 8; r += 2)
				{
					float qx = x + Math.Sin(b) * r;
					float qz = z + Math.Cos(b) * r;
					if (g_Game.SurfaceIsSea(qx, qz) && Depth(qx, qz) > 0.3)
					{
						shore = true;
						break;
					}
				}
			}
			if (!shore)
				continue;
			vector p = Vector(x, y, z);
			if (NearestPlayer(p) < 25)
				continue;
			spot = p;
			return true;
		}
		return false;
	}

	// 1-3 crabs of one kind round the spot, on dry ground
	static void SpawnGroup(vector spot)
	{
		string cls = "geb_KingCrabLive";
		if (Math.RandomFloat(0, 1) < 0.5)
			cls = "geb_SnowCrabLive";
		int n = Math.RandomIntInclusive(1, 3);
		for (int i = 0; i < n; i++)
		{
			float a = Math.RandomFloat(0, Math.PI2);
			float r = Math.RandomFloat(0, 3);
			float x = spot[0] + Math.Sin(a) * r;
			float z = spot[2] + Math.Cos(a) * r;
			if (Depth(x, z) > 0.02)
				continue;
			vector p = Vector(x, g_Game.SurfaceY(x, z), z);
			EntityAI crab = EntityAI.Cast(g_Game.CreateObjectEx(cls, p, ECE_PLACE_ON_SURFACE | ECE_INITAI));
			if (crab)
				crab.SetOrientation(Vector(Math.RandomFloat(0, 360), 0, 0));
		}
	}
};
