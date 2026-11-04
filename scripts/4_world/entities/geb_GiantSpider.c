/*
	The giant spider (tools/spider): an AI from the wolf's (data/fauna/spider/config.cpp) that bites up close, and
	this script for what a wolf can't do:
	- The spit and the silk shot. While it hunts or faces someone off (its behaviour slot), it looks every half
	  second for the nearest player it can see SHOT_MIN-SHOT_MAX away. It stops, turns on them and sends the jump
	  command: the wolf graph's two jump slots are its two shots (tools/spider/export_anms.py), type 100 the spit
	  (venom leaves the fangs SPIT_AT into the clip), type 101 the silk (WEB_AT). The shot is aimed at where the
	  player's chest was when it left and flies at SPIT_SPEED / WEB_SPEED, so a player who moves can dodge it; when
	  it gets there, whoever is within HIT_RADIUS of that point is hit. The clients see it fly: the shot's start,
	  end and time are net-synced and each client flies a local prop (geb_SpiderVenomGlob, geb_SpiderSilkShot) and
	  plays the splash where it lands.
	- Venom: the flinch (CfgAmmo geb_SpiderVenomHit), VENOM_HEALTH health and VENOM_AGENTS of chemical poison (the
	  contamination stages: 1 from 1, 2 from 100, so a second spit before it wears off is serious).
	- Silk: the player drops what's in their hands, passes out (shock to 0) and wakes up wrapped
	  (geb_SpiderWebLocked in their hands, a RopeLocked: restrained; geb_SpiderWeb.c has the rest). At most one
	  webbed player per spider, at most one silk shot every WEB_EVERY seconds.
	- Feeding: when a webbed player has been bound FEED_AFTER seconds (the web item counts), the spider that webbed
	  them (or the nearest one within FEED_RANGE) walks to them, kills them and eats for EAT_TIME seconds.
*/
class geb_GiantSpider extends AnimalBase
{
	static const float SHOT_MIN = 5.0;			// m: closer than this it bites (its AI)
	static const float SHOT_MAX = 25.0;			// m: farther than this it doesn't shoot
	static const float SHOT_EVERY_MIN = 6.0;	// s between shots at the soonest ...
	static const float SHOT_EVERY_MAX = 10.0;	// ... and the latest
	static const float LOOK_EVERY = 0.5;		// s between looks for someone to shoot
	static const float CLIP_LEN = 1.7;			// s: the shot clips (51 frames at 30 fps)
	static const float SPIT_AT = 0.6;			// s into the spit clip the venom leaves (export_anms.py SPIT_AT f18)
	static const float WEB_AT = 0.7;			// s into the web clip the silk leaves (WEB_AT f21)
	static const float SPIT_SPEED = 20.0;		// m/s in flight
	static const float WEB_SPEED = 15.0;
	static const float HIT_RADIUS = 1.1;		// m from the aim point when the shot gets there: a hit
	static const float WEB_EVERY = 45.0;		// s from one silk shot to the next at the soonest
	static const float WEB_CHANCE = 0.35;		// chance a shot is silk once it may be
	static const float VENOM_HEALTH = 12.0;
	static const float VENOM_AGENTS = 60.0;
	static const float FEED_AFTER = 300.0;		// s bound before it comes to eat (geb_SpiderWeb.c counts)
	static const float FEED_RANGE = 300.0;		// m: a spider this far from a webbed player may come
	static const float FEED_REACH = 1.8;		// m: this close, it kills
	static const float FEED_GIVE_UP = 90.0;		// s walking without getting there: it gives up (tries again later)
	static const float EAT_TIME = 30.0;

	static const int SHOT_NONE = 0;
	static const int SHOT_SPIT = 1;
	static const int SHOT_WEB = 2;

	static ref array<geb_GiantSpider> s_GebAll;

	// server: the shot being made
	protected float m_GebShotT = -1;			// s into the shot clip, -1 when not shooting
	protected int m_GebShotKindNow;
	protected bool m_GebShotGone;
	protected float m_GebShotIn = 3;			// s to the next shot at the soonest
	protected float m_GebSinceWeb = 100;
	protected float m_GebLookIn;
	protected PlayerBase m_GebTarget;
	// server: the shot in flight
	protected float m_GebFlyLeft = -1;
	protected int m_GebFlyKind;
	protected vector m_GebFlyTo;
	// server: the webbed player and the meal
	protected PlayerBase m_GebVictim;
	protected PlayerBase m_GebMeal;
	protected int m_GebFeedState;				// 0 none, 1 walking to the meal, 2 eating
	protected float m_GebFeedT;
	// server: climbing (geb_GiantSpiderClimb.c)
	protected float m_GebClimbIn = 3;
	protected float m_GebAmbushIn = 200;
	protected bool m_GebClimbing;

	// synced to clients: the last shot (ShotId counts shots, so a new one shows once)
	protected int m_GebShotId;
	protected int m_GebShotKind;
	protected float m_GebAx;
	protected float m_GebAy;
	protected float m_GebAz;
	protected float m_GebBx;
	protected float m_GebBy;
	protected float m_GebBz;
	protected float m_GebShotDur;
	// client
	protected int m_GebShotIdSeen = -1;

	void geb_GiantSpider()
	{
		RegisterNetSyncVariableInt("m_GebShotId");
		RegisterNetSyncVariableInt("m_GebShotKind", 0, 2);
		RegisterNetSyncVariableFloat("m_GebAx");
		RegisterNetSyncVariableFloat("m_GebAy");
		RegisterNetSyncVariableFloat("m_GebAz");
		RegisterNetSyncVariableFloat("m_GebBx");
		RegisterNetSyncVariableFloat("m_GebBy");
		RegisterNetSyncVariableFloat("m_GebBz");
		RegisterNetSyncVariableFloat("m_GebShotDur");
	}

	override void EEInit()
	{
		super.EEInit();
		m_GebAmbushIn = Math.RandomFloat(120, 300);
		if (!s_GebAll)
			s_GebAll = new array<geb_GiantSpider>();
		s_GebAll.Insert(this);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (s_GebAll)
		{
			int i = s_GebAll.Find(this);
			if (i >= 0)
				s_GebAll.Remove(i);
		}
	}

	// the spider that will come for a player webbed by `webber` (null if it's gone): that one if it's alive and
	// near enough and not busy, else the nearest free one within FEED_RANGE
	static geb_GiantSpider GebFeeder(geb_GiantSpider webber, PlayerBase meal)
	{
		if (!s_GebAll || !meal)
			return null;
		vector at = meal.GetPosition();
		if (webber && webber.IsAlive() && !webber.GebIsBusy() && vector.Distance(webber.GetPosition(), at) <= geb_GiantSpider.FEED_RANGE)
			return webber;
		geb_GiantSpider best;
		float bestD = geb_GiantSpider.FEED_RANGE;
		foreach (geb_GiantSpider s : s_GebAll)
		{
			if (!s || !s.IsAlive() || s.GebIsBusy())
				continue;
			float d = vector.Distance(s.GetPosition(), at);
			if (d <= bestD)
			{
				bestD = d;
				best = s;
			}
		}
		return best;
	}

	bool GebIsBusy()
	{
		return m_GebFeedState != 0;
	}

	// server: go and eat this webbed player
	void GebFeedOn(PlayerBase meal)
	{
		if (!meal || m_GebFeedState != 0)
			return;
		m_GebMeal = meal;
		m_GebFeedState = 1;
		m_GebFeedT = 0;
	}

	// server, every frame
	override bool ModCommandHandlerBefore(float pDt, int pCurrentCommandID, bool pCurrentCommandFinished)
	{
		if (!g_Game.IsServer() || !IsAlive())
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		DayZAnimalInputController controller = GetInputController();
		if (!controller)
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);

		m_GebSinceWeb += pDt;
		if (m_GebFlyLeft >= 0)
		{
			m_GebFlyLeft -= pDt;
			if (m_GebFlyLeft < 0)
				GebLand();
		}
		if (m_GebVictim && (!m_GebVictim.IsAlive() || !geb_SpiderWebLocked.GebIsWebbed(m_GebVictim)))
			m_GebVictim = null;

		if (m_GebFeedState != 0)
		{
			GebFeedTick(controller, pDt);
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		}

		if (m_GebShotT < 0)
		{
			m_GebClimbIn -= pDt;
			if (m_GebClimbIn <= 0)
			{
				m_GebClimbIn = 1.0;
				if (GebThinkClimb(controller))
					return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
			}
			m_GebShotIn -= pDt;
			m_GebLookIn -= pDt;
			if (m_GebShotIn <= 0 && m_GebLookIn <= 0)
			{
				m_GebLookIn = LOOK_EVERY;
				if (GebMayShoot(controller))
				{
					PlayerBase who = GebTargetInRange();
					if (who)
						GebStartShot(controller, who);
				}
			}
			return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
		}

		m_GebShotT += pDt;
		controller.OverrideJump(false, 0, 0);
		controller.OverrideMovementSpeed(true, 0);
		float at = SPIT_AT;
		if (m_GebShotKindNow == SHOT_WEB)
			at = WEB_AT;
		if (m_GebShotT < at)
			GebFace(controller, m_GebTarget);
		if (!m_GebShotGone && m_GebShotT >= at)
		{
			m_GebShotGone = true;
			GebFire();
		}
		if (m_GebShotT >= CLIP_LEN)
		{
			m_GebShotT = -1;
			m_GebTarget = null;
			controller.OverrideMovementSpeed(false, 0);
			controller.OverrideHeading(false, 0);
		}
		return super.ModCommandHandlerBefore(pDt, pCurrentCommandID, pCurrentCommandFinished);
	}

	// up a wall (geb_GiantSpiderClimb.c): after a player out of reach above it, now and then to hang in wait, or out
	// of reach when scared; true when it has become the climbing spider
	protected bool GebThinkClimb(DayZAnimalInputController controller)
	{
		if (m_GebClimbing)
			return true;
		int slot = controller.GetBehaviourSlot();
		vector here = GetPosition();
		geb_SpiderWall wall;
		if (GebMayShoot(controller))
		{
			PlayerBase up = GebPlayerAbove();
			if (!up)
				return false;
			vector to = up.GetPosition() - here;
			to[1] = 0;
			wall = geb_GiantSpiderClimb.GebFindWall(here, to, Math.Min(to.Length() + 1.0, 8.0), 2.0, this);
			if (!wall)
			{
				m_GebClimbIn = 3.0;
				return false;
			}
			return GebClimb(geb_GiantSpiderClimb.MODE_HUNT, wall, up);
		}
		if (slot == DayZAnimalBehaviourSlot.SCARED)
		{
			wall = geb_GiantSpiderClimb.GebWallAround(here, 6.0, 3.0, this);
			if (!wall)
			{
				m_GebClimbIn = 5.0;
				return false;
			}
			return GebClimb(geb_GiantSpiderClimb.MODE_ESCAPE, wall, null);
		}
		if (slot >= DayZAnimalBehaviourSlot.CALM && slot <= DayZAnimalBehaviourSlot.CALM_TRAVELLING)
		{
			m_GebAmbushIn -= 1.0;
			if (m_GebAmbushIn > 0)
				return false;
			m_GebAmbushIn = Math.RandomFloat(120, 300);
			if (Math.RandomFloat(0, 1) > 0.5)
				return false;
			wall = geb_GiantSpiderClimb.GebWallAround(here, 8.0, 3.5, this);
			if (!wall)
				return false;
			return GebClimb(geb_GiantSpiderClimb.MODE_AMBUSH, wall, null);
		}
		return false;
	}

	protected bool GebClimb(int mode, geb_SpiderWall wall, PlayerBase target)
	{
		if (m_GebFeedState != 0 || !IsAlive())
			return false;
		if (!geb_GiantSpiderClimb.GebFrom(this, mode, wall, target))
			return false;
		m_GebClimbing = true;
		return true;
	}

	// the nearest player it is after who is up out of its reach: 2.5 m or more above its ground, within 30 m across
	protected PlayerBase GebPlayerAbove()
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		vector here = GetPosition();
		PlayerBase best;
		float bestD = 30.0;
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent() || p.IsUnconscious() || p.IsRestrained())
				continue;
			vector at = p.GetPosition();
			if (at[1] - here[1] < 2.5)
				continue;
			vector flat = Vector(at[0] - here[0], 0, at[2] - here[2]);
			float d = flat.Length();
			if (d < bestD)
			{
				bestD = d;
				best = p;
			}
		}
		return best;
	}

	// only while it is after someone
	protected bool GebMayShoot(DayZAnimalInputController controller)
	{
		int slot = controller.GetBehaviourSlot();
		return slot == DayZAnimalBehaviourSlot.HUNTING || slot == DayZAnimalBehaviourSlot.SIEGE || slot == DayZAnimalBehaviourSlot.ENRAGED || slot == DayZAnimalBehaviourSlot.ENRAGED_TARGETLOST;
	}

	protected void GebStartShot(DayZAnimalInputController controller, PlayerBase who)
	{
		m_GebTarget = who;
		m_GebShotT = 0;
		m_GebShotGone = false;
		m_GebShotIn = Math.RandomFloat(SHOT_EVERY_MIN, SHOT_EVERY_MAX);
		m_GebShotKindNow = SHOT_SPIT;
		if (!m_GebVictim && m_GebSinceWeb >= WEB_EVERY && Math.RandomFloat(0, 1) < WEB_CHANCE)
			m_GebShotKindNow = SHOT_WEB;
		GebFace(controller, who);
		controller.OverrideMovementSpeed(true, 0);
		if (m_GebShotKindNow == SHOT_WEB)
		{
			m_GebSinceWeb = 0;
			controller.OverrideJump(true, 101, 0);
		}
		else
		{
			controller.OverrideJump(true, 100, 0);
		}
	}

	// turns its front on someone (the entity's yaw)
	protected void GebFace(DayZAnimalInputController controller, EntityAI who)
	{
		if (!who)
			return;
		vector to = who.GetPosition() - GetPosition();
		to[1] = 0;
		if (to.Length() < 0.01)
			return;
		float yaw = to.VectorToAngles()[0];
		if (yaw > 180)
			yaw = yaw - 360;
		controller.OverrideHeading(true, yaw * Math.DEG2RAD);
	}

	// where its shots leave: between the fangs
	protected vector GebMouth()
	{
		int bone = GetBoneIndexByName("Tongue1");
		if (bone >= 0)
			return GetBonePositionWS(bone);
		return ModelToWorld("0 0.55 1.1");
	}

	static vector GebChest(PlayerBase p)
	{
		int bone = p.GetBoneIndexByName("Spine3");
		if (bone >= 0)
			return p.GetBonePositionWS(bone);
		return p.GetPosition() + "0 1.3 0";
	}

	protected bool GebCanSee(PlayerBase p, vector from, vector to)
	{
		vector hitPos;
		vector hitDir;
		int hitComp;
		set<Object> hit = new set<Object>();
		if (!DayZPhysics.RaycastRV(from, to, hitPos, hitDir, hitComp, hit, this, p, false, false, ObjIntersectFire))
			return true;
		foreach (Object o : hit)
		{
			if (o && o != this && o != p)
				return false;
		}
		return vector.Distance(hitPos, to) < 0.5;
	}

	// a player it can shoot at: alive, on foot, awake, not bound, SHOT_MIN-SHOT_MAX away and in sight; the nearest
	protected PlayerBase GebTargetInRange()
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		vector here = GetPosition();
		vector mouth = GebMouth();
		PlayerBase best;
		float bestD = SHOT_MAX;
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent() || p.IsUnconscious() || p.IsRestrained())
				continue;
			float dist = vector.Distance(p.GetPosition(), here);
			if (dist < SHOT_MIN || dist > bestD)
				continue;
			if (!GebCanSee(p, mouth, GebChest(p)))
				continue;
			bestD = dist;
			best = p;
		}
		return best;
	}

	// the shot leaves: aimed at where their chest is now, and sent to the clients
	protected void GebFire()
	{
		PlayerBase p = m_GebTarget;
		if (!p || !p.IsAlive())
			return;
		vector from = GebMouth();
		vector to = GebChest(p);
		float speed = SPIT_SPEED;
		if (m_GebShotKindNow == SHOT_WEB)
			speed = WEB_SPEED;
		float dur = vector.Distance(from, to) / speed;
		m_GebFlyKind = m_GebShotKindNow;
		m_GebFlyTo = to;
		m_GebFlyLeft = dur;

		m_GebShotId++;
		m_GebShotKind = m_GebShotKindNow;
		m_GebAx = from[0];
		m_GebAy = from[1];
		m_GebAz = from[2];
		m_GebBx = to[0];
		m_GebBy = to[1];
		m_GebBz = to[2];
		m_GebShotDur = dur;
		SetSynchDirty();
	}

	// the shot gets there: the nearest player within HIT_RADIUS of the aim point is hit
	protected void GebLand()
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		PlayerBase hit;
		float bestD = HIT_RADIUS;
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent() || geb_SpiderWebLocked.GebIsWebbed(p))
				continue;
			float d = vector.Distance(GebChest(p), m_GebFlyTo);
			float dFeet = vector.Distance(p.GetPosition() + "0 0.6 0", m_GebFlyTo);
			d = Math.Min(d, dFeet);
			if (d <= bestD)
			{
				bestD = d;
				hit = p;
			}
		}
		if (!hit)
			return;
		if (m_GebFlyKind == SHOT_WEB)
			GebWeb(hit);
		else
			GebVenom(hit);
	}

	protected void GebVenom(PlayerBase p)
	{
		p.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, "Torso", "geb_SpiderVenomHit", "0 1.3 0", 1.0);
		p.AddHealth("", "Health", -VENOM_HEALTH);
		p.InsertAgent(eAgents.CHEMICAL_POISON, VENOM_AGENTS);
	}

	// drops what's in their hands, knocks them out and, a moment later, wraps them
	protected void GebWeb(PlayerBase p)
	{
		if (p.IsRestrained() || m_GebVictim)
			return;
		p.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, "Torso", "geb_SpiderWebHit", "0 1.3 0", 1.0);
		EntityAI inHands = p.GetHumanInventory().GetEntityInHands();
		if (inHands)
			p.ServerDropEntity(inHands);
		p.SetHealth("", "Shock", 0);
		m_GebVictim = p;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebWrap, 400, false, p);
	}

	protected void GebWrap(PlayerBase p)
	{
		if (!p || !p.IsAlive() || p.IsRestrained())
		{
			m_GebVictim = null;
			return;
		}
		EntityAI inHands = p.GetHumanInventory().GetEntityInHands();
		if (inHands)
		{
			p.ServerDropEntity(inHands);
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebWrap, 400, false, p);
			return;
		}
		geb_SpiderWebLocked web = geb_SpiderWebLocked.Cast(p.GetHumanInventory().CreateInHands("geb_SpiderWebLocked"));
		if (web)
			web.GebSetSpider(this);
		else
			m_GebVictim = null;
	}

	// walks to the meal, kills it, eats
	protected void GebFeedTick(DayZAnimalInputController controller, float pDt)
	{
		m_GebFeedT += pDt;
		PlayerBase meal = m_GebMeal;
		if (m_GebFeedState == 1)
		{
			if (!meal || !meal.IsAlive() || !geb_SpiderWebLocked.GebIsWebbed(meal) || m_GebFeedT > FEED_GIVE_UP)
			{
				GebFeedEnd(controller);
				return;
			}
			GebFace(controller, meal);
			float dist = vector.Distance(GetPosition(), meal.GetPosition());
			if (dist > FEED_REACH)
			{
				float speed = 1.6;
				if (dist < 5)
					speed = 0.8;
				controller.OverrideMovementSpeed(true, speed);
				return;
			}
			controller.OverrideMovementSpeed(true, 0);
			meal.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, "Torso", "geb_SpiderBite", "0 1.0 0", 1.0);
			meal.SetHealth("", "Health", 0);
			m_GebFeedState = 2;
			m_GebFeedT = 0;
			return;
		}
		// eating
		controller.OverrideMovementSpeed(true, 0);
		controller.OverrideBehaviourSlot(true, DayZAnimalBehaviourSlot.EATING);
		controller.OverrideBehaviourAction(true, DayZAnimalBehaviourAction.EATING_INPUT);
		if (m_GebFeedT >= EAT_TIME)
			GebFeedEnd(controller);
	}

	protected void GebFeedEnd(DayZAnimalInputController controller)
	{
		m_GebFeedState = 0;
		m_GebMeal = null;
		controller.OverrideMovementSpeed(false, 0);
		controller.OverrideHeading(false, 0);
		controller.OverrideBehaviourSlot(false, 0);
		controller.OverrideBehaviourAction(false, 0);
	}

	// clients: a new shot flies
	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		if (g_Game.IsDedicatedServer())
			return;
		if (m_GebShotIdSeen < 0)
		{
			// first sync after it streamed in: don't replay an old shot
			m_GebShotIdSeen = m_GebShotId;
			return;
		}
		if (m_GebShotId == m_GebShotIdSeen)
			return;
		m_GebShotIdSeen = m_GebShotId;
		if (m_GebShotKind == SHOT_NONE)
			return;
		vector a = Vector(m_GebAx, m_GebAy, m_GebAz);
		vector b = Vector(m_GebBx, m_GebBy, m_GebBz);
		geb_SpiderShotFxQueue.Fly(m_GebShotKind, a, b, m_GebShotDur);
	}
};

// clients: the shots in flight, each a local prop flown along a shallow arc, with its splash where it lands
class geb_SpiderShotFxQueue
{
	static ref geb_SpiderShotFxQueue s_GebIt;

	protected ref array<ref geb_SpiderShotFx> m_Live = new array<ref geb_SpiderShotFx>();

	static void Fly(int kind, vector from, vector to, float dur)
	{
		if (!s_GebIt)
			s_GebIt = new geb_SpiderShotFxQueue();
		s_GebIt.Add(new geb_SpiderShotFx(kind, from, to, dur));
	}

	void Add(geb_SpiderShotFx fx)
	{
		m_Live.Insert(fx);
		if (m_Live.Count() == 1)
			g_Game.GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Insert(this.Tick);
	}

	void Tick(float dt)
	{
		for (int i = m_Live.Count() - 1; i >= 0; i--)
		{
			if (!m_Live[i].Step(dt))
				m_Live.Remove(i);
		}
		if (m_Live.Count() == 0)
			g_Game.GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Remove(this.Tick);
	}
};

class geb_SpiderShotFx
{
	protected int m_Kind;
	protected vector m_From;
	protected vector m_To;
	protected float m_Dur;
	protected float m_T;
	protected Object m_Prop;

	void geb_SpiderShotFx(int kind, vector from, vector to, float dur)
	{
		m_Kind = kind;
		m_From = from;
		m_To = to;
		m_Dur = Math.Max(dur, 0.05);
		string cls = "geb_SpiderVenomGlob";
		if (kind == geb_GiantSpider.SHOT_WEB)
			cls = "geb_SpiderSilkShot";
		m_Prop = g_Game.CreateObjectEx(cls, from, ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN);
	}

	void ~geb_SpiderShotFx()
	{
		if (m_Prop)
			m_Prop.Delete();
	}

	protected vector At(float t)
	{
		float k = Math.Clamp(t / m_Dur, 0, 1);
		vector p = m_From + (m_To - m_From) * k;
		float arc = vector.Distance(m_From, m_To) * 0.05 * 4 * k * (1 - k);
		p[1] = p[1] + arc;
		return p;
	}

	// false when it has landed
	bool Step(float dt)
	{
		m_T += dt;
		if (m_T >= m_Dur)
		{
			int particle = ParticleList.GEB_SPIDER_VENOM_HIT;
			string sound = "geb_GiantSpider_VenomHit_SoundSet";
			if (m_Kind == geb_GiantSpider.SHOT_WEB)
			{
				particle = ParticleList.GEB_SPIDER_WEB_HIT;
				sound = "geb_GiantSpider_WebHit_SoundSet";
			}
			ParticleManager.GetInstance().PlayInWorld(particle, m_To);
			EffectSound hitSound = SEffectManager.PlaySound(sound, m_To);
			if (hitSound)
				hitSound.SetAutodestroy(true);
			if (m_Prop)
			{
				m_Prop.Delete();
				m_Prop = null;
			}
			return false;
		}
		if (m_Prop)
		{
			vector p = At(m_T);
			vector ahead = At(m_T + 0.05) - p;
			m_Prop.SetPosition(p);
			if (ahead.Length() > 0.001)
				m_Prop.SetDirection(ahead.Normalized());
		}
		return true;
	}
};
