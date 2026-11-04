/*
	The California sea lions (tools/sealion). A sea lion is in one of two forms, and swaps between them (as the
	mallards do, geb_Mallard.c):
	- geb_SeaLion / geb_SeaLionCow: on land, an animal on the cow's graph with its own skeleton, clips and AI. The
	  cow is her own slimmer model at the bull's size, on his skeleton and clips, scaled to her 1.8 m on server and
	  client (the scale carries the clips' root motion with it, so her flippers don't slide). Caught, a sea lion
	  growls; let go, it barks. Every half second the server looks for players: one too close (closer the more
	  upright and quicker they are), a shot near or a hit, and if there is water within 35 m it bolts for it; now and
	  then, with nobody about, it goes for a swim.
	- geb_SeaLionSwim / geb_SeaLionCowSwim: in the water (DayZ's animal AI never enters it: the navmesh ends at the
	  shore), an item nobody sees or picks up that its script moves: galloping into the water off the land, resting at
	  the surface (floating head up, jughandling on its side with a flipper in the air, barking, rolling over, looking
	  about upright, rafting), swimming with the fore flippers stroking, porpoising away at 5 m/s, diving and coming
	  up somewhere else, hauling out onto a beach (where it becomes the land sea lion again), floating dead. Each
	  thing it does is a segment the server sends to the clients once (where from, where to, how long, a seed for
	  the small choices); both work out where the sea lion is from it, the server for its shots and the clients for
	  what they see. The networked item is a 2 mm speck; each client draws a local copy of the swimming model
	  (geb_SeaLionSwimLook), placed every frame and its bones turned on the model.cfg user sources (the motions of
	  tools/sealion/swim.py, which draws the same ones for the previews).
	A gun fired near a swimming sea lion is checked against where its body and head will be when the bullet gets
	there (the shooter has to lead a porpoising one; under water it is out of reach), and does the damage the round
	does (a head shot more); hurt, it flees, dead, it floats ashore and lies there as a dead sea lion to skin.
*/

// what a swimming sea lion is doing (its segment)
enum geb_SeaLionSeg
{
	IDLE = 0,		// at the surface: floating head up, jughandling, barking, rolling, a spy hop, rafting
	SWIM,			// swimming at the surface from A to B, curving from its heading (C the curve's control point)
	PORPOISE,		// fleeing in leaps from A to B (C: the control point, its height the number of leaps)
	DIVE,			// under water from A to B (C: the control point, its height the depth)
	ENTER,			// off the land at A into the water at B (C: the water's surface, where along the way it is deep)
	HAULOUT,		// out of the water at A onto the beach at B (C as ENTER)
	FLOAT			// dead in the water, drifting from A to B (the shore; C as ENTER)
}

class geb_SeaLionMath
{
	static const float SHALLOW = 0.7;			// water this deep (m) or more it swims in; less, it walks
	static const float OPEN = 1.2;				// water it goes out to
	static const float CYCLE = 1.9;				// porpoising: glide 0.6 s, rise 0.35, in the air 0.6, back in 0.35
	static const float P_GLIDE = 0.6;
	static const float P_RISE = 0.35;
	static const float P_AIR = 0.6;
	static const float P_DEPTH = 0.6;			// below its floating height between leaps (the bull's metres)
	static const float PORPOISE_SPEED = 5.0;	// m/s
	static const float DIVE_SPEED = 2.2;
	static const float STROKE = 1.1;			// seconds a stroke at the surface
	static const float G = 9.81;

	// the water surface at x, z (and wet = deep enough to swim), or the ground there. GetWaterDepth alone, as the
	// mallards: the water surface less the point's height, ponds and the sea; cheap
	static float WaterY(float x, float z, out bool wet)
	{
		float ground = g_Game.SurfaceY(x, z);
		float depth = g_Game.GetWaterDepth(Vector(x, ground, z));
		wet = depth >= SHALLOW;
		if (depth > 0)
			return ground + depth;
		return ground;
	}

	static float Depth(float x, float z)
	{
		float ground = g_Game.SurfaceY(x, z);
		return Math.Max(0, g_Game.GetWaterDepth(Vector(x, ground, z)));
	}

	static bool IsWater(vector pos)
	{
		return Depth(pos[0], pos[2]) >= SHALLOW;
	}

	static float Smooth(float x)
	{
		x = Math.Clamp(x, 0, 1);
		return x * x * (3 - 2 * x);
	}

	// a repeatable number in [0, 1) for a segment's seed and a slot
	static float Rand(int seed, int slot)
	{
		int s = seed % 1000;			// in its own int: inside a float expression % would be a float modulo
		float v = Math.Sin(s * 12.9898 + slot * 78.233) * 43758.5453;
		return v - Math.Floor(v);
	}

	static vector Rotate(vector v, vector axis, float rad)
	{
		vector k = axis.Normalized();
		float c = Math.Cos(rad);
		float s = Math.Sin(rad);
		return v * c + (k * v) * s + k * (vector.Dot(k, v) * (1 - c));
	}

	static float Hermite(float y0, float d0, float y1, float d1, float span, float t)
	{
		float s = Math.Clamp(t / span, 0, 1);
		float s2 = s * s;
		float s3 = s2 * s;
		return (2 * s3 - 3 * s2 + 1) * y0 + (s3 - 2 * s2 + s) * span * d0 + (3 * s2 - 2 * s3) * y1 + (s3 - s2) * span * d1;
	}

	static vector Bezier(vector a, vector c, vector b, float u)
	{
		float r = 1 - u;
		return a * (r * r) + c * (2 * u * r) + b * (u * u);
	}

	static vector BezierTangent(vector a, vector c, vector b, float u)
	{
		return (c - a) * (2 * (1 - u)) + (b - c) * (2 * u);
	}

	static vector Flat(vector v)
	{
		vector f = Vector(v[0], 0, v[2]);
		if (f.Length() < 0.001)
			return Vector(0, 0, 1);
		return f.Normalized();
	}

	// how far and how long a porpoising run of n leaps goes: a dip, n cycles, a slowing rise
	static float PorpoiseDistance(int n)
	{
		return PORPOISE_SPEED * (0.5 + n * CYCLE) + 0.5 * (PORPOISE_SPEED + 1.5) * 1.2;
	}

	static float PorpoiseTime(int n)
	{
		return 0.5 + n * CYCLE + 1.2;
	}

	// water all the way from a to b, at least `depth` deep
	static bool WaterPath(vector a, vector b, float depth)
	{
		float dist = vector.Distance(Vector(a[0], 0, a[2]), Vector(b[0], 0, b[2]));
		int steps = Math.Max(2, dist / 2);
		for (int i = 1; i <= steps; i++)
		{
			vector p = a + (b - a) * (i * 1.0 / steps);
			if (Depth(p[0], p[2]) < depth)
				return false;
		}
		return true;
	}

	// the shallowest water along a curve (for a dive's depth)
	static float MinDepth(vector a, vector c, vector b)
	{
		float least = 1000;
		for (int i = 0; i <= 10; i++)
		{
			vector p = Bezier(a, c, b, i / 10.0);
			least = Math.Min(least, Depth(p[0], p[2]));
		}
		return least;
	}

	// nothing standing in the way at a spot on land
	static bool OpenGround(vector pos, float radius)
	{
		array<Object> objects = new array<Object>();
		array<CargoBase> proxies = new array<CargoBase>();
		g_Game.GetObjectsAtPosition3D(pos, radius, objects, proxies);
		foreach (Object obj : objects)
		{
			if (obj.IsTree() || obj.IsBuilding() || obj.IsRock() || obj.IsTransport())
				return false;
		}
		return true;
	}

	// a way off the land into the water from `from` within maxDist, not toward `threat` if it can help it: the
	// spot in open water (B), how far along the way the water gets deep enough to swim (split) and its surface
	static bool FindWaterRoute(vector from, vector threat, float maxDist, out vector target, out float split, out float surface)
	{
		vector away = Vector(from[0] - threat[0], 0, from[2] - threat[2]);
		float baseAngle = Math.RandomFloat(0, Math.PI2);
		if (away.Length() > 0.5)
			baseAngle = Math.Atan2(away[0], away[2]);
		float best = 100000;
		bool found = false;
		for (int k = 0; k < 16; k++)
		{
			// fanning out from straight away, both ways
			float turn = Math.Ceil(k / 2.0) * Math.PI / 8;
			if (k % 2 == 1)
				turn = -turn;
			float angle = baseAngle + turn;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			float lastY = g_Game.SurfaceY(from[0], from[2]);
			float shore = -1;
			for (float d = 1.5; d <= maxDist + 10; d += 1.5)
			{
				vector p = from + dir * d;
				float depth = Depth(p[0], p[2]);
				if (shore < 0)
				{
					if (depth >= SHALLOW)
					{
						shore = d;
						continue;
					}
					if (d > maxDist)
						break;
					// the way there: no steps over a metre, nothing standing in it (looked at every 3 m)
					float y = g_Game.SurfaceY(p[0], p[2]);
					int step = Math.Floor(d / 1.5);
					bool look = step % 2 == 0;
					if (depth < 0.1 && (Math.AbsFloat(y - lastY) > 1.0 || (look && !OpenGround(p, 1.2))))
						break;
					lastY = y;
					continue;
				}
				// open water a few metres past the shore line
				if (d - shore >= 4 && depth >= OPEN)
				{
					float score = d + 12 * Math.AbsFloat(turn);
					if (score < best)
					{
						best = score;
						found = true;
						bool wet;
						surface = WaterY(p[0], p[2], wet);
						target = Vector(p[0], surface, p[2]);
						split = shore / d;
					}
					break;
				}
				if (d - shore > 12)
					break;
			}
		}
		return found;
	}

	// a beach to haul out on near a spot in the water, within maxDist: the point on land 2.5 m past the waterline
	// (open, gently sloping ground, no player within `clear` of it), how far along the way the water gets too
	// shallow to swim, and its surface
	static bool FindBeach(vector from, float maxDist, out vector beach, out float split, out float surface, float clear)
	{
		bool wet;
		float here = WaterY(from[0], from[2], wet);
		float best = maxDist + 100;
		bool found = false;
		for (int k = 0; k < 16; k++)
		{
			float angle = k * Math.PI2 / 16;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			for (float d = 1; d <= maxDist; d += 1)
			{
				vector p = from + dir * d;
				if (Depth(p[0], p[2]) >= SHALLOW)
					continue;
				vector land = from + dir * (d + 2.5);
				vector land2 = from + dir * (d + 4.0);
				if (d < best && Depth(land[0], land[2]) < 0.05 && Depth(land2[0], land2[2]) < 0.05)
				{
					vector n = g_Game.SurfaceGetNormal(land[0], land[2]);
					land[1] = g_Game.SurfaceY(land[0], land[2]);
					if (n[1] > 0.88 && OpenGround(land, 1.5) && (clear <= 0 || NearestPlayer(land) > clear))
					{
						best = d;
						found = true;
						beach = land;
						split = d / (d + 2.5);
						surface = here;
					}
				}
				break;
			}
		}
		return found;
	}

	// open water to swim to, somewhere between minDist and maxDist from `from` (away from `threat`, when a
	// threat is given), the way to it all water `depth` deep
	static bool FindOpenWater(vector from, vector threat, bool flee, float minDist, float maxDist, float depth, out vector spot)
	{
		float baseAngle = Math.RandomFloat(0, Math.PI2);
		vector away = Vector(from[0] - threat[0], 0, from[2] - threat[2]);
		if (flee && away.Length() > 0.5)
			baseAngle = Math.Atan2(away[0], away[2]);
		for (int i = 0; i < 16; i++)
		{
			float spread = Math.PI;
			if (flee)
				spread = 0.5 + i * 0.12;
			float angle = baseAngle + Math.RandomFloat(-spread, spread);
			float dist = Math.RandomFloat(minDist, maxDist);
			vector p = from + Vector(Math.Sin(angle) * dist, 0, Math.Cos(angle) * dist);
			if (Depth(p[0], p[2]) < depth || !WaterPath(from, p, depth))
				continue;
			bool wet;
			p[1] = WaterY(p[0], p[2], wet);
			spot = p;
			return true;
		}
		return false;
	}

	// the stance-scaled distance a player makes a sea lion bolt from (moving players sooner)
	static float FleeDistance(PlayerBase player)
	{
		HumanMovementState state = new HumanMovementState();
		player.GetMovementState(state);
		float dist = 18;
		if (state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_CROUCH || state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_RAISEDCROUCH)
			dist = 11;
		else if (state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_PRONE || state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_RAISEDPRONE)
			dist = 6;
		if (state.m_iMovement >= DayZPlayerConstants.MOVEMENTIDX_RUN)
			dist *= 1.3;
		return dist;
	}

	// the nearest player close enough to scare a sea lion at pos (factor: in the water it lets them nearer), or null
	static PlayerBase Threat(vector pos, float factor)
	{
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		PlayerBase nearest;
		float best = 1000;
		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (!player || !player.IsAlive())
				continue;

			float d = vector.Distance(player.GetPosition(), pos);
			if (d < FleeDistance(player) * factor && d < best)
			{
				best = d;
				nearest = player;
			}
		}
		return nearest;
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

	// the closest a ray (o + d s, 0 <= s <= len) comes to the segment p0-p1, and the ray's point there
	static float RaySegment(vector o, vector d, float len, vector p0, vector p1, out vector at)
	{
		vector u = p1 - p0;
		vector w = o - p0;
		float a = vector.Dot(d, d);
		float b = vector.Dot(d, u);
		float c = vector.Dot(u, u);
		float e = vector.Dot(d, w);
		float f = vector.Dot(u, w);
		float den = a * c - b * b;
		float s = 0;
		if (den > 0.000001)
			s = Math.Clamp((b * f - c * e) / den, 0, len);
		float q = 0;
		if (c > 0.000001)
			q = Math.Clamp((f + b * s) / c, 0, 1);
		// with q clamped, the ray's own closest point again
		s = Math.Clamp(vector.Dot(p0 + u * q - o, d) / a, 0, len);
		at = o + d * s;
		return vector.Distance(at, p0 + u * q);
	}
};

// every sea lion on the server, both forms (for a gunshot's scare)
class geb_SeaLionPod
{
	static ref array<EntityAI> s_GebAll;

	static void Add(EntityAI animal)
	{
		if (!s_GebAll)
			s_GebAll = new array<EntityAI>();
		s_GebAll.Insert(animal);
	}

	static void Remove(EntityAI animal)
	{
		if (!s_GebAll)
			return;
		int i = s_GebAll.Find(animal);
		if (i >= 0)
			s_GebAll.Remove(i);
	}

	// a gunshot at `pos`: every sea lion within 120 m runs for the water, or away in it
	static void Gunshot(vector pos)
	{
		if (!s_GebAll)
			return;
		array<EntityAI> near = new array<EntityAI>();
		foreach (EntityAI animal : s_GebAll)
		{
			if (animal && vector.Distance(animal.GetPosition(), pos) < 120)
				near.Insert(animal);
		}
		foreach (EntityAI other : near)
		{
			geb_SeaLion land = geb_SeaLion.Cast(other);
			if (land)
			{
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(land.GebBolt, Math.RandomInt(100, 700), false, pos);
				continue;
			}
			geb_SeaLionSwim swimmer = geb_SeaLionSwim.Cast(other);
			if (swimmer)
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(swimmer.GebFlee, Math.RandomInt(100, 700), false, pos, false);
		}
	}
};

/*
	The land sea lion: an animal on the cow's AI. The server checks for players every half second and, with water
	near, swaps it for the swimming sea lion, which gallops in; now and then, with nobody about, it goes in the same
	way, slower.
*/
class geb_SeaLion extends AnimalBase
{
	static const float SETTLE_TIME = 8.0;		// seconds a sea lion that has just appeared (spawned, hauled out) lets people be

	protected float m_GebAge;					// seconds since it appeared (counted by GebThink)
	protected float m_GebNextSwim;				// seconds until it next thinks of going for a swim
	protected float m_GebDryFor;				// seconds it won't look for water again (none was near)
	protected bool m_GebGone;

	string GebSwimType()
	{
		return "geb_SeaLionSwim";
	}

	override void EEInit()
	{
		super.EEInit();
		if (!g_Game.IsServer())
			return;

		geb_SeaLionPod.Add(this);
		m_GebNextSwim = Math.RandomFloat(60, 240);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebThink, Math.RandomInt(400, 600), true);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (!g_Game.IsServer())
			return;

		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebBolt);
		geb_SeaLionPod.Remove(this);
	}

	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);
		if (!g_Game.IsServer())
			return;

		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		geb_SeaLionPod.Remove(this);
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
		if (g_Game.IsServer() && IsAlive() && source)
		{
			m_GebDryFor = 0;
			GebBolt(source.GetPosition());
		}
	}

	override string CaptureSound()
	{
		return "geb_SeaLion_Growl_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_SeaLion_Bark_SoundSet";
	}

	// removed a moment later (not from inside its own timer)
	protected void GebRemove()
	{
		m_GebGone = true;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		geb_SeaLionPod.Remove(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	// server, every half second
	void GebThink()
	{
		if (m_GebGone || !IsAlive())
			return;

		vector pos = GetPosition();
		m_GebAge += 0.5;
		m_GebDryFor = Math.Max(0, m_GebDryFor - 0.5);
		if (m_GebAge >= SETTLE_TIME)
		{
			PlayerBase threat = geb_SeaLionMath.Threat(pos, 1.0);
			if (threat)
			{
				GebBolt(threat.GetPosition());
				return;
			}
		}

		m_GebNextSwim -= 0.5;
		if (m_GebNextSwim <= 0)
		{
			m_GebNextSwim = Math.RandomFloat(90, 300);
			if (m_GebDryFor <= 0 && Math.RandomFloat(0, 1) < 0.4 && geb_SeaLionMath.NearestPlayer(pos) > 60)
				GebGoIn(pos - GetDirection() * 5, 15, false);
		}
	}

	// run for the water away from a threat, if there is water near
	void GebBolt(vector threat)
	{
		if (m_GebGone || !IsAlive() || m_GebDryFor > 0)
			return;
		GebGoIn(threat, 35, true);
	}

	// into the water within maxDist (away from `from`): becomes the swimming sea lion, which gallops in
	protected void GebGoIn(vector from, float maxDist, bool alarmed)
	{
		vector pos = GetPosition();
		vector target;
		float split;
		float surface;
		if (!geb_SeaLionMath.FindWaterRoute(pos, from, maxDist, target, split, surface))
		{
			m_GebDryFor = 20;				// none: don't search again every half second while a player stands near
			return;
		}

		m_GebGone = true;
		int flags = ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
		geb_SeaLionSwim swimmer = geb_SeaLionSwim.Cast(g_Game.CreateObjectEx(GebSwimType(), pos, flags));
		if (!swimmer)
		{
			m_GebGone = false;
			return;
		}

		swimmer.GebTakeHealth(GetHealth("", "Health"), GetHealth("Zone_Head", "Health"));
		swimmer.GebStartEnter(pos, GetDirection(), target, split, surface, alarmed, from);
		GebRemove();
	}
};

class geb_SeaLionCow extends geb_SeaLion
{
	override void EEInit()
	{
		super.EEInit();
		SetScale(0.8);
	}

	override string GebSwimType()
	{
		return "geb_SeaLionCowSwim";
	}

	override string CaptureSound()
	{
		return "geb_SeaLionCow_Growl_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_SeaLionCow_Bark_SoundSet";
	}
};

/*
	The swimming sea lion. Server: the segment, the next one's choice, the swaps, the shots and its health.
	Clients: where it is and how it moves this frame, from the segment it was sent; a local copy of the model to
	show it.
*/
class geb_SeaLionSwim extends ItemBase
{
	// the model.cfg sources' ranges (tools/sealion/swim.py CHANNELS): phase = (value - lo) / (hi - lo)
	static const float FLEX_LO = -30;
	static const float FLEX_HI = 30;
	static const float BEND_LO = -40;
	static const float BEND_HI = 40;
	static const float LIFT_LO = -40;
	static const float LIFT_HI = 80;
	static const float TURN_LO = -60;
	static const float TURN_HI = 60;
	static const float HEAD_LO = -60;
	static const float HEAD_HI = 60;
	static const float JAW_LO = 0;
	static const float JAW_HI = 40;
	static const float SCAP_LO = -30;
	static const float SCAP_HI = 30;
	static const float FLIP_LO = -90;			// raise, sweep, twist
	static const float FLIP_HI = 90;
	static const float CURL_LO = -60;
	static const float CURL_HI = 60;
	static const float HLIFT_LO = -45;
	static const float HLIFT_HI = 90;
	static const float SPREAD_LO = -45;
	static const float SPREAD_HI = 45;
	static const float SYNC_EVERY = 0.5;

	static ref array<geb_SeaLionSwim> s_GebAll;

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
	protected int m_GebSegFlags;			// 4: dead, 8: alarmed (it barks setting off), 16: hurt (it roars)
	protected float m_GebSegClock;		// seconds into the segment when last sent

	// both sides
	protected float m_GebT;				// seconds into the segment
	protected int m_GebSeenId = -1;
	protected bool m_GebFrameOn;
	protected float m_GebTurn = 1;		// -1 when the game has the model turned from the p3d (its head at -z)
	protected vector m_GebPos;
	protected vector m_GebFwd;
	protected vector m_GebUp;
	protected float m_GebPitch;			// degrees, + nose up (into m_GebFwd, m_GebUp at the end of GebEvaluate)
	protected float m_GebRoll;			// degrees, + over onto its right side
	protected float m_GebFlex;
	protected float m_GebBend;
	protected float m_GebNeckLift;
	protected float m_GebNeckTurn;
	protected float m_GebHead;
	protected float m_GebJaw;
	protected float m_GebScap;
	protected float m_GebRaiseL;
	protected float m_GebRaiseR;
	protected float m_GebSweepL;
	protected float m_GebSweepR;
	protected float m_GebTwistL;
	protected float m_GebTwistR;
	protected float m_GebCurl;
	protected float m_GebHindLift;
	protected float m_GebHindSpread;
	protected float m_GebHindCurl;

	// server
	protected float m_GebSyncIn;
	protected float m_GebThinkIn;
	protected float m_GebQuietFor;
	protected float m_GebInWater;			// seconds since it went in
	protected float m_GebStayFor;			// ... how long it stays in before it heads back (longer after a scare)
	protected vector m_GebHome;				// where it came off the land (or the beach nearest where it was put in)
	protected bool m_GebHasHome;
	protected float m_GebDeadFor;
	protected float m_GebHealth = -1;		// what's left of its health and its head's (from the land sea lion)
	protected float m_GebHeadHealth = -1;
	protected bool m_GebFleeing;
	protected vector m_GebThreat;
	protected bool m_GebGone;

	// clients: the sea lion they see (a local object) and the sounds already played this segment
	protected EntityAI m_GebLook;
	protected int m_GebSoundMask;
	protected int m_GebBeatA;
	protected int m_GebBeatB;

	void geb_SeaLionSwim()
	{
		RegisterNetSyncVariableInt("m_GebSegId");
		RegisterNetSyncVariableInt("m_GebSegType", 0, 8);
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
		RegisterNetSyncVariableInt("m_GebSegFlags", 0, 31);
		RegisterNetSyncVariableFloat("m_GebSegClock");
	}

	void ~geb_SeaLionSwim()
	{
		GebStopFrames();
	}

	// ---------------------------------------------------------------------------------------------------------------
	// the bull's numbers (tools/sealion/swim.py NUMBERS; the cow overrides them)
	// ---------------------------------------------------------------------------------------------------------------

	float GebScale()
	{
		return 1.0;
	}

	// its origin (the middle of the body) below the surface floating: the back just awash
	float GebFloatDepth()
	{
		return 0.283;
	}

	// its origin over the ground, on its belly on land
	float GebBelly()
	{
		return 0.314;
	}

	// the neck lift that holds the nostrils clear of the water
	float GebHeadUp()
	{
		return 23;
	}

	// the shot check's body: a capsule along its middle line from z rear to z front, radius; the head a ball
	// round a point that the neck lift turns about the neck's base
	float GebBodyRear()
	{
		return -1.069;
	}

	float GebBodyFront()
	{
		return 0.289;
	}

	float GebBodyRadius()
	{
		return 0.314;
	}

	vector GebHeadCentre()
	{
		return Vector(0, 0.138, 0.876);
	}

	float GebHeadRadius()
	{
		return 0.15;
	}

	vector GebNeckBase()
	{
		return Vector(0, 0.116, 0.289);
	}

	string GebLandType()
	{
		return "geb_SeaLion";
	}

	string GebLookType()
	{
		return "geb_SeaLionSwimLook";
	}

	string GebBarkSoundSet()
	{
		return "geb_SeaLion_Bark_SoundSet";
	}

	string GebPainSoundSet()
	{
		return "geb_SeaLion_Pain_SoundSet";
	}

	string GebGruntSoundSet()
	{
		return "geb_SeaLion_Grunt_SoundSet";
	}

	// ---------------------------------------------------------------------------------------------------------------

	override void EEInit()
	{
		super.EEInit();
		if (!s_GebAll)
			s_GebAll = new array<geb_SeaLionSwim>();
		s_GebAll.Insert(this);
		if (g_Game.IsServer())
		{
			geb_SeaLionPod.Add(this);
			m_GebThinkIn = Math.RandomFloat(0.2, 0.4);
			m_GebStayFor = Math.RandomFloat(45, 120);
			if (m_GebHealth < 0)
				GebTakeHealth(-1, -1);
			// spawned by hand, with no segment yet: settle on the water near it, or go and find some
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebBootstrap, 300, false);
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
		if (g_Game.IsServer())
		{
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebBootstrap);
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebFlee);
			geb_SeaLionPod.Remove(this);
		}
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

	// clients: the local copy of the sea lion they see, made on its first frame with a segment; the p3d has the
	// head at +z, and if the game turned the model (the boat trailer's coupler, gebsfish) it is measured here
	protected bool GebMakeLook()
	{
		if (m_GebLook)
			return true;
		m_GebLook = EntityAI.Cast(g_Game.CreateObjectEx(GebLookType(), m_GebPos, ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN));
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

	// nobody picks it up or sees it in their vicinity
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

	// ---------------------------------------------------------------------------------------------------------------
	// health (server): the land sea lion's, carried over both ways; its full health from the land class's config
	// ---------------------------------------------------------------------------------------------------------------

	float GebMaxHealth()
	{
		return g_Game.ConfigGetFloat("CfgVehicles " + GebLandType() + " DamageSystem GlobalHealth Health hitpoints");
	}

	float GebMaxHeadHealth()
	{
		return g_Game.ConfigGetFloat("CfgVehicles " + GebLandType() + " DamageSystem DamageZones Zone_Head Health hitpoints");
	}

	// what the land sea lion had left (below 0: unhurt)
	void GebTakeHealth(float health, float head)
	{
		m_GebHealth = health;
		m_GebHeadHealth = head;
		if (m_GebHealth < 0)
			m_GebHealth = GebMaxHealth();
		if (m_GebHeadHealth < 0)
			m_GebHeadHealth = GebMaxHeadHealth();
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
		// the networked item moves only here, to where each segment starts (it keeps the sea lion in the network
		// range of the players near it; the shot check works out where it is by itself)
		GebEvaluate(0);
		vector mat[4];
		Math3D.DirectionAndUpMatrix(Vector(m_GebFwd[0], 0, m_GebFwd[2]).Normalized(), vector.Up, mat);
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
		return (m_GebSegFlags & 4) != 0;
	}

	// where it is now (the server works the pose out only when it needs it)
	protected void GebNow()
	{
		GebEvaluate(Math.Min(m_GebT, m_GebSegDur));
	}

	// its floating height at a spot (the origin's)
	protected float GebFloatY(vector pos)
	{
		bool wet;
		return geb_SeaLionMath.WaterY(pos[0], pos[2], wet) - GebFloatDepth();
	}

	// the spot at its floating height (never `v[1] = GebFloatY(v)`: Enforce reads the whole vector passed in a
	// statement that sets one of its parts as a float, "Cannot convert 'float' to 'vector'", Cole's test)
	protected vector GebAtFloat(vector pos)
	{
		return Vector(pos[0], GebFloatY(pos), pos[2]);
	}

	// at the surface, facing `heading`; how long depends on what it does there (the seed's choice)
	void GebStartIdle(vector pos, vector heading)
	{
		int seed = Math.RandomInt(1, 1000000);
		int variant = seed % 6;
		float dur = Math.RandomFloat(5, 10);
		if (variant == 1)
			dur = Math.RandomFloat(10, 18);
		else if (variant == 2)
			dur = Math.RandomFloat(3, 5);
		else if (variant == 3)
			dur = Math.RandomFloat(5, 6.5);
		else if (variant == 4)
			dur = Math.RandomFloat(5, 8);
		else if (variant == 5)
			dur = Math.RandomFloat(10, 16);
		vector flat = geb_SeaLionMath.Flat(heading);
		GebSetSegment(geb_SeaLionSeg.IDLE, pos, pos + flat, vector.Zero, dur, seed, 0);
	}

	// at the surface from `from` to `to`, curving away from its heading
	void GebStartSwim(vector from, vector heading, vector to, float speed, int flags)
	{
		float dist = vector.Distance(from, to);
		vector c = from + geb_SeaLionMath.Flat(heading) * (0.35 * dist);
		c[1] = from[1];
		float ease = Math.Min(1.0, dist / speed / 2);
		GebSetSegment(geb_SeaLionSeg.SWIM, from, to, c, dist / speed + ease, Math.RandomInt(1, 1000000), flags);
	}

	// porpoising off toward `to`, as many leaps as fit and the water allows
	bool GebStartPorpoise(vector from, vector heading, vector to, int flags)
	{
		vector dir = geb_SeaLionMath.Flat(to - from);
		float want = vector.Distance(Vector(from[0], 0, from[2]), Vector(to[0], 0, to[2]));
		int n = Math.Clamp(Math.Floor((want - 6.0) / (geb_SeaLionMath.CYCLE * geb_SeaLionMath.PORPOISE_SPEED)), 1, 8);
		while (n >= 1)
		{
			vector b = from + dir * geb_SeaLionMath.PorpoiseDistance(n);
			if (geb_SeaLionMath.WaterPath(from, b, 1.8))
			{
				b = GebAtFloat(b);
				vector c = from + geb_SeaLionMath.Flat(heading) * 3.0;
				c[1] = n;
				GebSetSegment(geb_SeaLionSeg.PORPOISE, from, b, c, geb_SeaLionMath.PorpoiseTime(n), Math.RandomInt(1, 1000000), flags);
				return true;
			}
			n--;
		}
		return false;
	}

	// under water to `to`, as deep as the water lets it (at most 4 m), if it is deep enough to dive at all
	bool GebStartDive(vector from, vector heading, vector to, int flags)
	{
		float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(to[0], 0, to[2]));
		vector c = from + geb_SeaLionMath.Flat(heading) * (0.35 * dist);
		float depth = Math.Min(4.0, geb_SeaLionMath.MinDepth(from, c, to) - 1.2) / GebScale();
		if (depth < 0.8)
			return false;
		c[1] = depth;
		GebSetSegment(geb_SeaLionSeg.DIVE, from, to, c, dist / geb_SeaLionMath.DIVE_SPEED + 3, Math.RandomInt(1, 1000000), flags);
		return true;
	}

	// off the land at `from` (where the land sea lion was) into the water at `to`
	void GebStartEnter(vector from, vector heading, vector to, float split, float surface, bool alarmed, vector threat)
	{
		vector b = Vector(to[0], surface - GebFloatDepth(), to[2]);
		float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(b[0], 0, b[2]));
		float speed = 1.8;
		int flags = 0;
		m_GebFleeing = alarmed;
		m_GebThreat = threat;
		if (alarmed)
		{
			speed = 3.5;
			flags = 8;
		}
		vector a = Vector(from[0], g_Game.SurfaceY(from[0], from[2]) + GebBelly(), from[2]);
		m_GebHome = a;
		m_GebHasHome = true;
		GebSetSegment(geb_SeaLionSeg.ENTER, a, b, Vector(surface, split, 0), dist / speed, Math.RandomInt(1, 1000000), flags);
	}

	// out onto the beach at `to`
	void GebStartHaulOut(vector from, vector to, float split, float surface)
	{
		float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(to[0], 0, to[2]));
		vector b = Vector(to[0], g_Game.SurfaceY(to[0], to[2]) + GebBelly(), to[2]);
		GebSetSegment(geb_SeaLionSeg.HAULOUT, from, b, Vector(surface, split, 0), dist / 1.5 + 0.5, Math.RandomInt(1, 1000000), 0);
	}

	// dead: floats on its side and drifts ashore
	protected void GebStartFloat(vector from)
	{
		vector beach;
		float split;
		float surface;
		if (geb_SeaLionMath.FindBeach(from, 40, beach, split, surface, 0))
		{
			float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(beach[0], 0, beach[2]));
			GebSetSegment(geb_SeaLionSeg.FLOAT, from, beach, Vector(surface, split, 0), dist / 0.35, Math.RandomInt(1, 1000000), 4);
			return;
		}
		bool wet;
		float y = geb_SeaLionMath.WaterY(from[0], from[2], wet);
		GebSetSegment(geb_SeaLionSeg.FLOAT, from, from, Vector(y, 1, 0), 60, Math.RandomInt(1, 1000000), 4);
	}

	protected void GebBootstrap()
	{
		if (m_GebSegId > 0 || m_GebGone)
			return;

		vector pos = GetPosition();
		if (geb_SeaLionMath.IsWater(pos))
		{
			GebStartIdle(Vector(pos[0], GebFloatY(pos), pos[2]), GetDirection());
			return;
		}
		vector target;
		float split;
		float surface;
		if (geb_SeaLionMath.FindWaterRoute(pos, pos, 40, target, split, surface))
		{
			GebStartEnter(pos, GetDirection(), target, split, surface, false, pos);
			return;
		}
		GebBecomeLand(Vector(pos[0], g_Game.SurfaceY(pos[0], pos[2]), pos[2]), GetDirection(), false);
	}

	// away from a threat (a player near, a shot, a hit): porpoising off or diving, else swimming hard
	void GebFlee(vector threat, bool hurt)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead())
			return;
		if (GebOnShore())
			return;					// on its way in: it flees on when it is in; hauling out: it stays out
		if (!hurt && m_GebFleeing && (m_GebSegType == geb_SeaLionSeg.PORPOISE || m_GebSegType == geb_SeaLionSeg.DIVE))
			return;					// already going
		GebNow();
		GebRun(threat, hurt);
	}

	// the run itself, from where it is (m_GebPos); hurt, it roars as it goes, else it barks
	protected void GebRun(vector threat, bool hurt)
	{
		m_GebFleeing = true;
		m_GebThreat = threat;
		m_GebStayFor = Math.Max(m_GebStayFor, m_GebInWater + Math.RandomFloat(30, 60));
		int flags = 8;
		if (hurt)
			flags = 16;
		vector here = m_GebPos;
		if (!geb_SeaLionMath.IsWater(here))
			return;
		here = GebAtFloat(here);
		vector spot;
		if (!geb_SeaLionMath.FindOpenWater(here, threat, true, 40, 90, geb_SeaLionMath.OPEN, spot))
		{
			if (!geb_SeaLionMath.FindOpenWater(here, threat, true, 10, 35, geb_SeaLionMath.SHALLOW, spot))
				return;
		}
		spot = GebAtFloat(spot);
		if (Math.RandomFloat(0, 1) < 0.4 && GebStartDive(here, m_GebFwd, spot, flags))
			return;
		if (GebStartPorpoise(here, m_GebFwd, spot, flags))
			return;
		GebStartSwim(here, m_GebFwd, spot, 2.2, flags);
	}

	// what it does next, when a segment ends
	protected void GebNext()
	{
		vector b = GebB();
		vector heading = Vector(m_GebFwd[0], 0, m_GebFwd[2]);
		switch (m_GebSegType)
		{
			case geb_SeaLionSeg.HAULOUT:
				GebBecomeLand(Vector(b[0], g_Game.SurfaceY(b[0], b[2]), b[2]), heading, false);
				return;
			case geb_SeaLionSeg.FLOAT:
				if (vector.Distance(GebA(), b) > 0.5)
					GebBecomeLand(Vector(b[0], g_Game.SurfaceY(b[0], b[2]), b[2]), heading, true);
				else
					GebStartFloat(b);
				return;
		}

		// in the water from here on: at its floating height where it is now, so small bobs never add up
		vector here = m_GebPos;
		if (!geb_SeaLionMath.IsWater(here))
			here = b;
		here = GebAtFloat(here);
		if (m_GebFleeing)
		{
			// in off the land, or the threat still near: on away; else clear of it, up and looking back
			m_GebFleeing = false;
			vector from = m_GebThreat;
			PlayerBase threat = geb_SeaLionMath.Threat(here, 1.6);
			if (threat)
				from = threat.GetPosition();
			if (threat != null || m_GebSegType == geb_SeaLionSeg.ENTER)
			{
				int before = m_GebSegId;
				m_GebPos = here;
				GebRun(from, false);
				if (m_GebSegId != before)
					return;
			}
			GebStartIdle(here, from - here);
			return;
		}

		// its time in the water up (a minute or two, longer after a scare): back to the shore and out onto a beach
		// clear of people; strayed far from where it went in: back toward it meanwhile
		bool done = m_GebInWater > m_GebStayFor;
		if ((done || GebFarFromHome(here)) && GebHeadBack(here, heading, done))
			return;

		float roll = Math.RandomFloat(0, 1);
		vector spot;
		if (m_GebSegType != geb_SeaLionSeg.IDLE && roll < 0.45)
		{
			GebStartIdle(here, heading);
			return;
		}
		if (roll < 0.62)
		{
			if (geb_SeaLionMath.FindOpenWater(here, here, false, 15, 45, 2.0, spot) && GebStartDive(here, heading, spot, 0))
				return;
		}
		else if (roll < 0.68)
		{
			if (geb_SeaLionMath.FindOpenWater(here, here, false, 20, 50, geb_SeaLionMath.OPEN, spot) && GebStartPorpoise(here, heading, spot, 0))
				return;
		}
		if (geb_SeaLionMath.FindOpenWater(here, here, false, 5, 22, geb_SeaLionMath.SHALLOW, spot))
		{
			spot = GebAtFloat(spot);
			GebStartSwim(here, heading, spot, Math.RandomFloat(1.2, 1.8), 0);
			return;
		}
		GebStartIdle(here, heading);
	}

	// going in off the land, or hauling out once it is in the shallows: it carries on whatever comes near
	protected bool GebOnShore()
	{
		if (m_GebSegType == geb_SeaLionSeg.ENTER)
			return true;
		return m_GebSegType == geb_SeaLionSeg.HAULOUT && m_GebT >= m_GebCy * (m_GebSegDur - 0.5);
	}

	protected bool GebFarFromHome(vector here)
	{
		if (!m_GebHasHome)
			return false;
		return vector.Distance(Vector(here[0], 0, here[2]), Vector(m_GebHome[0], 0, m_GebHome[2])) > 70;
	}

	// out onto a beach within 80 m with no player within 20 of it (haulOut), else a leg of up to 35 m back toward
	// home through the water; false: neither (it is home and every beach near has someone on it)
	protected bool GebHeadBack(vector here, vector heading, bool haulOut)
	{
		vector beach;
		float split;
		float surface;
		if (haulOut && geb_SeaLionMath.FindBeach(here, 80, beach, split, surface, 20))
		{
			GebStartHaulOut(here, beach, split, surface);
			return true;
		}
		if (!m_GebHasHome)
		{
			// put in the water by hand: home is the beach nearest it
			if (!geb_SeaLionMath.FindBeach(here, 150, beach, split, surface, 0))
				return false;
			m_GebHome = beach;
			m_GebHasHome = true;
		}
		vector toward = geb_SeaLionMath.Flat(m_GebHome - here);
		float dist = vector.Distance(Vector(here[0], 0, here[2]), Vector(m_GebHome[0], 0, m_GebHome[2]));
		for (float leg = Math.Min(35, dist - 4); leg >= 6; leg -= 4)
		{
			vector spot = here + toward * leg;
			if (geb_SeaLionMath.WaterPath(here, spot, geb_SeaLionMath.SHALLOW))
			{
				GebStartSwim(here, heading, GebAtFloat(spot), 1.8, 0);
				return true;
			}
		}
		return false;
	}

	// removed a moment later (not from inside its own frame)
	protected void GebRemove()
	{
		m_GebGone = true;
		geb_SeaLionPod.Remove(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	// on land: becomes the land sea lion (alive, with the health it has, or dead to be skinned)
	protected void GebBecomeLand(vector pos, vector heading, bool dead)
	{
		if (m_GebGone)
			return;
		EntityAI animal = EntityAI.Cast(g_Game.CreateObjectEx(GebLandType(), pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		if (animal)
		{
			vector flat = Vector(heading[0], 0, heading[2]);
			if (flat.Length() > 0.1)
				animal.SetDirection(flat.Normalized());
			if (dead)
			{
				animal.SetHealth("", "", 0);
			}
			else
			{
				animal.SetHealth("Zone_Head", "Health", Math.Max(1, m_GebHeadHealth));
				animal.SetHealth("", "Health", Math.Max(1, m_GebHealth));
			}
		}
		GebRemove();
	}

	// hit (server): the round's damage, more on the head; dead, it floats (or lies where it is, on land)
	void GebHurt(float damage, bool head, vector from)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead())
			return;

		float taken = damage;
		if (head)
		{
			taken = damage * 2.5;
			m_GebHeadHealth -= taken;
		}
		m_GebHealth -= taken;
		// a head shot that takes most of the head's health kills (the zone's fatal injury)
		bool dead = m_GebHealth <= 0 || (head && m_GebHeadHealth <= 0.15 * GebMaxHeadHealth());
		if (!dead)
		{
			GebFlee(from, true);
			return;
		}

		GebNow();
		vector here = m_GebPos;
		if (geb_SeaLionMath.IsWater(here))
		{
			here = GebAtFloat(here);
			GebStartFloat(here);
			return;
		}
		GebBecomeLand(Vector(here[0], g_Game.SurfaceY(here[0], here[2]), here[2]), m_GebFwd, true);
	}

	// where it will be `ahead` seconds from now (for the shot check): m_GebPos, m_GebFwd, m_GebUp, m_GebNeckLift
	protected void GebPredict(float ahead)
	{
		GebEvaluate(Math.Min(m_GebT + ahead, m_GebSegDur));
	}

	// a weapon fired (server): any swimming sea lion the shot meets is hit; every sea lion near the shooter is
	// scared
	static void GebOnShot(Weapon_Base weapon, string ammoType)
	{
		if (!weapon)
			return;

		vector muzzle = weapon.ModelToWorld(weapon.GetSelectionPositionMS("usti hlavne"));
		vector breech = weapon.ModelToWorld(weapon.GetSelectionPositionMS("konec hlavne"));
		vector dir = muzzle - breech;
		if (dir.Length() < 0.01)
			return;
		dir = dir.Normalized();
		if (s_GebAll)
		{
			float speed = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " typicalSpeed");
			if (speed < 50)
				speed = 400;
			float damage = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " DamageApplied Health damage");
			int pellets = g_Game.ConfigGetInt("CfgAmmo " + ammoType + " projectilesCount");
			array<geb_SeaLionSwim> hit = new array<geb_SeaLionSwim>();
			array<bool> heads = new array<bool>();
			array<float> amounts = new array<float>();
			foreach (geb_SeaLionSwim swimmer : s_GebAll)
			{
				if (!swimmer || swimmer.GebIsDeadOrGone())
					continue;

				float range = vector.Distance(swimmer.GetPosition(), muzzle);
				if (range > 300)
					continue;
				bool head;
				float spread = 0;
				if (pellets > 1)
					spread = 0.1 + range * 0.02;
				if (!swimmer.GebShotMeets(muzzle, dir, speed, spread, head))
					continue;

				float dealt = damage;
				if (pellets > 1)
					dealt = damage * pellets * Math.Clamp(8.0 / Math.Max(range, 1), 0.15, 1);
				hit.Insert(swimmer);
				heads.Insert(head);
				amounts.Insert(dealt);
			}
			for (int i = 0; i < hit.Count(); i++)
				hit[i].GebHurt(amounts[i], heads[i], muzzle);
		}
		geb_SeaLionPod.Gunshot(muzzle);
	}

	// dead, gone, or not yet doing anything (no segment): nothing to shoot
	bool GebIsDeadOrGone()
	{
		return m_GebGone || m_GebSegId <= 0 || GebDead();
	}

	// does a shot from `muzzle` along `dir` meet it, where it will be when the bullet gets there? Its body (a
	// capsule) and its head (a ball, lifted with the neck); the part it meets out of the water or less than 30 cm
	// under it (deeper, the water stops the bullet). head: it was the head
	bool GebShotMeets(vector muzzle, vector dir, float speed, float spread, out bool head)
	{
		GebNow();
		float range = vector.Distance(m_GebPos, muzzle);
		GebPredict(range / speed);
		vector p0 = m_GebPos + m_GebFwd * GebBodyRear();
		vector p1 = m_GebPos + m_GebFwd * GebBodyFront();
		// the head: its centre turned about the neck's base by the neck lift (up from the body)
		vector neck = GebNeckBase();
		vector rel = GebHeadCentre() - neck;
		float lift = m_GebNeckLift * Math.DEG2RAD;
		vector relUp = Vector(0, rel[1] * Math.Cos(lift) + rel[2] * Math.Sin(lift), rel[2] * Math.Cos(lift) - rel[1] * Math.Sin(lift));
		vector headAt = m_GebPos + m_GebUp * (neck[1] + relUp[1]) + m_GebFwd * (neck[2] + relUp[2]);
		GebNow();

		vector at;
		float reach = range + 5;
		float dHead = geb_SeaLionMath.RaySegment(muzzle, dir, reach, headAt, headAt, at);
		vector headHit = at;
		float dBody = geb_SeaLionMath.RaySegment(muzzle, dir, reach, p0, p1, at);
		head = dHead < GebHeadRadius() + spread;
		bool body = dBody < GebBodyRadius() + spread;
		if (head)
			at = headHit;
		if (!head && !body)
			return false;
		bool wet;
		float surface = geb_SeaLionMath.WaterY(at[0], at[2], wet);
		return at[1] > surface - 0.3;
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

	// clients: the local copy placed where the sea lion is this frame, its bones turned, its sounds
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
		GebApplyChannels();
		GebSounds();
	}

	protected void GebServerFrame(float dt)
	{
		if (m_GebGone)
			return;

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
		m_GebInWater += 0.3;

		GebNow();
		if (GebDead())
		{
			m_GebDeadFor += 0.3;
			if (m_GebDeadFor > 600)
				GebRemove();
			return;
		}

		// nobody near for two minutes: ashore at the nearest beach as the land sea lion again (unseen), or gone
		if (geb_SeaLionMath.NearestPlayer(m_GebPos) > 700)
			m_GebQuietFor += 0.3;
		else
			m_GebQuietFor = 0;
		if (m_GebQuietFor > 120)
		{
			vector beach;
			float split;
			float surface;
			if (geb_SeaLionMath.FindBeach(m_GebPos, 200, beach, split, surface, 0))
				GebBecomeLand(beach, beach - m_GebPos, false);
			else
				GebRemove();
			return;
		}

		if (!GebOnShore())
		{
			PlayerBase threat = geb_SeaLionMath.Threat(m_GebPos, 0.8);
			if (threat)
				GebFlee(threat.GetPosition(), false);
		}
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		if (m_GebSegId != m_GebSeenId)
		{
			m_GebSeenId = m_GebSegId;
			m_GebT = m_GebSegClock;
			m_GebSoundMask = 0;
			m_GebBeatA = 0;
			m_GebBeatB = 0;
		}
		else if (Math.AbsFloat(m_GebT - m_GebSegClock) > 0.3)
		{
			m_GebT = m_GebSegClock;
		}
	}

	// ---------------------------------------------------------------------------------------------------------------
	// the pose at time t into the segment: m_GebPos, m_GebFwd, m_GebUp and the channels (tools/sealion/swim.py
	// Segment.evaluate, the same motions)
	// ---------------------------------------------------------------------------------------------------------------

	// floating at the surface, the head up, the fore flippers relaxed out a little
	protected void GebNeutral()
	{
		m_GebFlex = 0;
		m_GebBend = 0;
		m_GebNeckLift = GebHeadUp();
		m_GebNeckTurn = 0;
		m_GebHead = -0.5 * GebHeadUp();
		m_GebJaw = 0;
		m_GebScap = 0;
		m_GebRaiseL = -15;
		m_GebRaiseR = -15;
		m_GebSweepL = -35;
		m_GebSweepR = -35;
		m_GebTwistL = 10;
		m_GebTwistR = 10;
		m_GebCurl = 0;
		m_GebHindLift = 0;
		m_GebHindSpread = 0;
		m_GebHindCurl = 0;
	}

	// the fore flippers' stroke at phase p, `amount` of it over what they were doing: up and forward edge-on at
	// the top of the recovery (0), the power stroke down and back to the belly (0.4), held back gliding (0.62)
	protected void GebStroke(float phase, float amount)
	{
		float p = phase - Math.Floor(phase);
		float r;
		float sw;
		float tw;
		float cu;
		float k;
		if (p < 0.4)
		{
			k = geb_SeaLionMath.Smooth(p / 0.4);
			r = 40 + (-45 - 40) * k;
			sw = 10 + (-55 - 10) * k;
			tw = 55 + (-5 - 55) * k;
			cu = 15 + (-10 - 15) * k;
		}
		else if (p < 0.62)
		{
			k = geb_SeaLionMath.Smooth((p - 0.4) / 0.22);
			r = -45 + (-30 + 45) * k;
			sw = -55 + (-70 + 55) * k;
			tw = -5 + 5 * k;
			cu = -10 + 10 * k;
		}
		else
		{
			k = geb_SeaLionMath.Smooth((p - 0.62) / 0.38);
			r = -30 + (40 + 30) * k;
			sw = -70 + (10 + 70) * k;
			tw = 55 * k;
			cu = 15 * k;
		}
		m_GebRaiseL = r * amount + m_GebRaiseL * (1 - amount);
		m_GebRaiseR = r * amount + m_GebRaiseR * (1 - amount);
		m_GebSweepL = sw * amount + m_GebSweepL * (1 - amount);
		m_GebSweepR = sw * amount + m_GebSweepR * (1 - amount);
		m_GebTwistL = tw * amount + m_GebTwistL * (1 - amount);
		m_GebTwistR = tw * amount + m_GebTwistR * (1 - amount);
		m_GebCurl = cu * amount;
		m_GebFlex = 5 * Math.Sin(Math.PI2 * (phase - 0.1)) * amount;
		m_GebHindLift = -6 * Math.Sin(Math.PI2 * phase) * amount;
	}

	// galloping on land (`amount` of it over the stroke): the fore flippers planted under the chest and pushed
	// back (0 to 0.5), lifted and brought forward; the back flexing, the head bobbing
	protected void GebGallop(float phase, float amount)
	{
		float p = phase - Math.Floor(phase);
		float r;
		float sw;
		float k;
		if (p < 0.5)
		{
			k = geb_SeaLionMath.Smooth(p / 0.5);
			r = -62;
			sw = 25 - 55 * k;
		}
		else if (p < 0.75)
		{
			k = geb_SeaLionMath.Smooth((p - 0.5) / 0.25);
			r = -62 + 24 * k;
			sw = -30 + 25 * k;
		}
		else
		{
			k = geb_SeaLionMath.Smooth((p - 0.75) / 0.25);
			r = -38 - 24 * k;
			sw = -5 + 30 * k;
		}
		float wave = Math.Sin(Math.PI2 * phase);
		m_GebRaiseL += (r - m_GebRaiseL) * amount;
		m_GebRaiseR += (r - m_GebRaiseR) * amount;
		m_GebSweepL += (sw - m_GebSweepL) * amount;
		m_GebSweepR += (sw - m_GebSweepR) * amount;
		m_GebTwistL += (15 - m_GebTwistL) * amount;
		m_GebTwistR += (15 - m_GebTwistR) * amount;
		m_GebFlex += (12 * wave - m_GebFlex) * amount;
		m_GebNeckLift += (25 + 10 * Math.Sin(Math.PI2 * phase + 0.6) - m_GebNeckLift) * amount;
		m_GebHead += (-12 - m_GebHead) * amount;
		m_GebHindLift += (-8 + 12 * Math.Sin(Math.PI2 * phase + 1.5) - m_GebHindLift) * amount;
		m_GebHindSpread += (8 - m_GebHindSpread) * amount;
		m_GebCurl *= 1 - amount;
	}

	protected void GebEvaluate(float t)
	{
		vector a = GebA();
		vector b = GebB();
		m_GebFwd = geb_SeaLionMath.Flat(b - a);
		m_GebPos = a;
		m_GebPitch = 0;
		m_GebRoll = 0;
		GebNeutral();

		switch (m_GebSegType)
		{
			case geb_SeaLionSeg.IDLE:
				GebEvalIdle(t, a, b);
				break;
			case geb_SeaLionSeg.SWIM:
				GebEvalSwim(t, a, b);
				break;
			case geb_SeaLionSeg.PORPOISE:
				GebEvalPorpoise(t, a, b);
				break;
			case geb_SeaLionSeg.DIVE:
				GebEvalDive(t, a, b);
				break;
			case geb_SeaLionSeg.ENTER:
				GebEvalEnter(t, a, b);
				break;
			case geb_SeaLionSeg.HAULOUT:
				GebEvalHaulOut(t, a, b);
				break;
			case geb_SeaLionSeg.FLOAT:
				GebEvalFloat(t, a, b);
				break;
		}

		// the body's flex bows it about its middle, not about the hips; then the pitch and the roll
		float pitch = (m_GebPitch + 0.5 * m_GebFlex) * Math.DEG2RAD;
		vector side = vector.Up * m_GebFwd;
		vector fwd = geb_SeaLionMath.Rotate(m_GebFwd, side, -pitch);
		vector up = geb_SeaLionMath.Rotate(vector.Up, side, -pitch);
		m_GebUp = geb_SeaLionMath.Rotate(up, fwd, m_GebRoll * Math.DEG2RAD);
		m_GebFwd = fwd;
	}

	protected void GebEvalIdle(float t, vector a, vector b)
	{
		float k = GebScale();
		float dur = m_GebSegDur;
		int seed = m_GebSegSeed;
		int variant = seed % 6;
		float e = geb_SeaLionMath.Smooth(t / 0.8) * geb_SeaLionMath.Smooth((dur - t) / 0.8);
		m_GebPos = a + Vector(0, 0.02 * k * Math.Sin(Math.PI2 * 0.45 * t) * e, 0);
		m_GebFwd = geb_SeaLionMath.Rotate(m_GebFwd, vector.Up, 0.15 * Math.Sin(Math.PI2 * t / 11.0 + seed) * e);
		// sculling: the fore flippers turning slowly to hold it in place (all of it fading in and out with the
		// segment, so the next one starts from floating still)
		float sc = Math.Sin(Math.PI2 * 0.7 * t) * e;
		float scTwist = 30 * Math.Cos(Math.PI2 * 0.7 * t) * e;
		m_GebRaiseL += 8 * sc;
		m_GebRaiseR += 8 * sc;
		m_GebSweepL += 12 * sc;
		m_GebSweepR += 12 * sc;
		m_GebTwistL += scTwist;
		m_GebTwistR += scTwist;
		if (variant == 0)
		{
			// floating head up, looking about
			m_GebNeckTurn = 35 * Math.Sin(Math.PI2 * t / 7.0 + seed) * e;
			m_GebNeckLift += 6 * Math.Sin(Math.PI2 * t / 5.0) * e;
		}
		else if (variant == 1)
		{
			GebEvalJughandle(t, dur, seed, sc);
		}
		else if (variant == 2)
		{
			// barking, the head raised high
			float h = geb_SeaLionMath.Smooth((t - 0.2) / 0.5) * geb_SeaLionMath.Smooth((dur - t) / 0.6);
			m_GebNeckLift += 25 * h;
			m_GebHead -= 10 * h;
			float beat = (t - 0.7) * 2.4;
			float ph = beat - Math.Floor(beat);
			if (t >= 0.7 && t < dur - 0.8 && ph < 0.45)
			{
				float snap = Math.Sin(Math.PI * ph / 0.45);
				m_GebJaw = 30 * snap;
				m_GebHead -= 5 * snap;
			}
		}
		else if (variant == 3)
		{
			// a slow roll right over, the flippers in
			float r = geb_SeaLionMath.Smooth((t - 0.8) / (dur - 1.6));
			m_GebRoll = 360 * r;
			if (geb_SeaLionMath.Rand(seed, 4) >= 0.5)
				m_GebRoll = -m_GebRoll;
			float tuck = geb_SeaLionMath.Smooth((t - 0.3) / 0.5) * geb_SeaLionMath.Smooth((dur - 0.3 - t) / 0.5);
			m_GebRaiseL += (-25 - m_GebRaiseL) * tuck;
			m_GebRaiseR += (-25 - m_GebRaiseR) * tuck;
			m_GebSweepL += (-65 - m_GebSweepL) * tuck;
			m_GebSweepR += (-65 - m_GebSweepR) * tuck;
			m_GebNeckLift *= 1 - 0.8 * tuck;
		}
		else if (variant == 4)
		{
			// upright in the water, looking about over the waves (a spy hop)
			float u = geb_SeaLionMath.Smooth((t - 0.3) / 1.2) * geb_SeaLionMath.Smooth((dur - t) / 1.2);
			m_GebPitch = 60 * u;
			m_GebPos = m_GebPos + Vector(0, 0.30 * k * u, 0);
			m_GebNeckLift += (30 - m_GebNeckLift) * u;
			m_GebHead += (15 - m_GebHead) * u;
			m_GebNeckTurn = 40 * Math.Sin(Math.PI2 * t / 5.0 + seed) * u;
			m_GebRaiseL += (-5 + 15 * sc - m_GebRaiseL) * u;
			m_GebRaiseR += (-5 + 15 * sc - m_GebRaiseR) * u;
			m_GebSweepL += (10 + 20 * sc - m_GebSweepL) * u;
			m_GebSweepR += (10 + 20 * sc - m_GebSweepR) * u;
		}
		else
		{
			// rafting: flat on the water resting, the head down in it, up for a breath now and then
			float breath = geb_SeaLionMath.Smooth((Math.Sin(Math.PI2 * t / 5.5 + seed) - 0.55) / 0.45);
			m_GebNeckLift = (-8 + (GebHeadUp() + 8) * breath) * e + m_GebNeckLift * (1 - e);
			m_GebHead = -0.5 * GebHeadUp() * (1 - e) - 0.4 * m_GebNeckLift * e;
			m_GebPos = m_GebPos + Vector(0, -0.03 * k * e, 0);
			m_GebRaiseL -= 10 * e;
			m_GebRaiseR -= 10 * e;
		}
	}

	// jughandling: over on its side, the upper fore flipper raised into the air and back toward the hind flippers,
	// which come up out of the water too; the body bowed so both ends lift
	protected void GebEvalJughandle(float t, float dur, int seed, float sc)
	{
		float sgn = 1;			// onto its right side, the left flipper up
		if (geb_SeaLionMath.Rand(seed, 3) >= 0.5)
			sgn = -1;
		float j = geb_SeaLionMath.Smooth(t / 2.0) * geb_SeaLionMath.Smooth((dur - t) / 2.0);
		m_GebRoll = 80 * sgn * j;
		if (sgn > 0)
		{
			m_GebRaiseL += (55 + 5 * sc - m_GebRaiseL) * j;
			m_GebSweepL += (-60 - m_GebSweepL) * j;
			m_GebTwistL += (70 - m_GebTwistL) * j;
			m_GebRaiseR += (-20 + 8 * sc - m_GebRaiseR) * j;
		}
		else
		{
			m_GebRaiseR += (55 + 5 * sc - m_GebRaiseR) * j;
			m_GebSweepR += (-60 - m_GebSweepR) * j;
			m_GebTwistR += (70 - m_GebTwistR) * j;
			m_GebRaiseL += (-20 + 8 * sc - m_GebRaiseL) * j;
		}
		m_GebBend = -sgn * 28 * j;
		m_GebHindSpread = 10 * j;
		m_GebHindCurl = 20 * j;
		// the head mostly down in the water, lifted now and then to breathe
		float breath = geb_SeaLionMath.Smooth((Math.Sin(Math.PI2 * t / 6.0) - 0.6) / 0.4);
		m_GebNeckLift += (5 + (GebHeadUp() + 10) * breath - m_GebNeckLift) * j;
		m_GebHead += (-0.4 * m_GebNeckLift - m_GebHead) * j;
		m_GebPos = m_GebPos + Vector(0, 0.06 * GebScale() * j, 0);
	}

	// 0..1 along the way with the speed rising over `ease` seconds and falling over the last
	protected float GebEase(float t, float dur, float ease)
	{
		float v = 1.0 / (dur - ease);
		if (t < ease)
			return 0.5 * v * t * t / ease;
		if (t > dur - ease)
		{
			float r = dur - t;
			return 1.0 - 0.5 * v * r * r / ease;
		}
		return 0.5 * v * ease + v * (t - ease);
	}

	protected void GebEvalSwim(float t, vector a, vector b)
	{
		float dur = m_GebSegDur;
		vector c = GebC();
		float u = GebEase(t, dur, Math.Min(1.0, dur / 3));
		vector p = geb_SeaLionMath.Bezier(a, c, b, u);
		vector tan = geb_SeaLionMath.BezierTangent(a, c, b, Math.Clamp(u, 0.02, 0.98));
		vector tan2 = geb_SeaLionMath.BezierTangent(a, c, b, Math.Clamp(u + 0.03, 0.02, 0.98));
		m_GebFwd = geb_SeaLionMath.Flat(tan);
		vector f2 = geb_SeaLionMath.Flat(tan2);
		vector cr = m_GebFwd * f2;
		float turn = Math.Atan2(cr[1], vector.Dot(m_GebFwd, f2)) * Math.RAD2DEG;
		float phase = t / geb_SeaLionMath.STROKE;
		float on = geb_SeaLionMath.Smooth(t / 0.6) * geb_SeaLionMath.Smooth((dur - t) / 0.6);
		GebStroke(phase, on);
		m_GebBend = Math.Clamp(-turn * 4, -25, 25) * on;
		p[1] = a[1] + (b[1] - a[1]) * u + 0.025 * GebScale() * Math.Sin(Math.PI2 * phase);
		m_GebNeckLift += 4 * Math.Sin(Math.PI2 * phase + 1.0) * on;
		m_GebPos = p;
	}

	// (height over the floating height, its rate) at t into a run of n leaps, in the bull's metres
	protected float GebLeapHeight(float t, int n, out float rate)
	{
		float exitY = GebFloatDepth() / GebScale() - 0.04;
		float depth = geb_SeaLionMath.P_DEPTH;
		rate = 0;
		if (t < 0.5)
			return geb_SeaLionMath.Hermite(0, 0, -depth, 0, 0.5, t);
		float end = 0.5 + n * geb_SeaLionMath.CYCLE;
		float y;
		if (t >= end)
		{
			y = geb_SeaLionMath.Hermite(-depth, 0, 0, 0, 1.2, t - end);
			rate = (geb_SeaLionMath.Hermite(-depth, 0, 0, 0, 1.2, t - end + 0.01) - y) / 0.01;
			return y;
		}
		float cyc = (t - 0.5) / geb_SeaLionMath.CYCLE;
		float tau = (cyc - Math.Floor(cyc)) * geb_SeaLionMath.CYCLE;
		float vy = geb_SeaLionMath.G * geb_SeaLionMath.P_AIR / 2;
		if (tau < geb_SeaLionMath.P_GLIDE)
			return -depth;
		tau -= geb_SeaLionMath.P_GLIDE;
		if (tau < geb_SeaLionMath.P_RISE)
		{
			y = geb_SeaLionMath.Hermite(-depth, 0, exitY, vy, geb_SeaLionMath.P_RISE, tau);
			rate = (geb_SeaLionMath.Hermite(-depth, 0, exitY, vy, geb_SeaLionMath.P_RISE, tau + 0.01) - y) / 0.01;
			return y;
		}
		tau -= geb_SeaLionMath.P_RISE;
		if (tau < geb_SeaLionMath.P_AIR)
		{
			rate = vy - geb_SeaLionMath.G * tau;
			return exitY + vy * tau - 0.5 * geb_SeaLionMath.G * tau * tau;
		}
		tau -= geb_SeaLionMath.P_AIR;
		float back = geb_SeaLionMath.CYCLE - geb_SeaLionMath.P_GLIDE - geb_SeaLionMath.P_RISE - geb_SeaLionMath.P_AIR;
		y = geb_SeaLionMath.Hermite(exitY, -vy, -depth, 0, back, tau);
		rate = (geb_SeaLionMath.Hermite(exitY, -vy, -depth, 0, back, tau + 0.01) - y) / 0.01;
		return y;
	}

	protected void GebEvalPorpoise(float t, vector a, vector b)
	{
		float k = GebScale();
		vector c = GebC();
		int n = Math.Round(c[1]);
		c[1] = a[1];
		float speedTop = geb_SeaLionMath.PORPOISE_SPEED;
		float dist = geb_SeaLionMath.PorpoiseDistance(n);
		float end = 0.5 + n * geb_SeaLionMath.CYCLE;
		float d;
		float speed = speedTop;
		if (t < end)
		{
			d = speedTop * t;
		}
		else
		{
			float r = Math.Min(t - end, 1.2);
			d = speedTop * end + speedTop * r - 0.5 * (speedTop - 1.5) * r * r / 1.2;
			speed = Math.Max(1.5, speedTop - (speedTop - 1.5) * r / 1.2);
		}
		float u = Math.Min(d / dist, 1.0);
		vector p = geb_SeaLionMath.Bezier(a, c, b, u);
		m_GebFwd = geb_SeaLionMath.Flat(geb_SeaLionMath.BezierTangent(a, c, b, Math.Clamp(u, 0.02, 0.98)));
		float vh;
		float h = GebLeapHeight(t, n, vh);
		p[1] = a[1] + (b[1] - a[1]) * u + h * k;
		m_GebPos = p;
		m_GebPitch = Math.Clamp(Math.Atan2(vh * k, speed) * Math.RAD2DEG, -40, 40);
		float cyc = (t - 0.5) / geb_SeaLionMath.CYCLE;
		float tau = (cyc - Math.Floor(cyc)) * geb_SeaLionMath.CYCLE;
		float air = 0;
		if (t >= 0.5 && t < end)
		{
			float a0 = geb_SeaLionMath.P_GLIDE + geb_SeaLionMath.P_RISE - 0.1;
			air = geb_SeaLionMath.Smooth((tau - a0) / 0.15) * geb_SeaLionMath.Smooth((a0 + geb_SeaLionMath.P_AIR + 0.25 - tau) / 0.15);
		}
		float on = geb_SeaLionMath.Smooth(t / 0.4) * geb_SeaLionMath.Smooth((m_GebSegDur - t) / 0.5);
		GebStroke(tau / geb_SeaLionMath.CYCLE, on);
		// in the air: the fore flippers pressed back, the body bowed along its arc
		m_GebRaiseL += (-30 - m_GebRaiseL) * air;
		m_GebRaiseR += (-30 - m_GebRaiseR) * air;
		m_GebSweepL += (-72 - m_GebSweepL) * air;
		m_GebSweepR += (-72 - m_GebSweepR) * air;
		m_GebTwistL *= 1 - air;
		m_GebTwistR *= 1 - air;
		m_GebCurl *= 1 - air;
		m_GebFlex += (8 - m_GebFlex) * air;
		m_GebHindLift += (5 - m_GebHindLift) * air;
		// the head down, streamlined, and up again at the end
		float down = geb_SeaLionMath.Smooth(t / 0.4) * (1 - geb_SeaLionMath.Smooth((t - end - 0.4) / 0.6));
		m_GebNeckLift = GebHeadUp() + (-5 - GebHeadUp()) * down;
		m_GebHead = -0.5 * Math.Max(m_GebNeckLift, 0);
	}

	protected void GebEvalDive(float t, vector a, vector b)
	{
		float k = GebScale();
		float dur = m_GebSegDur;
		vector c = GebC();
		float depth = c[1] * k;
		c[1] = a[1];
		float u = t / dur;
		vector p = geb_SeaLionMath.Bezier(a, c, b, u);
		vector tan = geb_SeaLionMath.BezierTangent(a, c, b, Math.Clamp(u, 0.02, 0.98));
		float horiz = Vector(tan[0], 0, tan[2]).Length() / dur;
		m_GebFwd = geb_SeaLionMath.Flat(tan);
		float down = 2.2;
		float rise = 2.6;
		float h;
		float vh = 0;
		if (t < down)
		{
			h = geb_SeaLionMath.Hermite(0, 0, -depth, 0, down, t);
			vh = (geb_SeaLionMath.Hermite(0, 0, -depth, 0, down, t + 0.01) - h) / 0.01;
		}
		else if (t > dur - rise)
		{
			h = geb_SeaLionMath.Hermite(-depth, 0, 0, 0, rise, t - (dur - rise));
			vh = (geb_SeaLionMath.Hermite(-depth, 0, 0, 0, rise, t - (dur - rise) + 0.01) - h) / 0.01;
		}
		else
		{
			h = -depth + 0.1 * k * Math.Sin(Math.PI2 * t / 4.0);
		}
		p[1] = a[1] + (b[1] - a[1]) * u + h;
		m_GebPos = p;
		m_GebPitch = Math.Clamp(Math.Atan2(vh, horiz) * Math.RAD2DEG, -50, 35);
		// going down: the back arches over as the head goes under, the hind flippers last
		float arch = geb_SeaLionMath.Smooth(t / 0.6) * geb_SeaLionMath.Smooth((down - t) / 0.8);
		GebStroke(t / 1.3, geb_SeaLionMath.Smooth((t - 0.8) / 0.6) * geb_SeaLionMath.Smooth((dur - t) / 0.6));
		m_GebFlex += 14 * arch;
		m_GebHindLift += 25 * arch;
		float under = geb_SeaLionMath.Smooth(t / 0.5) * (1 - geb_SeaLionMath.Smooth((t - (dur - 0.9)) / 0.8));
		m_GebNeckLift = GebHeadUp() + (-8 - GebHeadUp()) * under;
		m_GebHead = -0.5 * Math.Max(m_GebNeckLift, 0);
	}

	// the ground's slope along the way at p (degrees, + uphill)
	protected float GebSlope(vector p)
	{
		vector back = p - m_GebFwd * 0.8;
		vector ahead = p + m_GebFwd * 0.8;
		return Math.Atan2(g_Game.SurfaceY(ahead[0], ahead[2]) - g_Game.SurfaceY(back[0], back[2]), 1.6) * Math.RAD2DEG;
	}

	// off the land into the water: galloping to the edge, a plunge down to the swimming depth nose first, and on
	// swimming to B
	protected void GebEvalEnter(float t, vector a, vector b)
	{
		float k = GebScale();
		float dur = m_GebSegDur;
		float surface = m_GebCx;
		float split = m_GebCy;
		float len = vector.Distance(Vector(a[0], 0, a[2]), Vector(b[0], 0, b[2]));
		float u = t / dur;
		vector p = a + (b - a) * u;
		float past = (u - split) * len;			// metres past the point it gets deep enough to swim
		float landY = g_Game.SurfaceY(p[0], p[2]) + GebBelly();
		float swimY = surface - GebFloatDepth();
		float gal = 1 - geb_SeaLionMath.Smooth(past / 0.8);
		float ph = t / 0.55;
		GebStroke(t / 0.9, 1 - gal);
		GebGallop(ph, gal);
		float y = landY;
		float slope = GebSlope(p);
		float settle = geb_SeaLionMath.Smooth((t - (dur - 0.6)) / 0.6);
		if (past >= 0)
		{
			float dip = geb_SeaLionMath.Smooth(past / 1.5) * (1 - geb_SeaLionMath.Smooth((past - 2.0) / 3.0)) * (1 - settle);
			y = landY + (swimY - landY) * geb_SeaLionMath.Smooth(past / 1.2) - 0.3 * k * dip;
			slope = 0;
		}
		float plunge = geb_SeaLionMath.Smooth(past / 0.6);
		m_GebPitch = (slope * (1 - plunge) - 22 * plunge * (1 - geb_SeaLionMath.Smooth((past - 1.0) / 2.0))) * (1 - settle);
		y += 0.05 * k * Math.AbsFloat(Math.Sin(Math.PI * ph)) * gal;
		// settling to float at the end
		if (past > 0)
			GebBlendNeutral(settle);
		m_GebPos = Vector(p[0], y, p[2]);
	}

	// out of the water: swimming in, then humping up the beach, the chest lifting at the end
	protected void GebEvalHaulOut(float t, vector a, vector b)
	{
		float k = GebScale();
		float dur = m_GebSegDur;
		float surface = m_GebCx;
		float split = m_GebCy;
		float len = vector.Distance(Vector(a[0], 0, a[2]), Vector(b[0], 0, b[2]));
		float u = Math.Clamp(t / (dur - 0.5), 0, 1);
		vector p = a + (b - a) * u;
		float past = (u - split) * len;			// metres past the point it gets too shallow to swim
		float landY = g_Game.SurfaceY(p[0], p[2]) + GebBelly();
		float swimY = surface - GebFloatDepth();
		float outW = geb_SeaLionMath.Smooth(past / 0.8);
		float ph = t / 0.7;
		GebStroke(t / geb_SeaLionMath.STROKE, (1 - outW) * geb_SeaLionMath.Smooth(t / 0.6));
		GebGallop(ph, outW);
		float y = swimY;
		if (past >= 0)
			y = Math.Max(swimY + (landY - swimY) * geb_SeaLionMath.Smooth(past / 1.0), landY);
		y += 0.04 * k * Math.AbsFloat(Math.Sin(Math.PI * ph)) * outW;
		if (past >= 0)
			m_GebPitch = GebSlope(p) * outW;
		float rise = geb_SeaLionMath.Smooth((t - (dur - 1.0)) / 0.9);
		m_GebNeckLift += (40 - m_GebNeckLift) * rise;
		m_GebFlex += (-10 - m_GebFlex) * rise;
		m_GebRaiseL += (-65 - m_GebRaiseL) * rise;
		m_GebRaiseR += (-65 - m_GebRaiseR) * rise;
		m_GebSweepL += (10 - m_GebSweepL) * rise;
		m_GebSweepR += (10 - m_GebSweepR) * rise;
		m_GebPos = Vector(p[0], y, p[2]);
	}

	// k of the way back to floating neutrally
	protected void GebBlendNeutral(float k)
	{
		if (k <= 0)
			return;
		float lift = GebHeadUp();
		m_GebFlex *= 1 - k;
		m_GebBend *= 1 - k;
		m_GebNeckLift += (lift - m_GebNeckLift) * k;
		m_GebHead += (-0.5 * lift - m_GebHead) * k;
		m_GebRaiseL += (-15 - m_GebRaiseL) * k;
		m_GebRaiseR += (-15 - m_GebRaiseR) * k;
		m_GebSweepL += (-35 - m_GebSweepL) * k;
		m_GebSweepR += (-35 - m_GebSweepR) * k;
		m_GebTwistL += (10 - m_GebTwistL) * k;
		m_GebTwistR += (10 - m_GebTwistR) * k;
		m_GebCurl *= 1 - k;
		m_GebHindLift *= 1 - k;
		m_GebHindSpread *= 1 - k;
	}

	// dead: on its side, the flippers limp, bobbing as it drifts ashore (on the shore it is the dead land sea lion)
	protected void GebEvalFloat(float t, vector a, vector b)
	{
		float k = GebScale();
		float u = Math.Min(t / m_GebSegDur, 1.0);
		vector p = a + (b - a) * u;
		if (vector.Distance(a, b) < 0.1)
			m_GebFwd = geb_SeaLionMath.Rotate(Vector(0, 0, 1), vector.Up, m_GebSegSeed * 0.01);
		m_GebRoll = 95;
		if (geb_SeaLionMath.Rand(m_GebSegSeed, 1) >= 0.5)
			m_GebRoll = -95;
		p[1] = Math.Max(m_GebCx - GebFloatDepth() + 0.05 * k, g_Game.SurfaceY(p[0], p[2]) + 0.2 * k) + 0.015 * k * Math.Sin(Math.PI2 * 0.35 * t);
		m_GebNeckLift = -20;
		m_GebHead = 15;
		m_GebJaw = 8;
		float rl = geb_SeaLionMath.Rand(m_GebSegSeed, 2);
		float rr = geb_SeaLionMath.Rand(m_GebSegSeed, 3);
		m_GebRaiseL = 20 * rl - 10;
		m_GebSweepL = -20 - 30 * rl;
		m_GebRaiseR = 20 * rr - 10;
		m_GebSweepR = -20 - 30 * rr;
		m_GebHindSpread = 12;
		m_GebCurl = -10;
		m_GebPos = p;
	}

	// ---------------------------------------------------------------------------------------------------------------
	// clients: the bones and the sounds
	// ---------------------------------------------------------------------------------------------------------------

	protected float GebPhase(float value, float lo, float hi)
	{
		return Math.Clamp((value - lo) / (hi - lo), 0, 1);
	}

	// the local copy's bones (its model.cfg user sources)
	protected void GebApplyChannels()
	{
		EntityAI look = m_GebLook;
		look.ResetAnimationPhase("flex", GebPhase(m_GebFlex, FLEX_LO, FLEX_HI));
		look.ResetAnimationPhase("bend", GebPhase(m_GebBend, BEND_LO, BEND_HI));
		look.ResetAnimationPhase("neck_lift", GebPhase(m_GebNeckLift, LIFT_LO, LIFT_HI));
		look.ResetAnimationPhase("neck_turn", GebPhase(m_GebNeckTurn, TURN_LO, TURN_HI));
		look.ResetAnimationPhase("head", GebPhase(m_GebHead, HEAD_LO, HEAD_HI));
		look.ResetAnimationPhase("jaw", GebPhase(m_GebJaw, JAW_LO, JAW_HI));
		look.ResetAnimationPhase("scap", GebPhase(m_GebScap, SCAP_LO, SCAP_HI));
		look.ResetAnimationPhase("raise_l", GebPhase(m_GebRaiseL, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("raise_r", GebPhase(m_GebRaiseR, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("sweep_l", GebPhase(m_GebSweepL, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("sweep_r", GebPhase(m_GebSweepR, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("twist_l", GebPhase(m_GebTwistL, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("twist_r", GebPhase(m_GebTwistR, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("curl", GebPhase(m_GebCurl, CURL_LO, CURL_HI));
		look.ResetAnimationPhase("hind_lift", GebPhase(m_GebHindLift, HLIFT_LO, HLIFT_HI));
		look.ResetAnimationPhase("hind_spread", GebPhase(m_GebHindSpread, SPREAD_LO, SPREAD_HI));
		look.ResetAnimationPhase("hind_curl", GebPhase(m_GebHindCurl, CURL_LO, CURL_HI));
	}

	protected void GebPlay(string soundSet)
	{
		EffectSound sound = SEffectManager.PlaySoundOnObject(soundSet, m_GebLook);
		if (sound)
			sound.SetSoundAutodestroy(true);
	}

	// a sound once per segment at its moment (bit = which one)
	protected void GebSoundAt(float at, int bit, string soundSet)
	{
		if ((m_GebSoundMask & bit) != 0 || m_GebT < at)
			return;
		m_GebSoundMask |= bit;
		if (m_GebT > at + 1.5)
			return;					// joined late: too late for this one
		GebPlay(soundSet);
	}

	// a sound repeating from `first` every `period` seconds up to `last` (beat A or B: two series a segment)
	protected void GebBeat(bool second, float first, float period, float last, string soundSet)
	{
		if (m_GebT < first || m_GebT > last)
			return;
		int due = Math.Floor((m_GebT - first) / period) + 1;
		int done = m_GebBeatA;
		if (second)
			done = m_GebBeatB;
		if (due <= done)
			return;
		if (second)
			m_GebBeatB = due;
		else
			m_GebBeatA = due;
		if (m_GebT - (first + (due - 1) * period) < 0.5)
			GebPlay(soundSet);
	}

	protected void GebSounds()
	{
		float dur = m_GebSegDur;
		if ((m_GebSegFlags & 16) != 0)
			GebSoundAt(0, 1, GebPainSoundSet());
		else if ((m_GebSegFlags & 8) != 0)
			GebSoundAt(0.1, 1, GebBarkSoundSet());

		if (m_GebSegType == geb_SeaLionSeg.ENTER)
		{
			// where it reaches the water, a splash as it plunges; the shallows splash under it on the way
			float len = vector.Distance(Vector(m_GebAx, 0, m_GebAz), Vector(m_GebBx, 0, m_GebBz));
			float wetAt = m_GebCy * dur;
			if (len > 0.1)
				wetAt = (m_GebCy - 2.0 / len) * dur;
			GebBeat(false, Math.Max(0, wetAt), 0.55, m_GebCy * dur, "PawBigRun_water_SoundSet");
			GebSoundAt(m_GebCy * dur, 2, "PawBigBodyfall_water_SoundSet");
			return;
		}
		if (m_GebSegType == geb_SeaLionSeg.HAULOUT)
		{
			GebBeat(false, m_GebCy * (dur - 0.5), 0.7, m_GebCy * (dur - 0.5) + 2.0, "PawBigWalk_water_SoundSet");
			GebSoundAt(dur - 0.8, 2, GebGruntSoundSet());
			return;
		}
		if (m_GebSegType == geb_SeaLionSeg.PORPOISE)
		{
			// each leap out of the water and back in
			int n = Math.Round(m_GebCy);
			float end = 0.5 + n * geb_SeaLionMath.CYCLE;
			float leaves = 0.5 + geb_SeaLionMath.P_GLIDE + geb_SeaLionMath.P_RISE;
			GebBeat(false, leaves, geb_SeaLionMath.CYCLE, end, "PawBigJump_water_SoundSet");
			GebBeat(true, leaves + geb_SeaLionMath.P_AIR, geb_SeaLionMath.CYCLE, end + 0.6, "PawBigImpact_water_SoundSet");
			return;
		}
		if (m_GebSegType == geb_SeaLionSeg.DIVE)
		{
			GebSoundAt(0.9, 2, "PawBigImpact_water_SoundSet");
			GebSoundAt(dur - 0.5, 4, "geb_SeaLion_Snort_SoundSet");
			return;
		}
		if (m_GebSegType == geb_SeaLionSeg.SWIM)
		{
			GebBeat(false, 0.5, geb_SeaLionMath.STROKE * 2, dur - 0.5, "swim_run_Char_Soundset");
			return;
		}
		if (m_GebSegType == geb_SeaLionSeg.IDLE)
		{
			int variant = m_GebSegSeed % 6;
			if (variant == 2)
				GebBeat(false, 0.7, 1 / 2.4, dur - 0.8, GebBarkSoundSet());
			else if (variant == 1 || variant == 5)
				GebSoundAt(geb_SeaLionMath.Rand(m_GebSegSeed, 8) * dur, 2, "geb_SeaLion_Snort_SoundSet");
			else if (variant == 3)
				GebSoundAt(dur * 0.5, 2, "PawBigImpact_water_SoundSet");
		}
	}
};

class geb_SeaLionCowSwim extends geb_SeaLionSwim
{
	override float GebScale()
	{
		return 0.8;
	}

	override float GebFloatDepth()
	{
		return 0.182;
	}

	override float GebBelly()
	{
		return 0.237;
	}

	override float GebHeadUp()
	{
		return 18;
	}

	override float GebBodyRear()
	{
		return -0.811;
	}

	override float GebBodyFront()
	{
		return 0.231;
	}

	override float GebBodyRadius()
	{
		return 0.209;
	}

	override vector GebHeadCentre()
	{
		return Vector(0, 0.11, 0.701);
	}

	override float GebHeadRadius()
	{
		return 0.12;
	}

	override vector GebNeckBase()
	{
		return Vector(0, 0.093, 0.231);
	}

	override string GebLandType()
	{
		return "geb_SeaLionCow";
	}

	override string GebLookType()
	{
		return "geb_SeaLionCowSwimLook";
	}

	override string GebBarkSoundSet()
	{
		return "geb_SeaLionCow_Bark_SoundSet";
	}

	override string GebPainSoundSet()
	{
		return "geb_SeaLionCow_Pain_SoundSet";
	}

	override string GebGruntSoundSet()
	{
		return "geb_SeaLionCow_Grunt_SoundSet";
	}
};

/*
	What a client sees of a swimming sea lion: a local object with the swimming model, made, placed and posed every
	frame by its geb_SeaLionSwim (geb_SeaLionCowSwimLook, the cow's model, is config only). Nobody can take it.
*/
class geb_SeaLionSwimLook extends ItemBase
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

/*
	Every shot fired is checked against the swimming sea lions (they are scripted, so the engine's own hit test
	can't find them where they really are) and scares the sea lions around the shooter.
*/
modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);
		if (g_Game.IsServer())
			geb_SeaLionSwim.GebOnShot(this, ammoType);
	}
};
