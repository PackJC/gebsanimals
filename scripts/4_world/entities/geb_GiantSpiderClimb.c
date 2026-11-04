/*
	The giant spider on walls (tools/spider/climb.py, build_climb.py). DayZ's animal AI walks only on the navmesh, so
	a climbing spider is a scripted object, as a swimming sea lion is (geb_SeaLion.c): geb_GiantSpider hands over to
	a geb_GiantSpiderClimb, a networked item nobody sees, and each client draws a local geb_GiantSpiderClimbLook (the
	spider's own model), placed every frame with its up the wall's outward normal and its legs turned on the model's
	user sources (climb.py's tetrapod gait, mirrored in GebGait). Back on the ground it becomes the animal again.

	Why it climbs (geb_GiantSpider.GebThinkClimb, server):
	- HUNT: it is after a player who is up out of its reach (a roof, a wall top, a rock: more than 2.5 m above it)
	  and a wall between them is within 8 m: it runs to the wall's foot, climbs it, comes over the top, crawls to
	  them and bites (geb_SpiderBite) every STAND_TIME; if they get down, it leaps down on them (when it can see
	  them); lost, it goes back the way it came. With no top to the wall (a tree, a tower), it clings there instead.
	- AMBUSH: calm, now and then (AMBUSH_EVERY), it climbs a wall within 8 m that is at least 3.5 m high, hangs
	  head down 2.5-5 m up for 1-3 minutes and leaps on a player who comes within LEAP_REACH below it.
	- ESCAPE: scared, with a wall within 6 m, it climbs out of reach and clings 30-60 s.
	Every move is a segment the server sends to the clients once (A, B, C, how long, a seed, flags); both work out
	where it is from it. A shot is checked against where its body is (modded Weapon_Base: the engine can't find a
	scripted object); melee can't reach it until it is back on the ground. Killed, it falls and lies there as a dead
	spider to skin. Nobody within 250 m for a minute, or the server restarting, and it is the animal on the ground.
*/
class geb_SpiderWall
{
	vector m_Foot;			// on the ground, FOOT_OFF out from the wall's foot
	vector m_Normal;		// the wall's outward normal (across the ground)
	vector m_Base;			// the wall's surface at its foot (ground height)
	float m_Height;			// how high the wall goes up from the ground (m)
	bool m_HasTop;
	vector m_Top;			// where it stands on the top, over the edge

	// a point on the wall's face `h` metres up
	vector At(float h)
	{
		return m_Base + m_Normal * 0.02 + Vector(0, h, 0);
	}
};

class geb_GiantSpiderClimb extends ItemBase
{
	static const int SEG_UP = 1;		// A the foot on the ground, B on the wall, C the normal
	static const int SEG_DOWN = 2;		// A on the wall, B the foot, C the normal
	static const int SEG_CLING = 3;		// at A on the wall, C the normal; flag 1: head down
	static const int SEG_OVER = 4;		// A on the wall below the edge, B on the top, C the normal
	static const int SEG_EDGE = 5;		// A on the top, B on the wall below the edge, C the normal
	static const int SEG_CRAWL = 6;		// A to B on a top (or the ground)
	static const int SEG_STAND = 7;		// at A, facing C; flag 4: it bites
	static const int SEG_LEAP = 8;		// A to B through the air, C its up at the start; flag 4: it bites on landing
	static const int SEG_FALL = 9;		// dead, A to B (the ground under it), C its up at the start

	static const int MODE_HUNT = 1;
	static const int MODE_AMBUSH = 2;
	static const int MODE_ESCAPE = 3;

	static const float FOOT_OFF = 0.55;		// m out from the wall where its origin stands on the ground
	static const float TURN = 0.6;			// s to turn from the ground onto the wall (and back)
	static const float CLIMB_SPEED = 1.1;	// m/s up a wall
	static const float DOWN_SPEED = 1.0;
	static const float CRAWL_SPEED = 1.8;	// on a top
	static const float RUN_SPEED = 3.0;		// to a wall's foot
	static const float STRIDE = 0.42;		// m a gait cycle (climb.py STRIDE)
	static const float BITE_REACH = 2.4;	// m: within this of it, a bite lands
	static const float STAND_TIME = 1.4;	// s a bite takes
	static const float LEAP_REACH = 14.0;	// m across the ground it leaps at most
	static const float SYNC_EVERY = 0.5;
	static const float BODY_REAR = -0.75;	// the shot check's capsule along its middle, 0.35 m up: rear, front, radius
	static const float BODY_FRONT = 0.25;
	static const float BODY_RADIUS = 0.35;

	// the model.cfg user sources, -1..1 (climb.py CHANNELS: the script sets phase (value + 1) / 2)
	static ref array<string> s_GebSources;
	static ref array<geb_GiantSpiderClimb> s_GebAll;

	// the segment (synchronised)
	protected int m_GebSegId;
	protected int m_GebSegType;
	protected float m_GebAx;
	protected float m_GebAy;
	protected float m_GebAz;
	protected float m_GebBx;
	protected float m_GebBy;
	protected float m_GebBz;
	protected float m_GebCx;
	protected float m_GebCy;
	protected float m_GebCz;
	protected float m_GebSegDur;
	protected int m_GebSegSeed;
	protected int m_GebSegFlags;
	protected float m_GebSegClock;
	protected int m_GebHurtId;				// counts hits, for the clients' hurt sound

	// both sides
	protected float m_GebT;
	protected int m_GebSeenId = -1;
	protected bool m_GebFrameOn;
	protected vector m_GebPos;
	protected vector m_GebFwd;
	protected vector m_GebUp;
	protected ref array<float> m_GebCh;

	// server
	protected int m_GebMode;
	protected ref geb_SpiderWall m_GebWall;
	protected PlayerBase m_GebTarget;
	protected float m_GebHealth = -1;
	protected float m_GebHeadHealth = -1;
	protected float m_GebSyncIn;
	protected float m_GebThinkIn;
	protected float m_GebQuietFor;
	protected float m_GebWaitFor;			// on a top with the target out of reach: how long it has waited
	protected bool m_GebOnTop;
	protected bool m_GebGone;

	// clients
	protected EntityAI m_GebLook;
	protected float m_GebTurn = 1;
	protected int m_GebHurtSeen = -1;
	protected int m_GebSoundSeg = -1;

	void geb_GiantSpiderClimb()
	{
		RegisterNetSyncVariableInt("m_GebSegId");
		RegisterNetSyncVariableInt("m_GebSegType", 0, 15);
		RegisterNetSyncVariableFloat("m_GebAx");
		RegisterNetSyncVariableFloat("m_GebAy");
		RegisterNetSyncVariableFloat("m_GebAz");
		RegisterNetSyncVariableFloat("m_GebBx");
		RegisterNetSyncVariableFloat("m_GebBy");
		RegisterNetSyncVariableFloat("m_GebBz");
		RegisterNetSyncVariableFloat("m_GebCx");
		RegisterNetSyncVariableFloat("m_GebCy");
		RegisterNetSyncVariableFloat("m_GebCz");
		RegisterNetSyncVariableFloat("m_GebSegDur");
		RegisterNetSyncVariableInt("m_GebSegSeed");
		RegisterNetSyncVariableInt("m_GebSegFlags", 0, 15);
		RegisterNetSyncVariableFloat("m_GebSegClock");
		RegisterNetSyncVariableInt("m_GebHurtId");
		m_GebCh = new array<float>();
		GebSources();
		for (int i = 0; i < s_GebSources.Count(); i++)
			m_GebCh.Insert(0);
	}

	void ~geb_GiantSpiderClimb()
	{
		GebStopFrames();
	}

	static array<string> GebSources()
	{
		if (!s_GebSources)
		{
			s_GebSources = new array<string>();
			TStringArray legs = {"L1", "L2", "L3", "L4", "R1", "R2", "R3", "R4"};
			foreach (string leg : legs)
			{
				s_GebSources.Insert(leg + "_swing");
				s_GebSources.Insert(leg + "_lift");
				s_GebSources.Insert(leg + "_knee");
			}
			s_GebSources.Insert("abdomen");
			s_GebSources.Insert("fangs");
		}
		return s_GebSources;
	}

	override void EEInit()
	{
		super.EEInit();
		if (!s_GebAll)
			s_GebAll = new array<geb_GiantSpiderClimb>();
		s_GebAll.Insert(this);
		if (g_Game.IsServer())
		{
			m_GebThinkIn = 0.3;
			// made by hand or loaded after a restart, with nothing to do: the spider on the ground again
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebBootstrap, 500, false);
		}
		GebStartFrames();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		GebStopFrames();
		GebDropLook();
		if (s_GebAll)
		{
			int i = s_GebAll.Find(this);
			if (i >= 0)
				s_GebAll.Remove(i);
		}
		if (g_Game && g_Game.IsServer())
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebBootstrap);
	}

	override bool IsInventoryVisible()
	{
		return false;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool IsTakeable()
	{
		return false;
	}

	protected void GebStartFrames()
	{
		if (m_GebFrameOn)
			return;
		m_GebFrameOn = true;
		g_Game.GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Insert(GebFrame);
	}

	protected void GebStopFrames()
	{
		if (!m_GebFrameOn)
			return;
		m_GebFrameOn = false;
		if (g_Game)
			g_Game.GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebFrame);
	}

	// ---------------------------------------------------------------------------------------------------------------
	// walls (server): what's in front of it, how high it goes, and whether it has a top to stand on
	// ---------------------------------------------------------------------------------------------------------------

	// something it can't climb: people, animals, vehicles, items
	static bool GebNotAWall(Object o)
	{
		if (!o)
			return false;
		return o.IsInherited(Man) || o.IsInherited(DayZCreature) || o.IsInherited(Transport) || o.IsInherited(ItemBase);
	}

	// a ray (no people, animals or items in the way counted): its hit and the surface's normal
	static bool GebRay(vector from, vector to, Object ignore, out vector hit, out vector normal)
	{
		int comp;
		set<Object> objs = new set<Object>();
		if (!DayZPhysics.RaycastRV(from, to, hit, normal, comp, objs, ignore, null, false, false, ObjIntersectGeom))
			return false;
		foreach (Object o : objs)
		{
			if (geb_GiantSpiderClimb.GebNotAWall(o))
				return false;
		}
		vector dir = to - from;
		if (vector.Dot(normal, dir) > 0)
			normal = normal * -1;
		return true;
	}

	// a wall `maxDist` or nearer from `from` along `dir` (across the ground), at least `minHeight` high
	static geb_SpiderWall GebFindWall(vector from, vector dir, float maxDist, float minHeight, Object ignore)
	{
		dir[1] = 0;
		if (dir.Length() < 0.01)
			return null;
		dir = dir.Normalized();
		float groundY = g_Game.SurfaceY(from[0], from[2]);
		vector eye = Vector(from[0], groundY + 0.6, from[2]);
		vector hit;
		vector n;
		if (!geb_GiantSpiderClimb.GebRay(eye, eye + dir * maxDist, ignore, hit, n))
			return null;
		if (Math.AbsFloat(n[1]) > 0.35)
			return null;
		n[1] = 0;
		n = n.Normalized();
		geb_SpiderWall w = new geb_SpiderWall();
		w.m_Normal = n;
		float baseY = g_Game.SurfaceY(hit[0], hit[2]);
		vector base = Vector(hit[0], baseY, hit[2]);
		w.m_Base = base;
		vector foot = base + n * geb_GiantSpiderClimb.FOOT_OFF;
		w.m_Foot = Vector(foot[0], g_Game.SurfaceY(foot[0], foot[2]), foot[2]);
		// up the face in half metres while it's still there
		float h = 0.6;
		float last = 0;
		while (h <= 20)
		{
			vector p = base + Vector(0, h, 0);
			vector hp;
			vector hn;
			if (!geb_GiantSpiderClimb.GebRay(p + n * 0.8, p - n * 0.6, ignore, hp, hn))
				break;
			if (Math.AbsFloat(hn[1]) > 0.5)
				break;
			last = h;
			h += 0.5;
		}
		if (last < minHeight)
			return null;
		w.m_Height = last;
		// over the edge: a flat top 0.7 m in, about the edge's height
		if (h <= 20)
		{
			vector over = base - n * 0.7 + Vector(0, last + 1.5, 0);
			vector tp;
			vector tn;
			if (geb_GiantSpiderClimb.GebRay(over, over - Vector(0, 3.0, 0), ignore, tp, tn))
			{
				if (tn[1] > 0.7 && Math.AbsFloat(tp[1] - (baseY + last)) < 1.0)
				{
					w.m_HasTop = true;
					w.m_Top = tp;
				}
			}
		}
		return w;
	}

	// the first of 8 directions round `from` with a wall `maxDist` or nearer, at least `minHeight` high
	static geb_SpiderWall GebWallAround(vector from, float maxDist, float minHeight, Object ignore)
	{
		float start = Math.RandomFloat(0, Math.PI2);
		for (int k = 0; k < 8; k++)
		{
			float a = start + k * Math.PI2 / 8;
			geb_SpiderWall w = geb_GiantSpiderClimb.GebFindWall(from, Vector(Math.Sin(a), 0, Math.Cos(a)), maxDist, minHeight, ignore);
			if (w)
				return w;
		}
		return null;
	}

	// is there something under foot at p (a top it can walk on, within 0.6 m of `y`)?
	static bool GebFloorAt(vector p, float y, Object ignore, out float floorY)
	{
		vector hit;
		vector n;
		vector from = Vector(p[0], y + 1.0, p[2]);
		if (!geb_GiantSpiderClimb.GebRay(from, from - Vector(0, 2.0, 0), ignore, hit, n))
			return false;
		floorY = hit[1];
		return n[1] > 0.7 && Math.AbsFloat(hit[1] - y) < 0.6;
	}

	// ---------------------------------------------------------------------------------------------------------------
	// becoming a climber, and the animal again (server)
	// ---------------------------------------------------------------------------------------------------------------

	static geb_GiantSpiderClimb GebFrom(EntityAI animal, int mode, geb_SpiderWall wall, PlayerBase target)
	{
		vector pos = animal.GetPosition();
		geb_GiantSpiderClimb c = geb_GiantSpiderClimb.Cast(g_Game.CreateObjectEx("geb_GiantSpiderClimb", pos, ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD));
		if (!c)
			return null;
		c.GebStart(mode, wall, target, animal.GetHealth("", "Health"), animal.GetHealth("Zone_Head", "Health"), pos, animal.GetDirection());
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, animal);
		return c;
	}

	void GebStart(int mode, geb_SpiderWall wall, PlayerBase target, float health, float head, vector from, vector heading)
	{
		m_GebMode = mode;
		m_GebWall = wall;
		m_GebTarget = target;
		m_GebHealth = health;
		m_GebHeadHealth = head;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebBootstrap);
		float d = vector.Distance(from, wall.m_Foot);
		GebSetSegment(SEG_CRAWL, from, wall.m_Foot, heading, Math.Max(0.2, d / RUN_SPEED), 0, 0);
	}

	protected void GebBootstrap()
	{
		if (m_GebSegId <= 0 && !m_GebGone)
		{
			vector p = GetPosition();
			GebBecomeAnimal(Vector(p[0], g_Game.SurfaceY(p[0], p[2]), p[2]), GetDirection(), false);
		}
	}

	protected void GebRemove()
	{
		m_GebGone = true;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	protected void GebBecomeAnimal(vector pos, vector heading, bool dead)
	{
		if (m_GebGone)
			return;
		EntityAI animal = EntityAI.Cast(g_Game.CreateObjectEx("geb_GiantSpider", pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		if (animal)
		{
			vector flat = Vector(heading[0], 0, heading[2]);
			if (flat.Length() > 0.1)
				animal.SetDirection(flat.Normalized());
			if (dead)
			{
				animal.SetHealth("", "", 0);
			}
			else if (m_GebHealth > 0)
			{
				animal.SetHealth("Zone_Head", "Health", Math.Max(1, m_GebHeadHealth));
				animal.SetHealth("", "Health", Math.Max(1, m_GebHealth));
			}
		}
		GebRemove();
	}

	// ---------------------------------------------------------------------------------------------------------------
	// segments (server)
	// ---------------------------------------------------------------------------------------------------------------

	protected void GebSetSegment(int type, vector a, vector b, vector c, float dur, int seed, int flags)
	{
		m_GebSegType = type;
		m_GebAx = a[0];
		m_GebAy = a[1];
		m_GebAz = a[2];
		m_GebBx = b[0];
		m_GebBy = b[1];
		m_GebBz = b[2];
		m_GebCx = c[0];
		m_GebCy = c[1];
		m_GebCz = c[2];
		m_GebSegDur = Math.Max(dur, 0.1);
		m_GebSegSeed = seed;
		m_GebSegFlags = flags;
		m_GebSegId++;
		m_GebT = 0;
		m_GebSegClock = 0;
		m_GebSyncIn = SYNC_EVERY;
		m_GebSeenId = m_GebSegId;
		SetSynchDirty();
		// the networked item moves only here, to where the segment starts (it keeps the spider in the network range
		// of the players near it)
		GebEvaluate(0);
		vector mat[4];
		Math3D.DirectionAndUpMatrix(GebFlat(m_GebFwd), vector.Up, mat);
		mat[3] = m_GebPos;
		SetTransform(mat);
	}

	protected vector GebA()
	{
		return Vector(m_GebAx, m_GebAy, m_GebAz);
	}

	protected vector GebB()
	{
		return Vector(m_GebBx, m_GebBy, m_GebBz);
	}

	protected vector GebC()
	{
		return Vector(m_GebCx, m_GebCy, m_GebCz);
	}

	protected bool GebDead()
	{
		return m_GebSegType == SEG_FALL;
	}

	static vector GebFlat(vector v)
	{
		vector f = Vector(v[0], 0, v[2]);
		if (f.Length() < 0.001)
			return "0 0 1";
		return f.Normalized();
	}

	protected void GebUp(float h)
	{
		vector b = m_GebWall.At(h);
		float d = vector.Distance(m_GebWall.m_Foot, b);
		GebSetSegment(SEG_UP, m_GebWall.m_Foot, b, m_GebWall.m_Normal, TURN + d / CLIMB_SPEED, 0, 0);
	}

	protected void GebDownFrom(vector from)
	{
		float d = vector.Distance(from, m_GebWall.m_Foot);
		GebSetSegment(SEG_DOWN, from, m_GebWall.m_Foot, m_GebWall.m_Normal, TURN + d / DOWN_SPEED, 0, 0);
	}

	protected void GebCling(vector at, float dur, bool headDown)
	{
		int flags = 0;
		if (headDown)
			flags = 1;
		GebSetSegment(SEG_CLING, at, at, m_GebWall.m_Normal, dur, Math.RandomInt(0, 100000), flags);
	}

	protected void GebCrawl(vector from, vector to)
	{
		vector dir = GebFlat(to - from);
		float d = vector.Distance(from, to);
		GebSetSegment(SEG_CRAWL, from, to, dir, Math.Max(0.2, d / CRAWL_SPEED), 0, 0);
	}

	protected void GebStand(vector at, vector face, bool bite)
	{
		int flags = 0;
		if (bite)
			flags = 4;
		GebSetSegment(SEG_STAND, at, at, GebFlat(face), STAND_TIME, 0, flags);
	}

	protected void GebLeap(vector from, vector to, vector upAtStart, bool bite)
	{
		int flags = 0;
		if (bite)
			flags = 4;
		float d = vector.Distance(from, to);
		GebSetSegment(SEG_LEAP, from, to, upAtStart, Math.Max(0.5, d / 9.0), 0, flags);
	}

	protected void GebFall()
	{
		GebNow();
		vector from = m_GebPos;
		float groundY = g_Game.SurfaceY(from[0], from[2]);
		float floorY;
		vector to = Vector(from[0], groundY, from[2]);
		// on a top: it drops where it is
		if (m_GebOnTop && geb_GiantSpiderClimb.GebFloorAt(from, from[1], this, floorY))
			to = Vector(from[0], floorY, from[2]);
		else if (m_GebWall)
			to = Vector(from[0], groundY, from[2]) + m_GebWall.m_Normal * 0.4;
		float h = Math.Max(0, from[1] - to[1]);
		GebSetSegment(SEG_FALL, from, to, m_GebUp, Math.Sqrt(2 * h / 9.81) + 0.5, 0, 0);
	}

	// where it is now
	protected void GebNow()
	{
		GebEvaluate(Math.Min(m_GebT, m_GebSegDur));
	}

	// the next thing to do when a segment ends (server)
	protected void GebNext()
	{
		vector b = GebB();
		int type = m_GebSegType;
		if (type == SEG_FALL)
		{
			GebBecomeAnimal(b, m_GebFwd, true);
			return;
		}
		if (type == SEG_LEAP)
		{
			if ((m_GebSegFlags & 4) != 0)
				GebBiteNear(b, BITE_REACH + 0.4);
			GebBecomeAnimal(b, m_GebFwd, false);
			return;
		}
		if (type == SEG_DOWN)
		{
			GebBecomeAnimal(b, m_GebFwd, false);
			return;
		}
		if (type == SEG_CRAWL && !m_GebOnTop)
		{
			// at the wall's foot: up it
			if (m_GebMode == MODE_HUNT)
			{
				if (m_GebWall.m_HasTop)
					GebUp(Math.Max(0.5, m_GebWall.m_Height - 0.4));
				else
					GebUp(Math.Min(m_GebWall.m_Height - 0.5, 4.0));
			}
			else
			{
				GebUp(Math.Clamp(Math.RandomFloat(2.5, 5.0), 1.5, m_GebWall.m_Height - 0.8));
			}
			return;
		}
		if (type == SEG_UP)
		{
			if (m_GebMode == MODE_HUNT && m_GebWall.m_HasTop)
			{
				float d = vector.Distance(b, m_GebWall.m_Top);
				GebSetSegment(SEG_OVER, b, m_GebWall.m_Top, m_GebWall.m_Normal, 0.8 + d / CLIMB_SPEED, 0, 0);
				return;
			}
			float hold = Math.RandomFloat(60, 180);
			if (m_GebMode == MODE_ESCAPE)
				hold = Math.RandomFloat(30, 60);
			else if (m_GebMode == MODE_HUNT)
				hold = Math.RandomFloat(20, 40);
			GebCling(b, hold, true);
			return;
		}
		if (type == SEG_CLING)
		{
			GebDownFrom(b);
			return;
		}
		if (type == SEG_OVER)
		{
			m_GebOnTop = true;
			m_GebWaitFor = 0;
			GebHunt(b);
			return;
		}
		if (type == SEG_EDGE)
		{
			m_GebOnTop = false;
			GebDownFrom(b);
			return;
		}
		if (type == SEG_STAND && (m_GebSegFlags & 4) != 0)
			GebBiteNear(GebA() + GebC() * 0.6, BITE_REACH);
		// on a top (a crawl or a stand ended): after the target again, or back
		GebHunt(b);
	}

	// on a top: to the target, bite, leap down after them, or go back the way it came
	protected void GebHunt(vector here)
	{
		PlayerBase p = m_GebTarget;
		bool lost = !p || !p.IsAlive() || p.IsUnconscious() || p.IsRestrained() || p.GetParent() != null || vector.Distance(p.GetPosition(), here) > 40;
		if (lost || m_GebWaitFor > 25)
		{
			GebGoBack(here);
			return;
		}
		vector at = p.GetPosition();
		vector flat = Vector(at[0] - here[0], 0, at[2] - here[2]);
		float across = flat.Length();
		float below = here[1] - at[1];
		// they got down: leap on them if it can see them, else wait a little and go back
		if (below > 2.0)
		{
			if (across <= LEAP_REACH && GebSees(p, here))
			{
				vector land = at;
				if (across > 1.2)
					land = at - flat.Normalized() * 1.2;
				land[1] = g_Game.SurfaceY(land[0], land[2]);
				GebLeap(here, land, vector.Up, true);
				return;
			}
			m_GebWaitFor += STAND_TIME;
			GebStand(here, flat, false);
			return;
		}
		// on the top with it: close in and bite
		if (across <= BITE_REACH - 0.4)
		{
			m_GebWaitFor = 0;
			GebStand(here, flat, true);
			return;
		}
		vector goal = here + flat.Normalized() * Math.Min(across - 1.4, 6.0);
		vector reach = GebWalkable(here, goal);
		if (vector.Distance(reach, here) < 0.3)
		{
			m_GebWaitFor += STAND_TIME;
			GebStand(here, flat, false);
			return;
		}
		GebCrawl(here, reach);
	}

	// as far along from `from` to `to` as there is a top under it (half-metre steps)
	protected vector GebWalkable(vector from, vector to)
	{
		vector d = to - from;
		d[1] = 0;
		float len = d.Length();
		if (len < 0.01)
			return from;
		vector u = d.Normalized();
		vector last = from;
		float y = from[1];
		for (float s = 0.5; s <= len + 0.01; s += 0.5)
		{
			vector p = from + u * Math.Min(s, len);
			float floorY;
			if (!geb_GiantSpiderClimb.GebFloorAt(p, y, this, floorY))
				break;
			y = floorY;
			last = Vector(p[0], floorY, p[2]);
		}
		return last;
	}

	protected void GebGoBack(vector here)
	{
		m_GebTarget = null;
		if (!m_GebWall || !m_GebWall.m_HasTop)
		{
			GebFall();
			return;
		}
		if (vector.Distance(here, m_GebWall.m_Top) > 0.4)
		{
			GebCrawl(here, m_GebWall.m_Top);
			return;
		}
		vector b = m_GebWall.At(Math.Max(0.5, m_GebWall.m_Height - 0.4));
		GebSetSegment(SEG_EDGE, here, b, m_GebWall.m_Normal, 1.0, 0, 0);
	}

	protected bool GebSees(PlayerBase p, vector from)
	{
		vector eye = from + Vector(0, 0.5, 0);
		vector chest = geb_GiantSpider.GebChest(p);
		vector hit;
		vector n;
		int comp;
		set<Object> objs = new set<Object>();
		if (!DayZPhysics.RaycastRV(eye, chest, hit, n, comp, objs, this, p, false, false, ObjIntersectView))
			return true;
		return vector.Distance(hit, chest) < 0.6;
	}

	// a bite on whoever is within `reach` of `at`
	protected void GebBiteNear(vector at, float reach)
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent())
				continue;
			if (geb_SpiderWebLocked.GebIsWebbed(p))
				continue;
			if (vector.Distance(p.GetPosition(), at) > reach && vector.Distance(geb_GiantSpider.GebChest(p), at) > reach)
				continue;
			p.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, "Torso", "geb_SpiderBite", "0 1.0 0", 1.0);
		}
	}

	// ---------------------------------------------------------------------------------------------------------------
	// hurt (server): its health carried over from the animal; dead, it falls
	// ---------------------------------------------------------------------------------------------------------------

	void GebHurt(float damage, bool head)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead())
			return;
		float taken = damage;
		if (head)
		{
			taken = damage * 2.0;
			m_GebHeadHealth -= taken;
		}
		m_GebHealth -= taken;
		m_GebHurtId++;
		SetSynchDirty();
		if (m_GebHealth <= 0 || (head && m_GebHeadHealth <= 0))
			GebFall();
	}

	bool GebIsDeadOrGone()
	{
		return m_GebGone || m_GebSegId <= 0 || GebDead();
	}

	// does a shot from `muzzle` along `dir` meet its body (a capsule along its middle, the front quarter the head)?
	bool GebShotMeets(vector muzzle, vector dir, float spread, out bool head)
	{
		GebNow();
		vector mid = m_GebPos + m_GebUp * 0.35;
		vector p0 = mid + m_GebFwd * BODY_REAR;
		vector p1 = mid + m_GebFwd * BODY_FRONT;
		float range = vector.Distance(mid, muzzle) + 5;
		vector at;
		float d = geb_SeaLionMath.RaySegment(muzzle, dir, range, p0, p1, at);
		if (d > BODY_RADIUS + spread)
			return false;
		head = vector.Dot(at - mid, m_GebFwd) > 0.05;
		return true;
	}

	static void GebOnShot(Weapon_Base weapon, string ammoType)
	{
		if (!weapon || !s_GebAll || s_GebAll.Count() == 0)
			return;
		vector muzzle = weapon.ModelToWorld(weapon.GetSelectionPositionMS("usti hlavne"));
		vector breech = weapon.ModelToWorld(weapon.GetSelectionPositionMS("konec hlavne"));
		vector dir = muzzle - breech;
		if (dir.Length() < 0.01)
			return;
		dir = dir.Normalized();
		float damage = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " DamageApplied Health damage");
		int pellets = g_Game.ConfigGetInt("CfgAmmo " + ammoType + " projectilesCount");
		array<geb_GiantSpiderClimb> hit = new array<geb_GiantSpiderClimb>();
		array<bool> heads = new array<bool>();
		array<float> amounts = new array<float>();
		foreach (geb_GiantSpiderClimb c : s_GebAll)
		{
			if (!c || c.GebIsDeadOrGone())
				continue;
			float range = vector.Distance(c.GetPosition(), muzzle);
			if (range > 300)
				continue;
			float spread = 0;
			if (pellets > 1)
				spread = 0.1 + range * 0.02;
			bool head;
			if (!c.GebShotMeets(muzzle, dir, spread, head))
				continue;
			float dealt = damage;
			if (pellets > 1)
				dealt = damage * pellets * Math.Clamp(8.0 / Math.Max(range, 1), 0.15, 1);
			hit.Insert(c);
			heads.Insert(head);
			amounts.Insert(dealt);
		}
		for (int i = 0; i < hit.Count(); i++)
			hit[i].GebHurt(amounts[i], heads[i]);
	}

	// ---------------------------------------------------------------------------------------------------------------
	// every frame
	// ---------------------------------------------------------------------------------------------------------------

	void GebFrame(float dt)
	{
		if (m_GebGone)
			return;
		if (m_GebSegId > 0)
		{
			m_GebT += dt;
			if (g_Game.IsServer())
				GebServerFrame(dt);
			if (m_GebGone)
				return;
		}
		if (!g_Game.IsDedicatedServer())
			GebShowLook();
	}

	protected void GebServerFrame(float dt)
	{
		if (m_GebT >= m_GebSegDur)
		{
			GebEvaluate(m_GebSegDur);
			GebNext();
			return;
		}
		m_GebSyncIn -= dt;
		if (m_GebSyncIn <= 0)
		{
			m_GebSyncIn = SYNC_EVERY;
			m_GebSegClock = m_GebT;
			SetSynchDirty();
		}
		m_GebThinkIn -= dt;
		if (m_GebThinkIn > 0)
			return;
		m_GebThinkIn = 0.3;
		if (GebDead())
			return;
		GebNow();
		// nobody near for a minute: the spider on the ground below, unseen
		if (geb_SeaLionMath.NearestPlayer(m_GebPos) > 250)
			m_GebQuietFor += 0.3;
		else
			m_GebQuietFor = 0;
		if (m_GebQuietFor > 60)
		{
			vector below = m_GebPos;
			if (m_GebWall && !m_GebOnTop)
				below = m_GebWall.m_Foot;
			GebBecomeAnimal(Vector(below[0], g_Game.SurfaceY(below[0], below[2]), below[2]), m_GebFwd, false);
			return;
		}
		// hanging in wait: a player passing below and in sight, and it leaps
		if (m_GebSegType == SEG_CLING && m_GebMode != MODE_ESCAPE)
		{
			PlayerBase prey = GebPreyBelow();
			if (prey)
			{
				vector at = prey.GetPosition();
				vector flat = Vector(at[0] - m_GebPos[0], 0, at[2] - m_GebPos[2]);
				vector land = at;
				if (flat.Length() > 1.0)
					land = at - flat.Normalized() * 1.0;
				land[1] = g_Game.SurfaceY(land[0], land[2]);
				GebLeap(m_GebPos, land, m_GebUp, true);
			}
		}
	}

	protected PlayerBase GebPreyBelow()
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		foreach (Man man : players)
		{
			PlayerBase p = PlayerBase.Cast(man);
			if (!p || !p.IsAlive() || p.GetParent() || p.IsUnconscious() || p.IsRestrained())
				continue;
			vector at = p.GetPosition();
			vector flat = Vector(at[0] - m_GebPos[0], 0, at[2] - m_GebPos[2]);
			if (flat.Length() > 9.0 || at[1] > m_GebPos[1] - 1.0)
				continue;
			if (GebSees(p, m_GebPos + m_GebUp * 0.3))
				return p;
		}
		return null;
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		if (m_GebSegId != m_GebSeenId)
		{
			m_GebSeenId = m_GebSegId;
			m_GebT = m_GebSegClock;
		}
		else if (Math.AbsFloat(m_GebT - m_GebSegClock) > 0.3)
		{
			m_GebT = m_GebSegClock;
		}
	}

	// ---------------------------------------------------------------------------------------------------------------
	// clients: the local look, placed and posed every frame, and its sounds
	// ---------------------------------------------------------------------------------------------------------------

	protected bool GebMakeLook()
	{
		if (m_GebLook)
			return true;
		m_GebLook = EntityAI.Cast(g_Game.CreateObjectEx("geb_GiantSpiderClimbLook", m_GebPos, ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN));
		if (!m_GebLook)
			return false;
		if (m_GebLook.MemoryPointExists("head"))
		{
			vector head = m_GebLook.GetMemoryPointPos("head");
			if (head[2] < 0)
				m_GebTurn = -1;
		}
		return true;
	}

	protected void GebDropLook()
	{
		if (!m_GebLook)
			return;
		if (g_Game)
			g_Game.ObjectDelete(m_GebLook);
		m_GebLook = null;
	}

	protected void GebShowLook()
	{
		if (m_GebSegId <= 0)
			return;
		GebNow();
		if (!GebMakeLook())
			return;
		vector mat[4];
		Math3D.DirectionAndUpMatrix(m_GebFwd * m_GebTurn, m_GebUp, mat);
		mat[3] = m_GebPos;
		m_GebLook.SetTransform(mat);
		array<string> sources = GebSources();
		for (int i = 0; i < sources.Count(); i++)
			m_GebLook.ResetAnimationPhase(sources[i], Math.Clamp((m_GebCh[i] + 1) * 0.5, 0, 1));
		GebSounds();
	}

	protected void GebPlay(string soundSet)
	{
		EffectSound s = SEffectManager.PlaySound(soundSet, m_GebPos);
		if (s)
			s.SetAutodestroy(true);
	}

	protected void GebSounds()
	{
		if (m_GebHurtId != m_GebHurtSeen)
		{
			// the first look after it streamed in only takes the count
			if (m_GebHurtSeen >= 0)
				GebPlay("geb_GiantSpider_Hurt_SoundSet");
			m_GebHurtSeen = m_GebHurtId;
		}
		if (m_GebSoundSeg == m_GebSegId)
			return;
		m_GebSoundSeg = m_GebSegId;
		if (m_GebSegType == SEG_UP)
			GebPlay("geb_GiantSpider_Chitter_SoundSet");
		else if (m_GebSegType == SEG_LEAP)
			GebPlay("geb_GiantSpider_Hiss_SoundSet");
		else if (m_GebSegType == SEG_FALL)
			GebPlay("geb_GiantSpider_Death_SoundSet");
		else if (m_GebSegType == SEG_STAND && (m_GebSegFlags & 4) != 0)
			GebPlay("geb_GiantSpider_Click_SoundSet");
		else if (m_GebSegType == SEG_OVER)
			GebPlay("geb_GiantSpider_Rattle_SoundSet");
	}

	// ---------------------------------------------------------------------------------------------------------------
	// the pose at time t into the segment: m_GebPos, m_GebFwd, m_GebUp and the legs (climb.py)
	// ---------------------------------------------------------------------------------------------------------------

	static float GebSmooth(float x)
	{
		x = Math.Clamp(x, 0, 1);
		return x * x * (3 - 2 * x);
	}

	static vector GebBlend(vector a, vector b, float k)
	{
		vector v = a + (b - a) * k;
		if (v.Length() < 0.001)
			return b;
		return v.Normalized();
	}

	// m_GebFwd square to m_GebUp
	protected void GebSquare()
	{
		m_GebUp = m_GebUp.Normalized();
		vector f = m_GebFwd - m_GebUp * vector.Dot(m_GebFwd, m_GebUp);
		if (f.Length() < 0.001)
			f = GebFlat(m_GebFwd);
		m_GebFwd = f.Normalized();
	}

	protected void GebSet(int i, float v)
	{
		m_GebCh[i] = v;
	}

	protected void GebStill()
	{
		for (int i = 0; i < m_GebCh.Count(); i++)
			m_GebCh[i] = 0;
	}

	// climb.py gait(): an alternating tetrapod (L1 R2 L3 R4, then R1 L2 R3 L4), half the cycle on the wall
	// sweeping back, half in the air swung forward; amount scales the stride
	protected void GebGait(float phi, float amount)
	{
		for (int leg = 0; leg < 8; leg++)
		{
			// legs in order L1 L2 L3 L4 R1 R2 R3 R4; group A: L1 L3 R2 R4
			int pair = leg - 4 * (leg / 4);
			bool groupA = (leg < 4 && (pair == 0 || pair == 2)) || (leg >= 4 && (pair == 1 || pair == 3));
			float off = 0.5;
			if (groupA)
				off = 0;
			float p = phi + off;
			p = p - Math.Floor(p);
			float s;
			float up = 0;
			if (p < 0.5)
			{
				s = 1 - 4 * p;
			}
			else
			{
				float q = (p - 0.5) / 0.5;
				s = -1 + 2 * GebSmooth(q);
				up = Math.Sin(Math.PI * q);
			}
			float swingPair = 1.0;
			if (pair == 0)
				swingPair = 0.45;
			else if (pair == 3)
				swingPair = 0.55;
			GebSet(leg * 3, s * swingPair * amount);
			GebSet(leg * 3 + 1, 0.7 * up * amount);
			GebSet(leg * 3 + 2, -0.4 * up * amount);
		}
		GebSet(24, 0.12 * Math.Sin(Math.PI2 * phi * 2) * amount);
		GebSet(25, 0);
	}

	// climb.py cling_pose(): legs spread, a slow twitch of a front leg now and then, the abdomen breathing
	protected void GebClingPose(float t)
	{
		for (int leg = 0; leg < 8; leg++)
		{
			GebSet(leg * 3, 0);
			GebSet(leg * 3 + 1, -0.15);
			GebSet(leg * 3 + 2, 0.3);
		}
		GebSet(24, 0.08 * Math.Sin(Math.PI2 * t / 3.0));
		GebSet(25, 0);
		float tw = t - 4.0 * Math.Floor(t / 4.0);
		if (tw < 0.6)
		{
			float k = Math.Sin(Math.PI * tw / 0.6);
			GebSet(1, 0.6 * k);
			GebSet(0, 0.3 * k);
		}
	}

	// climb.py leap_pose(): the front legs thrown forward and up, fangs open
	protected void GebLeapPose(float k)
	{
		for (int leg = 0; leg < 8; leg++)
		{
			int pair = leg - 4 * (leg / 4);
			bool front = pair <= 1;
			if (front)
			{
				GebSet(leg * 3, 0.15 * k);
				GebSet(leg * 3 + 1, 0.9 * k);
				GebSet(leg * 3 + 2, 0.6 * k);
			}
			else
			{
				GebSet(leg * 3, 0);
				GebSet(leg * 3 + 1, 0.15 * k);
				GebSet(leg * 3 + 2, 0.3 * k);
			}
		}
		GebSet(24, -0.4 * k);
		GebSet(25, k);
	}

	// dead: the legs curling in
	protected void GebCurl(float k)
	{
		for (int leg = 0; leg < 8; leg++)
		{
			GebSet(leg * 3, 0);
			GebSet(leg * 3 + 1, -0.8 * k);
			GebSet(leg * 3 + 2, -1.0 * k);
		}
		GebSet(24, 0);
		GebSet(25, 0);
	}

	protected void GebEvaluate(float t)
	{
		vector a = GebA();
		vector b = GebB();
		vector c = GebC();
		float dur = m_GebSegDur;
		float k;
		float d;
		vector wall0;
		vector edge;
		if (m_GebSegType == SEG_UP)
		{
			// turning onto the wall at its foot, then up it
			wall0 = a - c * (FOOT_OFF - 0.02) + Vector(0, 0.35, 0);
			if (t < TURN)
			{
				k = GebSmooth(t / TURN);
				m_GebPos = a + (wall0 - a) * k;
				m_GebFwd = GebBlend(c * -1, vector.Up, k);
				m_GebUp = GebBlend(vector.Up, c, k);
				GebGait(k * 0.5, 0.6);
			}
			else
			{
				k = Math.Clamp((t - TURN) / Math.Max(dur - TURN, 0.01), 0, 1);
				m_GebPos = wall0 + (b - wall0) * k;
				m_GebFwd = (b - wall0).Normalized();
				m_GebUp = c;
				d = vector.Distance(wall0, b) * k;
				GebGait(0.5 + d / STRIDE, 1.0);
			}
		}
		else if (m_GebSegType == SEG_DOWN)
		{
			// head first down the wall, then turning off it at the foot
			wall0 = b - c * (FOOT_OFF - 0.02) + Vector(0, 0.35, 0);
			float down = Math.Max(dur - TURN, 0.01);
			if (t < down)
			{
				k = Math.Clamp(t / down, 0, 1);
				m_GebPos = a + (wall0 - a) * k;
				m_GebFwd = "0 -1 0";
				m_GebUp = c;
				d = vector.Distance(a, wall0) * k;
				GebGait(d / STRIDE, 1.0);
			}
			else
			{
				k = GebSmooth((t - down) / TURN);
				m_GebPos = wall0 + (b - wall0) * k;
				m_GebFwd = GebBlend("0 -1 0", c, k);
				m_GebUp = GebBlend(c, vector.Up, k);
				GebGait(k * 0.5, 0.6);
			}
		}
		else if (m_GebSegType == SEG_CLING)
		{
			m_GebPos = a;
			m_GebUp = c;
			if ((m_GebSegFlags & 1) != 0)
				m_GebFwd = "0 -1 0";
			else
				m_GebFwd = vector.Up;
			GebClingPose(t + (m_GebSegSeed - 7 * Math.Floor(m_GebSegSeed / 7.0)));
		}
		else if (m_GebSegType == SEG_OVER)
		{
			// up to the edge, then over it onto the top, turning flat
			edge = Vector(a[0], b[1] - 0.05, a[2]);
			float upPart = 0.4 * dur;
			if (t < upPart)
			{
				k = Math.Clamp(t / upPart, 0, 1);
				m_GebPos = a + (edge - a) * k;
				m_GebFwd = vector.Up;
				m_GebUp = c;
				d = vector.Distance(a, edge) * k;
				GebGait(d / STRIDE, 1.0);
			}
			else
			{
				k = GebSmooth((t - upPart) / Math.Max(dur - upPart, 0.01));
				m_GebPos = edge + (b - edge) * k + Vector(0, 0.15 * Math.Sin(Math.PI * k), 0);
				m_GebFwd = GebBlend(vector.Up, c * -1, k);
				m_GebUp = GebBlend(c, vector.Up, k);
				GebGait((vector.Distance(a, edge) + vector.Distance(edge, b) * k) / STRIDE, 1.0);
			}
		}
		else if (m_GebSegType == SEG_EDGE)
		{
			// across the top to the edge, then over and head down onto the wall
			edge = Vector(b[0], a[1] - 0.05, b[2]);
			float flatPart = 0.5 * dur;
			if (t < flatPart)
			{
				k = Math.Clamp(t / flatPart, 0, 1);
				m_GebPos = a + (edge - a) * k;
				m_GebFwd = GebFlat(c);
				m_GebUp = vector.Up;
				d = vector.Distance(a, edge) * k;
				GebGait(d / STRIDE, 1.0);
			}
			else
			{
				k = GebSmooth((t - flatPart) / Math.Max(dur - flatPart, 0.01));
				m_GebPos = edge + (b - edge) * k;
				m_GebFwd = GebBlend(GebFlat(c), "0 -1 0", k);
				m_GebUp = GebBlend(vector.Up, c, k);
				GebGait((vector.Distance(a, edge) + vector.Distance(edge, b) * k) / STRIDE, 1.0);
			}
		}
		else if (m_GebSegType == SEG_CRAWL)
		{
			k = Math.Clamp(t / Math.Max(dur, 0.01), 0, 1);
			m_GebPos = a + (b - a) * k;
			if (vector.Distance(a, b) > 0.05)
				m_GebFwd = GebFlat(b - a);
			else
				m_GebFwd = GebFlat(c);
			m_GebUp = vector.Up;
			d = vector.Distance(a, b) * k;
			GebGait(d / STRIDE, 1.0);
		}
		else if (m_GebSegType == SEG_STAND)
		{
			m_GebFwd = GebFlat(c);
			m_GebUp = vector.Up;
			m_GebPos = a;
			if ((m_GebSegFlags & 4) != 0)
			{
				// rears and lunges
				k = Math.Sin(Math.PI * Math.Clamp(t / Math.Max(dur, 0.01), 0, 1));
				m_GebPos = a + m_GebFwd * (0.25 * k);
				GebLeapPose(k);
			}
			else
			{
				GebClingPose(t);
			}
		}
		else if (m_GebSegType == SEG_LEAP)
		{
			k = Math.Clamp(t / Math.Max(dur, 0.01), 0, 1);
			d = vector.Distance(a, b);
			float apex = 0.3 * d + 0.4;
			m_GebPos = a + (b - a) * k + Vector(0, 4 * apex * k * (1 - k), 0);
			vector vel = (b - a) + Vector(0, 4 * apex * (1 - 2 * k), 0);
			m_GebFwd = vel.Normalized();
			m_GebUp = GebBlend(c, vector.Up, GebSmooth(k * 1.5));
			float pose = 1.0;
			if (k > 0.85)
				pose = (1 - k) / 0.15;
			GebLeapPose(pose);
		}
		else if (m_GebSegType == SEG_FALL)
		{
			float drop = Math.Max(0, a[1] - b[1]);
			float tf = Math.Max(Math.Sqrt(2 * drop / 9.81), 0.01);
			k = Math.Clamp(t / tf, 0, 1);
			float y = Math.Max(b[1], a[1] - 0.5 * 9.81 * t * t);
			m_GebPos = Vector(a[0] + (b[0] - a[0]) * k, y, a[2] + (b[2] - a[2]) * k);
			m_GebUp = GebBlend(c, vector.Up, k);
			if (m_GebFwd.Length() < 0.5)
				m_GebFwd = "0 0 1";
			GebCurl(Math.Clamp(t / 0.5, 0, 1));
		}
		else
		{
			m_GebPos = a;
			m_GebFwd = "0 0 1";
			m_GebUp = vector.Up;
			GebStill();
		}
		GebSquare();
	}
};

class geb_GiantSpiderClimbLook extends ItemBase
{
	override bool IsInventoryVisible()
	{
		return false;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool IsTakeable()
	{
		return false;
	}
};

// every shot fired is checked against the climbing spiders (scripted: the engine's own hit test can't find them)
modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);
		if (g_Game.IsServer())
			geb_GiantSpiderClimb.GebOnShot(this, ammoType);
	}
};
