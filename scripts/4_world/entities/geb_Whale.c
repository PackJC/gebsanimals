/*
	The humpback whale (tools/whale). A whale is in one of two forms:
	- geb_Whale: beached, an animal on the cow's graph with its own skeleton, clips and AI. It can't move itself: no
	  clip travels and the server keeps it where it lies; it breathes, blows (the spray from its blowhole: the clips'
	  blow event, OnSoundEvent here), lifts a flipper or the flukes and lets them fall, opens its mouth a little,
	  moans. A live one weakens on the sand and dies within a few hours (STRANDED_HOURS), as a stranded whale does.
	  Dead, it is skinned like any animal. Put in the sea by hand (admin lists show only this form), it becomes the
	  swimming whale (GebToSea).
	- geb_WhaleSwim: in the sea (DayZ's animal AI never enters water), an item nobody sees or picks up that its
	  script moves: cruising just under the surface and coming up to breathe (the blow, the back and the dorsal fin
	  rolling over), sounding (the back humped high, the flukes up out of the water) and coming up a few hundred
	  metres on, resting at the surface, now and then breaching; it pays players no mind and swims slowly. Each thing
	  it does is a segment the server sends once (where from, where to, how long, a seed); server and clients work
	  out where it is from it (tools/whale/swim.py is the same maths, for the previews). The networked item is a 2 mm
	  speck with the far network bubble (seen from the shore); each client draws a local copy of the swimming model
	  (geb_WhaleSwimLook), placed every frame and its bones turned on the model.cfg user sources, and plays its blows
	  and splashes (sounds and particles) at the moments the segment says.
	A gun fired near a swimming whale is checked against where it will be when the bullet gets there (under water
	it is out of reach); hurt, it groans and sounds; dead, it rolls belly up and drifts ashore, and lies there as a
	dead beached whale to skin. geb_WhaleSpawner keeps a few whales offshore near players and now and then strands
	one on a beach.
*/

// what a swimming whale is doing (its segment)
enum geb_WhaleSeg
{
	SWIM = 0,		// a leg from A to B on a curve through C, just under the surface (C's height: the stroke's phase)
	DIVE,			// sounding at A, under water at C's height (its depth) to B, up at B
	LOG,			// resting at the surface, drifting from A to B
	BREACH,			// a run-up and a leap from A (C's height: how deep it goes first)
	FLOAT			// dead, belly up, drifting from A to B (the shore; C.x the water's surface there)
}

class geb_WhaleMath
{
	// the motions' numbers (tools/whale/swim.py)
	static const float SURFACE_DEPTH = 1.25;	// the origin under the surface lying at it
	static const float CRUISE_DEPTH = 1.9;		// ... cruising just under it (where every segment starts and ends)
	static const float FLOAT_DEPTH = 0.9;		// ... dead, belly up
	// a breath (seconds from its start): up from cruising depth over BREATH_RISE, the blowholes breaking the water
	// at BLOW_AT (the blow), held clear at the surface, the breath in INHALE_AFTER the blow, the back rolling over
	// at ROLL_AT and down to cruising depth again by BREATH_LEN (ROLL_AT + 1.7 + BREATH_SINK)
	static const float BREATH_RISE = 3.0;
	static const float BLOW_AT = 1.8;
	static const float INHALE_AFTER = 2.2;
	static const float ROLL_AT = 6.5;
	static const float BREATH_SINK = 4.0;
	static const float BREATH_LEN = 12.2;
	static const float HEAD_UP = 4.0;			// degrees nose up while it breathes, and the head lifted on its neck
	static const float HEAD_LIFT = 4.0;
	static const float HANG = 1.5;				// a leg slows to a fifth (HANG_SLOW) at the surface: from HANG before
	static const float HANG_SLOW = 0.8;			// ... the blow until the roll, easing over HANG seconds each way
	static const float BREATH_END = 2.5;		// a leg's breath ends this long before the leg ...
	static const float BREATH_LEAD = 3.0;		// ... and starts at least this long after it starts
	static const float DIVE_SHIFT = 4.2;		// sounding: a breath (ROLL_AT - 2.3), the hump, the flukes up and down
	static const float DIVE_DOWN = 17.2;
	static const float UP_RISE = 6.0;			// ... up again from the depth to cruising depth, then a breath
	static const float DIVE_UP = 18.2;
	static const float DIVE_PITCH = -58.0;
	static const float BREACH_LEN = 19.0;
	static const float BREACH_DOWN = 4.0;
	static const float BREACH_RISE = 3.0;
	static const float BREACH_EXIT = 8.5;		// m/s straight up out of the water
	static const float BREACH_PITCH = 72.0;
	static const float BREACH_HEAD_OUT = 0.75;	// its head breaks the water this long before the leap
	static const float FLOAT_SPEED = 0.3;
	static const float EASE = 1.5;				// seconds a leg takes to get going from rest or to come to it
	static const float LOG_PERIOD = 24.0;		// logging: seconds between breaths (and up to 10 more) ...
	static const float LOG_RISE = 1.5;			// ... the head lifted over LOG_RISE, the blow LOG_BLOW in as the
	static const float LOG_BLOW = 0.45;			// ... blowholes clear, held until the breath in is done, let down:
	static const float LOG_LIFT = 5.35;			// ... LOG_LIFT in all, the body LOG_UP higher
	static const float LOG_UP = 0.3;
	static const float POUR_AT = 12.2;			// sounding: the water streaming off the flukes from here
	static const float SPLASH_AT = 15.2;		// ... as they slide under
	static const float G = 9.81;
	static const float SOUND_SPEED = 343.0;		// a client starts a sound early by its distance at this (m/s)
	// the swimming model's points (relative to its origin, the body's middle; swim.py)
	static const vector BLOWHOLE = "0 1.12 3.7";
	static const vector POUR_POINT = "0 0.1 -7.35";		// the flukes' trailing edge, raised (at POUR_AT)
	static const float BODY_REAR = -6.2;		// the shot check's capsule along the middle line, its radius
	static const float BODY_FRONT = 5.6;
	static const float BODY_RADIUS = 1.35;
	static const float HEAD_FROM = 3.0;			// hits in front of this are the head's
	// the water it keeps to
	static const float AFLOAT_WATER = 4.0;		// a whale in water this deep swims; in shallower it lies beached
	static const float SWIM_WATER = 10.0;		// at least this deep where it swims
	static const float DIVE_WATER = 18.0;		// ... where it sounds or breaches
	static const float ROAM = 700.0;			// it works its way back when it is further than this from home

	static float Depth(float x, float z)
	{
		float ground = g_Game.SurfaceY(x, z);
		return Math.Max(0, g_Game.GetWaterDepth(Vector(x, ground, z)));
	}

	// the water's surface at x, z (the ground where there is none)
	static float WaterY(float x, float z)
	{
		float ground = g_Game.SurfaceY(x, z);
		float depth = g_Game.GetWaterDepth(Vector(x, ground, z));
		if (depth > 0)
			return ground + depth;
		return ground;
	}

	static float Smooth(float x)
	{
		x = Math.Clamp(x, 0, 1);
		return x * x * (3 - 2 * x);
	}

	static float Bump(float t, float t0, float rise, float hold, float fall)
	{
		return Smooth((t - t0) / Math.Max(rise, 0.000001)) * (1 - Smooth((t - t0 - rise - hold) / Math.Max(fall, 0.000001)));
	}

	// a repeatable number in [0, 1) for a segment's seed and a slot
	static float Rand(int seed, int slot)
	{
		int s = seed % 1000;			// in its own int: inside a float expression % would be a float modulo
		float v = Math.Sin(s * 12.9898 + slot * 78.233) * 43758.5453;
		return v - Math.Floor(v);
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

	static vector Rotate(vector v, vector axis, float rad)
	{
		vector k = axis.Normalized();
		float c = Math.Cos(rad);
		float s = Math.Sin(rad);
		return v * c + (k * v) * s + k * (vector.Dot(k, v) * (1 - c));
	}

	// seconds a fluke beat takes: a slow cruise four seconds, quicker swimming harder
	static float StrokePeriod(float speed)
	{
		return Math.Clamp(5.6 - 1.2 * speed, 2.2, 5.0);
	}

	// 0..1 along the way, the speed rising from rest over eIn seconds and falling to rest over the last eOut
	static float Ease2(float t, float dur, float eIn, float eOut)
	{
		float v = 1.0 / (dur - 0.5 * (eIn + eOut));
		if (t < eIn)
			return 0.5 * v * t * t / eIn;
		if (t > dur - eOut)
		{
			float r = dur - t;
			return 1.0 - 0.5 * v * r * r / eOut;
		}
		return 0.5 * v * eIn + v * (t - eIn);
	}

	static float BreathStart(float dur)
	{
		return dur - BREATH_END - BREATH_LEN;
	}

	// the area under Smooth from 0 to x
	static float RampArea(float x)
	{
		if (x <= 0)
			return 0;
		if (x >= 1)
			return x - 0.5;
		return x * x * x - 0.5 * x * x * x * x;
	}

	// how far a leg has slowed at the surface at t (0-1), its breath starting at t0; lost: the seconds it has lost
	// by then
	static float Hang(float t, float t0, out float lost)
	{
		float a = t0 + BLOW_AT - HANG;
		float b = t0 + ROLL_AT;
		lost = HANG_SLOW * HANG * (RampArea((t - a) / HANG) - RampArea((t - b) / HANG));
		return Smooth((t - a) / HANG) - Smooth((t - b) / HANG);
	}

	// the seconds a leg's breath slows it by in all
	static float HangLost()
	{
		return HANG_SLOW * (ROLL_AT - BLOW_AT + HANG);
	}

	// a leg with a breath: `dist` metres at `speed` with `e` seconds of easing, the slowing at the surface added,
	// and at least long enough for its breath (slower then)
	static float LegDuration(float dist, float speed, float e)
	{
		return Math.Max(dist / speed + 0.5 * e + HangLost(), BREATH_LEAD + BREATH_LEN + BREATH_END);
	}

	// a breach's splash (its head breaking the water on the way out) and crash (its flank hitting the water on the
	// way down: the middle line BODY_RADIUS over the surface), seconds from its start
	static float BreachSplash()
	{
		return BREACH_DOWN + BREACH_RISE - BREACH_HEAD_OUT;
	}

	static float BreachCrash()
	{
		float vy = BREACH_EXIT;
		return BREACH_DOWN + BREACH_RISE + (vy + Math.Sqrt(vy * vy - 2 * G * (1.0 + BODY_RADIUS))) / G;
	}

	static float LogPeriod(int seed)
	{
		return LOG_PERIOD + 10.0 * Rand(seed, 1);
	}

	// water at least `depth` deep all the way from a to b (looked at every 5 m)
	static bool WaterPath(vector a, vector b, float depth)
	{
		float dist = vector.Distance(Vector(a[0], 0, a[2]), Vector(b[0], 0, b[2]));
		int steps = Math.Max(2, dist / 5);
		for (int i = 0; i <= steps; i++)
		{
			vector p = a + (b - a) * (i * 1.0 / steps);
			if (Depth(p[0], p[2]) < depth)
				return false;
		}
		return true;
	}

	// the shallowest water along a curve
	static float MinDepth(vector a, vector c, vector b)
	{
		float least = 1000;
		for (int i = 0; i <= 16; i++)
		{
			vector p = Bezier(a, c, b, i / 16.0);
			least = Math.Min(least, Depth(p[0], p[2]));
		}
		return least;
	}

	// open water between minDist and maxDist from `from`, within `spread` radians of `angle`, the way there all at
	// least `depth` deep
	static bool FindWater(vector from, float angle, float spread, float minDist, float maxDist, float depth, out vector spot)
	{
		for (int i = 0; i < 14; i++)
		{
			float a = angle + Math.RandomFloat(-spread, spread) * (0.4 + 0.6 * i / 13.0);
			float d = Math.RandomFloat(minDist, maxDist);
			vector p = from + Vector(Math.Sin(a) * d, 0, Math.Cos(a) * d);
			if (Depth(p[0], p[2]) < depth || !WaterPath(from, p, depth))
				continue;
			spot = p;
			return true;
		}
		return false;
	}

	// nothing standing on the ground about a spot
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

	// a beach to come ashore on within maxDist of a spot in the sea, for a 14 m whale: where the water gets shallow
	// along one of 24 ways out, the whale's middle 2 m past the waterline, its head up the beach (heading), the
	// ground under it gently sloping and open
	static bool FindBeach(vector from, float maxDist, out vector spot, out vector heading)
	{
		float best = maxDist + 1;
		bool found = false;
		for (int k = 0; k < 24; k++)
		{
			float angle = k * Math.PI2 / 24;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			for (float d = 3; d <= maxDist; d += 3)
			{
				vector p = from + dir * d;
				if (Depth(p[0], p[2]) >= 1.0)
					continue;
				if (d < best && BeachFits(p + dir * 2.0, dir))
				{
					best = d;
					found = true;
					spot = p + dir * 2.0;
					spot[1] = g_Game.SurfaceY(spot[0], spot[2]);
					heading = dir;
				}
				break;
			}
		}
		return found;
	}

	// a whale lying at `mid` facing `dir` fits: the ground under its head and middle land or shallows, no steep
	// slope along it, nothing standing there
	static bool BeachFits(vector mid, vector dir)
	{
		float lastY = g_Game.SurfaceY(mid[0] - dir[0] * 6, mid[2] - dir[2] * 6);
		for (float s = -4; s <= 6; s += 2)
		{
			vector p = mid + dir * s;
			if (Depth(p[0], p[2]) > 1.5)
				return false;
			float y = g_Game.SurfaceY(p[0], p[2]);
			if (Math.AbsFloat(y - lastY) > 1.2)
				return false;
			lastY = y;
			vector n = g_Game.SurfaceGetNormal(p[0], p[2]);
			if (n[1] < 0.88)
				return false;
		}
		return OpenGround(mid, 4.0) && OpenGround(mid + dir * 5.0, 3.0);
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
		s = Math.Clamp(vector.Dot(p0 + u * q - o, d) / a, 0, len);
		at = o + d * s;
		return vector.Distance(at, p0 + u * q);
	}
};

// every whale on the server, both forms (the spawner's counts)
class geb_WhalePod
{
	static ref array<EntityAI> s_GebAll;

	static void Add(EntityAI whale)
	{
		if (!s_GebAll)
			s_GebAll = new array<EntityAI>();
		s_GebAll.Insert(whale);
	}

	static void Remove(EntityAI whale)
	{
		if (!s_GebAll)
			return;
		int i = s_GebAll.Find(whale);
		if (i >= 0)
			s_GebAll.Remove(i);
	}

	// how many swimming (or beached) whales there are, within `radius` of pos (radius <= 0: anywhere)
	static int Count(vector pos, float radius, bool swimming)
	{
		if (!s_GebAll)
			return 0;
		int n = 0;
		foreach (EntityAI whale : s_GebAll)
		{
			if (!whale)
				continue;
			bool swims = geb_WhaleSwim.Cast(whale) != null;
			if (swims != swimming)
				continue;
			if (radius > 0 && vector.Distance(whale.GetPosition(), pos) > radius)
				continue;
			n++;
		}
		return n;
	}
};

/*
	The beached whale: an animal on the cow's AI whose clips never move it, kept where it lies. On a client, its
	clips' blow event (Sound id 1) puts the spray on its blowhole. Made in water it floats in, it swims instead.
*/
class geb_Whale extends AnimalBase
{
	static const float STRANDED_HOURS = 2.5;	// a live whale on the sand dies within this (its weight crushes it)
	static const int BLOW_SOUND = 1;			// the clips' Sound event for a blow (tools/whale/export_anms.py SOUND)
	static const vector BLOWHOLE = "0 1.07 0.80";	// the blowholes from the Skull bone's joint (the rest pose)

	protected vector m_GebPin;
	protected vector m_GebPinDir;
	protected bool m_GebPinned;

	override void EEInit()
	{
		super.EEInit();
		if (!g_Game.IsServer())
			return;

		geb_WhalePod.Add(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebThink, 2000, true);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebToSea, 300, false);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (!g_Game.IsServer())
			return;

		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebToSea);
		geb_WhalePod.Remove(this);
	}

	// server, a moment after it is made: in water it floats in (put there by hand; the spawner and the swimming
	// whales leave it only on beaches and in shallows), the swimming whale instead, with the health it has, off
	// swimming; dead, drifting ashore belly up
	protected void GebToSea()
	{
		vector pos = GetPosition();
		if (geb_WhaleMath.Depth(pos[0], pos[2]) < geb_WhaleMath.AFLOAT_WATER)
			return;

		int flags = ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
		vector at = Vector(pos[0], geb_WhaleMath.WaterY(pos[0], pos[2]) - geb_WhaleMath.CRUISE_DEPTH, pos[2]);
		geb_WhaleSwim whale = geb_WhaleSwim.Cast(g_Game.CreateObjectEx("geb_WhaleSwim", at, flags));
		if (!whale)
			return;
		if (IsAlive())
		{
			whale.GebTakeHealth(GetHealth("", "Health"), GetHealth("Zone_Head", "Health"));
			whale.GebStartAt(at, GetDirection());
		}
		else
		{
			whale.GebStartFloat(at);
		}
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		geb_WhalePod.Remove(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);
		if (g_Game.IsServer())
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
	}

	// server, every two seconds: back where it lies if the AI nudged it (a move of more than 20 m is someone placing
	// it: that is where it lies now); a little weaker
	void GebThink()
	{
		if (!IsAlive())
			return;

		vector pos = GetPosition();
		if (!m_GebPinned || vector.Distance(pos, m_GebPin) > 20)
		{
			m_GebPin = pos;
			m_GebPinDir = GetDirection();
			m_GebPinned = true;
		}
		else if (vector.Distance(pos, m_GebPin) > 0.3 || vector.Dot(GetDirection(), m_GebPinDir) < 0.995)
		{
			SetPosition(m_GebPin);
			SetDirection(m_GebPinDir);
		}
		float most = g_Game.ConfigGetFloat("CfgVehicles " + GetType() + " DamageSystem GlobalHealth Health hitpoints");
		AddHealth("", "Health", -most * 2.0 / (STRANDED_HOURS * 3600.0));
	}

	// the clips' sounds, and on a blow its spray
	override void OnSoundEvent(int event_id, string event_user_string)
	{
		super.OnSoundEvent(event_id, event_user_string);
		if (event_id != BLOW_SOUND || g_Game.IsDedicatedServer())
			return;

		int bone = GetBoneIndexByName("Skull");
		vector at = GetPosition() + VectorToParent(Vector(0, 2.62, 3.70));
		if (bone >= 0)
			at = GetBonePositionWS(bone) + VectorToParent(BLOWHOLE);
		ParticleManager.GetInstance().PlayInWorld(ParticleList.GEB_WHALE_BLOW_LAND, at);
	}
};

/*
	The swimming whale. Server: the segment, the next one's choice, its health and the shots. Clients: where it is
	and how it moves this frame, from the segment it was sent; a local copy of the model to show it; its blows and
	splashes.
*/
class geb_WhaleSwim extends ItemBase
{
	// the model.cfg sources' ranges (tools/whale/swim.py RANGES): phase = (value - lo) / (hi - lo)
	static const float BODY_LO = -25;			// chest, skull
	static const float BODY_HI = 25;
	static const float JAW_LO = -5;
	static const float JAW_HI = 35;
	static const float TAIL_LO = -45;			// spine1, spine2, tail1-4
	static const float TAIL_HI = 45;
	static const float FLUKE_LO = -60;
	static const float FLUKE_HI = 60;
	static const float SWEEP_LO = -80;
	static const float SWEEP_HI = 80;
	static const float FLIP_LO = -90;			// raise, twist
	static const float FLIP_HI = 90;
	static const float BEND_LO = -60;
	static const float BEND_HI = 60;
	static const float SYNC_EVERY = 0.5;

	static ref array<geb_WhaleSwim> s_GebAll;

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
	protected int m_GebSegFlags;			// 1 a breath, 2 from rest, 4 to rest, 8 hurt, 16 dead
	protected float m_GebSegClock;

	// both sides
	protected float m_GebT;
	protected int m_GebSeenId = -1;
	protected bool m_GebFrameOn;
	protected float m_GebTurn = 1;		// -1 when the game has the model turned from the p3d (its head at -z)
	protected vector m_GebPos;
	protected vector m_GebFwd;
	protected vector m_GebUp;
	protected float m_GebPitch;			// degrees, + nose up
	protected float m_GebRoll;			// degrees
	protected float m_GebChest;
	protected float m_GebSkull;
	protected float m_GebJaw;
	protected float m_GebSpine1;
	protected float m_GebSpine2;
	protected float m_GebTail1;
	protected float m_GebTail2;
	protected float m_GebTail3;
	protected float m_GebTail4;
	protected float m_GebFluke;
	protected float m_GebSweepL;
	protected float m_GebRaiseL;
	protected float m_GebTwistL;
	protected float m_GebBendL;
	protected float m_GebSweepR;
	protected float m_GebRaiseR;
	protected float m_GebTwistR;
	protected float m_GebBendR;

	// server
	protected float m_GebSyncIn;
	protected float m_GebThinkIn;
	protected float m_GebQuietFor;
	protected float m_GebDeadFor;
	protected float m_GebSinceBreach = 120;
	protected int m_GebBreaths;			// breaths left before it sounds
	protected float m_GebSpeed = 1.6;
	protected vector m_GebHome;
	protected bool m_GebHasHome;
	protected float m_GebHealth = -1;
	protected float m_GebHeadHealth = -1;
	protected bool m_GebGone;

	// clients: the whale they see (a local object), what has been played this segment (a bit an effect's spray, the
	// bit 16 places up its sound) and how long a sound from the whale takes to reach the camera
	protected EntityAI m_GebLook;
	protected int m_GebSoundMask;
	protected float m_GebLag;

	void geb_WhaleSwim()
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

	void ~geb_WhaleSwim()
	{
		GebStopFrames();
	}

	override void EEInit()
	{
		super.EEInit();
		if (!s_GebAll)
			s_GebAll = new array<geb_WhaleSwim>();
		s_GebAll.Insert(this);
		if (g_Game.IsServer())
		{
			geb_WhalePod.Add(this);
			m_GebThinkIn = Math.RandomFloat(0.5, 1.0);
			m_GebBreaths = Math.RandomInt(3, 7);
			if (m_GebHealth < 0)
				GebTakeHealth(-1, -1);
			// spawned by hand, with no segment yet: off swimming from here, or ashore if this isn't the sea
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
			geb_WhalePod.Remove(this);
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

	// clients: the local copy of the whale they see, made on its first frame with a segment
	protected bool GebMakeLook()
	{
		if (m_GebLook)
			return true;
		m_GebLook = EntityAI.Cast(g_Game.CreateObjectEx("geb_WhaleSwimLook", m_GebPos, ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN));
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
	// health (server): the beached whale's config numbers; a dead one becomes the dead beached whale
	// ---------------------------------------------------------------------------------------------------------------

	float GebMaxHealth()
	{
		return g_Game.ConfigGetFloat("CfgVehicles geb_Whale DamageSystem GlobalHealth Health hitpoints");
	}

	float GebMaxHeadHealth()
	{
		return g_Game.ConfigGetFloat("CfgVehicles geb_Whale DamageSystem DamageZones Zone_Head Health hitpoints");
	}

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
		// the networked item moves only here, to where each segment starts (it keeps the whale in the network range
		// of the players near it; the shots work out where it is by themselves)
		GebEvaluate(0);
		vector mat[4];
		Math3D.DirectionAndUpMatrix(geb_WhaleMath.Flat(m_GebFwd), vector.Up, mat);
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
		return (m_GebSegFlags & 16) != 0;
	}

	protected void GebNow()
	{
		GebEvaluate(Math.Min(m_GebT, m_GebSegDur));
	}

	// the spot at cruising depth (never `v[1] = F(v)`: Enforce reads the whole vector passed in a statement that sets
	// one of its parts as a float)
	protected vector GebAtCruise(vector pos)
	{
		return Vector(pos[0], geb_WhaleMath.WaterY(pos[0], pos[2]) - geb_WhaleMath.CRUISE_DEPTH, pos[2]);
	}

	// the fluke stroke's phase (0-1) at the end of the current leg
	protected float GebStrokeEnd()
	{
		if (m_GebSegType != geb_WhaleSeg.SWIM)
			return 0;
		float ph = m_GebCy + m_GebSegDur / geb_WhaleMath.StrokePeriod(GebLegSpeed());
		return ph - Math.Floor(ph);
	}

	// the current leg's cruising speed (m/s), the slowing at the surface aside
	protected float GebLegSpeed()
	{
		float e = 0;
		if ((m_GebSegFlags & 2) != 0)
			e += geb_WhaleMath.EASE;
		if ((m_GebSegFlags & 4) != 0)
			e += geb_WhaleMath.EASE;
		float moving = m_GebSegDur;
		if ((m_GebSegFlags & 1) != 0)
			moving -= geb_WhaleMath.HangLost();
		float dist = vector.Distance(Vector(m_GebAx, 0, m_GebAz), Vector(m_GebBx, 0, m_GebBz));
		return dist / Math.Max(moving - 0.5 * e, 1.0);
	}

	// a leg on from `from` (cruising depth) along its heading, a breath on the way; from rest after something else,
	// to rest if what comes after won't be another leg
	protected bool GebStartLeg(vector from, vector heading, bool fromRest, bool toRest, int extra)
	{
		vector spot;
		float angle = Math.Atan2(heading[0], heading[2]);
		float spread = 0.7;
		if (m_GebHasHome && vector.Distance(Vector(from[0], 0, from[2]), Vector(m_GebHome[0], 0, m_GebHome[2])) > geb_WhaleMath.ROAM)
		{
			vector home = m_GebHome - from;
			angle = Math.Atan2(home[0], home[2]);
			spread = 0.35;
		}
		if (!geb_WhaleMath.FindWater(from, angle, spread, 26, 44, geb_WhaleMath.SWIM_WATER, spot))
		{
			if (!geb_WhaleMath.FindWater(from, angle, Math.PI, 18, 60, geb_WhaleMath.SWIM_WATER, spot))
				return false;
		}
		GebLegTo(from, GebAtCruise(spot), heading, fromRest, toRest, extra);
		return true;
	}

	// from shallows (put there by hand near the shore): a leg out to the nearest water deep enough to swim in, within
	// 400 m through water it floats in, which is its home now
	protected bool GebStartOut(vector from)
	{
		for (float d = 30; d <= 400; d += 30)
		{
			for (int k = 0; k < 16; k++)
			{
				float angle = k * Math.PI2 / 16;
				vector spot = from + Vector(Math.Sin(angle) * d, 0, Math.Cos(angle) * d);
				if (geb_WhaleMath.Depth(spot[0], spot[2]) < geb_WhaleMath.SWIM_WATER)
					continue;
				if (!geb_WhaleMath.WaterPath(from, spot, geb_WhaleMath.AFLOAT_WATER))
					continue;
				m_GebHome = spot;
				GebLegTo(from, GebAtCruise(spot), spot - from, true, false, 0);
				return true;
			}
		}
		return false;
	}

	// a leg from `from` to `spot` (both at cruising depth), setting off along `heading`
	protected void GebLegTo(vector from, vector spot, vector heading, bool fromRest, bool toRest, int extra)
	{
		m_GebSpeed = Math.Clamp(m_GebSpeed + Math.RandomFloat(-0.25, 0.25), 1.2, 2.0);
		float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(spot[0], 0, spot[2]));
		int flags = 1 | extra;
		float e = 0;
		if (fromRest)
		{
			flags |= 2;
			e += geb_WhaleMath.EASE;
		}
		if (toRest)
		{
			flags |= 4;
			e += geb_WhaleMath.EASE;
		}
		vector c = from + geb_WhaleMath.Flat(heading) * (0.35 * dist);
		c = Vector(c[0], GebStrokeEnd(), c[2]);
		float dur = geb_WhaleMath.LegDuration(dist, m_GebSpeed, e);
		GebSetSegment(geb_WhaleSeg.SWIM, from, spot, c, dur, Math.RandomInt(1, 1000000), flags);
	}

	// sounding: down here, under water 150-350 m on (as deep as the water lets it, at most 30 m), up there
	protected bool GebStartDive(vector from, vector heading, int extra)
	{
		vector spot;
		float angle = Math.Atan2(heading[0], heading[2]);
		float spread = 0.8;
		if (m_GebHasHome && vector.Distance(Vector(from[0], 0, from[2]), Vector(m_GebHome[0], 0, m_GebHome[2])) > geb_WhaleMath.ROAM * 0.6)
		{
			vector home = m_GebHome - from;
			angle = Math.Atan2(home[0], home[2]);
			spread = 0.5;
		}
		if (!geb_WhaleMath.FindWater(from, angle, spread, 150, 350, geb_WhaleMath.DIVE_WATER, spot))
			return false;
		spot = GebAtCruise(spot);
		float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(spot[0], 0, spot[2]));
		vector c = from + geb_WhaleMath.Flat(heading) * (0.4 * dist);
		float depth = Math.Min(30, geb_WhaleMath.MinDepth(from, c, spot) - 6);
		if (depth < 8)
			return false;
		c = Vector(c[0], depth, c[2]);
		float travel = Math.Max(dist - 0.7 * geb_WhaleMath.DIVE_DOWN, 20) / 1.6;
		float dur = geb_WhaleMath.DIVE_DOWN + travel + geb_WhaleMath.DIVE_UP;
		GebSetSegment(geb_WhaleSeg.DIVE, from, spot, c, dur, Math.RandomInt(1, 1000000), extra);
		return true;
	}

	// resting at the surface for half a minute to two minutes, drifting on
	protected void GebStartLog(vector from, vector heading)
	{
		float dur = Math.RandomFloat(35, 110);
		vector to = from + geb_WhaleMath.Flat(heading) * (Math.RandomFloat(0.08, 0.18) * dur);
		if (geb_WhaleMath.Depth(to[0], to[2]) < geb_WhaleMath.SWIM_WATER)
			to = from;
		GebSetSegment(geb_WhaleSeg.LOG, from, GebAtCruise(to), vector.Zero, dur, Math.RandomInt(1, 1000000), 0);
	}

	// a breach, where the water is deep enough for its run-up
	protected bool GebStartBreach(vector from, vector heading)
	{
		vector ahead = from + geb_WhaleMath.Flat(heading) * 30;
		if (!geb_WhaleMath.WaterPath(from, ahead, geb_WhaleMath.DIVE_WATER))
			return false;
		float depth = Math.RandomFloat(7, 9);
		GebSetSegment(geb_WhaleSeg.BREACH, from, GebAtCruise(ahead), Vector(0, depth, 0), geb_WhaleMath.BREACH_LEN, Math.RandomInt(1, 1000000), 0);
		m_GebSinceBreach = 0;
		return true;
	}

	// dead: belly up, drifting ashore (the nearest beach within 450 m), else lying on the water where it is
	void GebStartFloat(vector from)
	{
		vector beach;
		vector heading;
		float surface = geb_WhaleMath.WaterY(from[0], from[2]);
		if (geb_WhaleMath.FindBeach(from, 450, beach, heading))
		{
			float dist = vector.Distance(Vector(from[0], 0, from[2]), Vector(beach[0], 0, beach[2]));
			GebSetSegment(geb_WhaleSeg.FLOAT, from, beach, Vector(surface, 0, 0), dist / geb_WhaleMath.FLOAT_SPEED, Math.RandomInt(1, 1000000), 16);
			return;
		}
		GebSetSegment(geb_WhaleSeg.FLOAT, from, from, Vector(surface, 0, 0), 120, Math.RandomInt(1, 1000000), 16);
	}

	// spawned (the spawner, or by hand): it starts swimming from here (from shallows, out to deeper water first), or
	// rests at the surface if it can't
	void GebStartAt(vector pos, vector heading)
	{
		m_GebHome = pos;
		m_GebHasHome = true;
		vector from = GebAtCruise(pos);
		if (!GebStartLeg(from, heading, true, false, 0) && !GebStartOut(from))
			GebSetSegment(geb_WhaleSeg.LOG, from, from, vector.Zero, 40, Math.RandomInt(1, 1000000), 0);
	}

	// made by hand with no segment: off swimming from here, or ashore if this isn't water it floats in
	protected void GebBootstrap()
	{
		if (m_GebSegId > 0 || m_GebGone)
			return;

		vector pos = GetPosition();
		if (geb_WhaleMath.Depth(pos[0], pos[2]) >= geb_WhaleMath.AFLOAT_WATER)
		{
			GebStartAt(pos, GetDirection());
			return;
		}
		GebBecomeLand(Vector(pos[0], g_Game.SurfaceY(pos[0], pos[2]), pos[2]), GetDirection(), false);
	}

	// what it does next, when a segment ends
	protected void GebNext()
	{
		vector heading = geb_WhaleMath.Flat(m_GebFwd);
		if (m_GebSegType == geb_WhaleSeg.FLOAT)
		{
			vector b = GebB();
			if (vector.Distance(GebA(), b) > 0.5)
				GebBecomeLand(b, heading, true);
			else
				GebStartFloat(m_GebPos);
			return;
		}

		vector here = GebAtCruise(m_GebPos);
		int last = m_GebSegType;
		if (last == geb_WhaleSeg.DIVE || last == geb_WhaleSeg.BREACH)
			m_GebBreaths = Math.RandomInt(3, 7);
		else if (last == geb_WhaleSeg.SWIM)
			m_GebBreaths--;

		// a leg that came to rest: something else now (its breaths done, it sounds; else now and then a breach,
		// or a rest at the surface)
		if (last == geb_WhaleSeg.SWIM && (m_GebSegFlags & 4) != 0)
		{
			if (m_GebBreaths <= 0 && GebStartDive(here, heading, 0))
				return;
			if (Math.RandomFloat(0, 1) < 0.12 && m_GebSinceBreach > 300 && GebStartBreach(here, heading))
				return;
			GebStartLog(here, heading);
			return;
		}

		// leg after leg, the one that ends its breaths (or now and then another) coming to rest at its end
		bool fromRest = last != geb_WhaleSeg.SWIM;
		bool toRest = m_GebBreaths <= 1 || Math.RandomFloat(0, 1) < 0.12;
		if (GebStartLeg(here, heading, fromRest, toRest, 0))
			return;
		// hemmed in by shallows: back toward home, or resting where it is
		if (m_GebHasHome)
		{
			vector toward = geb_WhaleMath.Flat(m_GebHome - here);
			if (GebStartLeg(here, toward, true, true, 0))
				return;
		}
		GebStartLog(here, heading);
	}

	// removed a moment later (not from inside its own frame)
	protected void GebRemove()
	{
		m_GebGone = true;
		geb_WhalePod.Remove(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	// ashore: the beached whale (alive, with what health it has, or dead to be skinned)
	protected void GebBecomeLand(vector pos, vector heading, bool dead)
	{
		if (m_GebGone)
			return;
		EntityAI whale = EntityAI.Cast(g_Game.CreateObjectEx("geb_Whale", pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		if (whale)
		{
			vector flat = Vector(heading[0], 0, heading[2]);
			if (flat.Length() > 0.1)
				whale.SetDirection(flat.Normalized());
			if (dead)
			{
				whale.SetHealth("", "", 0);
			}
			else
			{
				whale.SetHealth("Zone_Head", "Health", Math.Max(1, m_GebHeadHealth));
				whale.SetHealth("", "Health", Math.Max(1, m_GebHealth));
			}
		}
		GebRemove();
	}

	// hit (server): the round's damage, more on the head; hurt, it groans and sounds; dead, it floats
	void GebHurt(float damage, bool head, vector from)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead())
			return;

		float taken = damage;
		if (head)
		{
			taken = damage * 2;
			m_GebHeadHealth -= taken;
		}
		m_GebHealth -= taken;
		bool dead = m_GebHealth <= 0 || (head && m_GebHeadHealth <= 0.1 * GebMaxHeadHealth());
		GebNow();
		vector here = m_GebPos;
		if (dead)
		{
			GebStartFloat(here);
			return;
		}
		// hurt at the surface or cruising: it groans and sounds (or swims off hard), from where it is; diving or in
		// the middle of a breach, it carries on
		if (m_GebSegType != geb_WhaleSeg.SWIM && m_GebSegType != geb_WhaleSeg.LOG)
			return;
		vector away = geb_WhaleMath.Flat(here - from);
		if (!GebStartDive(here, away, 8))
			GebStartLeg(here, away, false, false, 8);
	}

	// where it will be `ahead` seconds from now (for the shot check)
	protected void GebPredict(float ahead)
	{
		GebEvaluate(Math.Min(m_GebT + ahead, m_GebSegDur));
	}

	// a weapon fired (server): any swimming whale the shot meets is hit
	static void GebOnShot(Weapon_Base weapon, string ammoType)
	{
		if (!weapon || !s_GebAll)
			return;

		vector muzzle = weapon.ModelToWorld(weapon.GetSelectionPositionMS("usti hlavne"));
		vector breech = weapon.ModelToWorld(weapon.GetSelectionPositionMS("konec hlavne"));
		vector dir = muzzle - breech;
		if (dir.Length() < 0.01)
			return;
		dir = dir.Normalized();
		float speed = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " typicalSpeed");
		if (speed < 50)
			speed = 400;
		float damage = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " DamageApplied Health damage");
		int pellets = g_Game.ConfigGetInt("CfgAmmo " + ammoType + " projectilesCount");
		array<geb_WhaleSwim> hit = new array<geb_WhaleSwim>();
		array<bool> heads = new array<bool>();
		array<float> amounts = new array<float>();
		foreach (geb_WhaleSwim whale : s_GebAll)
		{
			if (!whale || whale.GebIsDeadOrGone())
				continue;

			float range = vector.Distance(whale.GetPosition(), muzzle);
			if (range > 400)
				continue;
			bool head;
			float spread = 0;
			if (pellets > 1)
				spread = 0.1 + range * 0.02;
			if (!whale.GebShotMeets(muzzle, dir, speed, spread, head))
				continue;

			float dealt = damage;
			if (pellets > 1)
				dealt = damage * pellets * Math.Clamp(8.0 / Math.Max(range, 1), 0.15, 1);
			hit.Insert(whale);
			heads.Insert(head);
			amounts.Insert(dealt);
		}
		for (int i = 0; i < hit.Count(); i++)
			hit[i].GebHurt(amounts[i], heads[i], muzzle);
	}

	bool GebIsDeadOrGone()
	{
		return m_GebGone || m_GebSegId <= 0 || GebDead();
	}

	// does a shot from `muzzle` along `dir` meet it where it will be when the bullet gets there? Its body a capsule
	// along its middle line; the part it meets out of the water or less than 30 cm under it. head: in front of the
	// eyes' line
	bool GebShotMeets(vector muzzle, vector dir, float speed, float spread, out bool head)
	{
		GebNow();
		float range = vector.Distance(m_GebPos, muzzle);
		GebPredict(range / speed);
		vector p0 = m_GebPos + m_GebFwd * geb_WhaleMath.BODY_REAR;
		vector p1 = m_GebPos + m_GebFwd * geb_WhaleMath.BODY_FRONT;
		vector fwd = m_GebFwd;
		vector mid = m_GebPos;
		GebNow();
		vector at;
		float d = geb_WhaleMath.RaySegment(muzzle, dir, range + 15, p0, p1, at);
		if (d > geb_WhaleMath.BODY_RADIUS + spread)
			return false;
		head = vector.Dot(at - mid, fwd) > geb_WhaleMath.HEAD_FROM;
		return at[1] > geb_WhaleMath.WaterY(at[0], at[2]) - 0.3;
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

	// clients: the local copy placed where the whale is this frame, its bones turned, its sounds and spray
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
		float away = vector.Distance(g_Game.GetCurrentCameraPosition(), m_GebPos);
		m_GebLag = Math.Min(away / geb_WhaleMath.SOUND_SPEED, 3.0);
		GebEffects();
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
		m_GebThinkIn = 1.0;
		m_GebSinceBreach += 1.0;

		GebNow();
		if (GebDead())
		{
			m_GebDeadFor += 1.0;
			if (m_GebDeadFor > 1800)
				GebRemove();
			return;
		}
		// nobody within 2 km for three minutes: gone (the spawner puts whales where players are)
		if (geb_WhaleMath.NearestPlayer(m_GebPos) > 2000)
			m_GebQuietFor += 1.0;
		else
			m_GebQuietFor = 0;
		if (m_GebQuietFor > 180)
			GebRemove();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		if (m_GebSegId != m_GebSeenId)
		{
			m_GebSeenId = m_GebSegId;
			m_GebT = m_GebSegClock;
			m_GebSoundMask = 0;
		}
		else if (Math.AbsFloat(m_GebT - m_GebSegClock) > 0.3)
		{
			m_GebT = m_GebSegClock;
		}
	}

	// ---------------------------------------------------------------------------------------------------------------
	// the pose at time t into the segment: m_GebPos, m_GebFwd, m_GebUp and the channels (tools/whale/swim.py
	// Segment.evaluate, the same motions)
	// ---------------------------------------------------------------------------------------------------------------

	// swimming: the flippers out to the sides, a little down and back
	protected void GebNeutral()
	{
		m_GebChest = 0;
		m_GebSkull = 0;
		m_GebJaw = 0;
		m_GebSpine1 = 0;
		m_GebSpine2 = 0;
		m_GebTail1 = 0;
		m_GebTail2 = 0;
		m_GebTail3 = 0;
		m_GebTail4 = 0;
		m_GebFluke = 0;
		m_GebSweepL = -12;
		m_GebRaiseL = -8;
		m_GebTwistL = 0;
		m_GebBendL = 0;
		m_GebSweepR = -12;
		m_GebRaiseR = -8;
		m_GebTwistR = 0;
		m_GebBendR = 0;
	}

	// the flukes beating: a wave down the tail stock, the flukes trailing it; the front pitching against it
	protected void GebStroke(float phase, float amount, float size)
	{
		float w = Math.PI2 * phase;
		float k = amount * size;
		m_GebSpine2 += k * 1.5 * Math.Sin(w);
		m_GebTail1 += k * 3.0 * Math.Sin(w - 0.35);
		m_GebTail2 += k * 5.0 * Math.Sin(w - 0.7);
		m_GebTail3 += k * 7.0 * Math.Sin(w - 1.05);
		m_GebTail4 += k * 8.0 * Math.Sin(w - 1.4);
		m_GebFluke += k * 14.0 * Math.Sin(w - 2.1);
		m_GebChest += k * 0.8 * Math.Sin(w + 1.2);
		m_GebTwistL += amount * 4.0 * Math.Sin(w + 0.6);
		m_GebTwistR += amount * 4.0 * Math.Sin(w + 0.6);
	}

	// coming up for a breath from cruising depth, the breath starting at t0: rise, pitch, the hump's arch and how
	// far the head is held up while it breathes
	protected void GebBreath(float t, float t0, out float rise, out float pitch, out float arch, out float held)
	{
		float u = t - t0;
		rise = 0;
		pitch = 0;
		arch = 0;
		held = 0;
		if (u < 0 || u > geb_WhaleMath.BREATH_LEN)
			return;
		float up = geb_WhaleMath.CRUISE_DEPTH - geb_WhaleMath.SURFACE_DEPTH + 0.15;
		float r = geb_WhaleMath.BREATH_RISE;
		float roll = geb_WhaleMath.ROLL_AT;
		rise = up * geb_WhaleMath.Smooth(u / r) * (1 - geb_WhaleMath.Smooth((u - roll - 1.7) / geb_WhaleMath.BREATH_SINK));
		// nose up to bring the blowholes out, held up a little while it breathes, then over forward as the back
		// rolls through
		held = geb_WhaleMath.Smooth(u / r) * (1 - geb_WhaleMath.Smooth((u - roll) / 1.2));
		pitch = geb_WhaleMath.HEAD_UP * held + 3.0 * geb_WhaleMath.Bump(u, 0.3 * r, 0.6 * r, 0.5, 1.5);
		pitch -= 9.0 * geb_WhaleMath.Bump(u, roll, 1.6, 0.6, 2.4);
		arch = geb_WhaleMath.Bump(u, roll + 0.1, 1.5, 0.6, 2.2);
	}

	// a breath's bones: the back rolling over (arch), the head lifted while it breathes (held)
	protected void GebArch(float arch, float held)
	{
		m_GebSpine1 -= 6.0 * arch;
		m_GebSpine2 -= 4.0 * arch;
		m_GebTail1 += 5.0 * arch;
		m_GebChest -= 3.0 * arch;
		m_GebSkull += geb_WhaleMath.HEAD_LIFT * held;
		m_GebChest += 1.5 * held;
	}

	protected void GebEvaluate(float t)
	{
		vector a = GebA();
		vector b = GebB();
		m_GebFwd = geb_WhaleMath.Flat(b - a);
		m_GebPos = a;
		m_GebPitch = 0;
		m_GebRoll = 0;
		GebNeutral();

		switch (m_GebSegType)
		{
			case geb_WhaleSeg.SWIM:
				GebEvalSwim(t, a, b);
				break;
			case geb_WhaleSeg.DIVE:
				GebEvalDive(t, a, b);
				break;
			case geb_WhaleSeg.LOG:
				GebEvalLog(t, a, b);
				break;
			case geb_WhaleSeg.BREACH:
				GebEvalBreach(t, a, b);
				break;
			case geb_WhaleSeg.FLOAT:
				GebEvalFloat(t, a, b);
				break;
		}

		// the pitch and the roll on the heading
		vector side = vector.Up * m_GebFwd;
		side = side.Normalized();
		float p = m_GebPitch * Math.DEG2RAD;
		vector fwd = geb_WhaleMath.Rotate(m_GebFwd, side, -p);
		vector up = geb_WhaleMath.Rotate(vector.Up, side, -p);
		m_GebUp = geb_WhaleMath.Rotate(up, fwd, m_GebRoll * Math.DEG2RAD);
		m_GebFwd = fwd;
	}

	protected void GebEvalSwim(float t, vector a, vector b)
	{
		float dur = m_GebSegDur;
		vector c = GebC();
		float eIn = 0;
		float eOut = 0;
		if ((m_GebSegFlags & 2) != 0)
			eIn = geb_WhaleMath.EASE;
		if ((m_GebSegFlags & 4) != 0)
			eOut = geb_WhaleMath.EASE;
		// the leg's own clock: slowed at the surface while it breathes
		float slow = 0;
		float lost = 0;
		float moving = dur;
		if ((m_GebSegFlags & 1) != 0)
		{
			slow = geb_WhaleMath.Hang(t, geb_WhaleMath.BreathStart(dur), lost);
			moving = dur - geb_WhaleMath.HangLost();
		}
		float u = geb_WhaleMath.Ease2(t - lost, moving, eIn, eOut);
		vector p = geb_WhaleMath.Bezier(a, c, b, u);
		vector tan = geb_WhaleMath.BezierTangent(a, c, b, Math.Clamp(u, 0.02, 0.98));
		vector tan2 = geb_WhaleMath.BezierTangent(a, c, b, Math.Clamp(u + 0.03, 0.02, 0.98));
		m_GebFwd = geb_WhaleMath.Flat(tan);
		vector f2 = geb_WhaleMath.Flat(tan2);
		vector cr = m_GebFwd * f2;
		float turn = Math.Atan2(cr[1], vector.Dot(m_GebFwd, f2)) * Math.RAD2DEG;
		float on = 1;
		if ((m_GebSegFlags & 2) != 0)
			on *= geb_WhaleMath.Smooth(t / geb_WhaleMath.EASE);
		if ((m_GebSegFlags & 4) != 0)
			on *= geb_WhaleMath.Smooth((dur - t) / geb_WhaleMath.EASE);
		GebStroke(c[1] + t / geb_WhaleMath.StrokePeriod(GebLegSpeed()), on * (1 - 0.7 * slow), 1.0);
		// banking into turns, the inside flipper dipping
		m_GebRoll = Math.Clamp(-turn * 18.0, -12, 12) * on;
		m_GebRaiseL += 0.4 * m_GebRoll;
		m_GebRaiseR -= 0.4 * m_GebRoll;
		float y = a[1] + (b[1] - a[1]) * u;
		if ((m_GebSegFlags & 1) != 0)
		{
			float rise;
			float pitch;
			float arch;
			float held;
			GebBreath(t, geb_WhaleMath.BreathStart(dur), rise, pitch, arch, held);
			y += rise;
			m_GebPitch += pitch;
			GebArch(arch, held);
		}
		m_GebPos = Vector(p[0], y, p[2]);
	}

	protected void GebEvalDive(float t, vector a, vector b)
	{
		float dur = m_GebSegDur;
		vector c = GebC();
		float depth = c[1];
		float down = geb_WhaleMath.DIVE_DOWN;
		float upd = geb_WhaleMath.DIVE_UP;
		float travel = Math.Max(dur - down - upd, 1.0);
		vector start = a + m_GebFwd * (0.7 * down);
		vector cc = Vector(c[0], start[1], c[2]);
		float u;
		float y;
		float rise;
		float pitch;
		float arch;
		float held;
		if (t < down)
		{
			// a last breath (to DIVE_SHIFT + 3.4 s), then the hump (pitch going down, the back arched high), the
			// flukes coming up clear and standing, sliding down after it
			GebBreath(t, 0.0, rise, pitch, arch, held);
			m_GebSkull += geb_WhaleMath.HEAD_LIFT * held;
			m_GebChest += 1.5 * held;
			u = t - geb_WhaleMath.DIVE_SHIFT;
			float steep = geb_WhaleMath.Smooth((u - 4.0) / 3.6);
			float go = geb_WhaleMath.Smooth((u - 8.8) / 4.2);
			y = a[1] + rise;
			if (u >= 3.4)
				y = a[1] + rise * (1 - geb_WhaleMath.Smooth((u - 3.4) / 1.0));
			y += -1.4 * steep - (depth - 1.4) * go;
			m_GebPitch = pitch * (1 - steep) + geb_WhaleMath.DIVE_PITCH * steep * (1 - 0.6 * go);
			float hump = geb_WhaleMath.Smooth((u - 3.0) / 2.0) * (1 - geb_WhaleMath.Smooth((u - 7.5) / 2.0));
			float lift = geb_WhaleMath.Smooth((u - 5.5) / 2.5) * (1 - geb_WhaleMath.Smooth((u - 10.5) / 2.5));
			m_GebSpine1 -= 10.0 * hump;
			m_GebSpine2 -= 8.0 * hump;
			m_GebChest -= 6.0 * hump;
			m_GebTail1 += 6.0 * lift - 3.0 * hump;
			m_GebTail2 += 8.0 * lift - 3.0 * hump;
			m_GebTail3 += 8.0 * lift - 3.0 * hump;
			m_GebTail4 += 6.0 * lift - 3.0 * hump;
			m_GebFluke += 32.0 * lift;
			m_GebSweepL -= 20.0 * steep;
			m_GebSweepR -= 20.0 * steep;
			vector p0 = a + m_GebFwd * (0.7 * down * geb_WhaleMath.Smooth(t / down));
			m_GebPos = Vector(p0[0], y, p0[2]);
			return;
		}
		if (t < down + travel)
		{
			// under water to B, the flukes beating slowly
			float ease = Math.Min(6.0, travel / 3);
			u = geb_WhaleMath.Ease2(t - down, travel, ease, ease);
			vector p = geb_WhaleMath.Bezier(start, cc, b, u);
			m_GebFwd = geb_WhaleMath.Flat(geb_WhaleMath.BezierTangent(start, cc, b, Math.Clamp(u, 0.02, 0.98)));
			m_GebPos = Vector(p[0], a[1] - depth + (b[1] - a[1]) * u, p[2]);
			GebStroke((t - down) / 4.5, 1.0, 1.0);
			m_GebPitch = geb_WhaleMath.DIVE_PITCH * 0.4 * (1 - geb_WhaleMath.Smooth((t - down) / 4.0));
			return;
		}
		// up at B: rising nose up from the depth to cruising depth, then a breath
		m_GebFwd = geb_WhaleMath.Flat(geb_WhaleMath.BezierTangent(start, cc, b, 0.98));
		u = t - down - travel;
		float upRise = geb_WhaleMath.UP_RISE;
		if (u < upRise)
		{
			y = geb_WhaleMath.Hermite(b[1] - depth, 0.0, b[1], 0.0, upRise, u);
			m_GebPitch = 14.0 * geb_WhaleMath.Bump(u, 0.0, 2.0, upRise - 4.5, 2.5);
			GebStroke(u / 3.5, 1 - geb_WhaleMath.Smooth((u - (upRise - 2.0)) / 2.0), 1.0);
		}
		else
		{
			GebBreath(u, upRise, rise, pitch, arch, held);
			y = b[1] + rise;
			m_GebPitch = pitch;
			GebArch(arch, held);
		}
		vector p1 = b + m_GebFwd * (4.5 * geb_WhaleMath.Smooth(u / upd));
		m_GebPos = Vector(p1[0], y, p1[2]);
	}

	// logging: how far the head is up for a breath at t (0-1); a lift every LogPeriod from 4 s in, each done 3 s
	// before the end, its blow LOG_BLOW in
	protected float GebLogLift(float t, float dur, int seed)
	{
		if (t <= 4.0)
			return 0;
		float period = geb_WhaleMath.LogPeriod(seed);
		float k = t - 4.0 - Math.Floor((t - 4.0) / period) * period;
		if (t - k + geb_WhaleMath.LOG_LIFT > dur - 3.0)
			return 0;
		float rise = geb_WhaleMath.LOG_RISE;
		return geb_WhaleMath.Bump(k, 0.0, rise, geb_WhaleMath.LOG_LIFT - 2 * rise, rise);
	}

	// logging: how still it lies at t (0-1) for a breath: from 1.5 s before each lift (GebLogLift) to 1.5 s after
	protected float GebLogCalm(float t, float dur, int seed)
	{
		float period = geb_WhaleMath.LogPeriod(seed);
		float start = 4.0 + Math.Floor((t - 4.0) / period) * period;
		float calm = 0;
		for (int i = 0; i < 2; i++)
		{
			if (start >= 4.0 && start + geb_WhaleMath.LOG_LIFT <= dur - 3.0)
				calm = Math.Max(calm, geb_WhaleMath.Bump(t - start, -1.5, 1.5, geb_WhaleMath.LOG_LIFT, 1.5));
			start += period;
		}
		return calm;
	}

	protected void GebEvalLog(float t, vector a, vector b)
	{
		float dur = m_GebSegDur;
		int seed = m_GebSegSeed;
		vector p = a + (b - a) * (t / dur);
		float e = geb_WhaleMath.Smooth(t / 3.0) * geb_WhaleMath.Smooth((dur - t) / 3.0);
		// rocking on the swell, stilled for each breath (so the blowholes break the water as the head lifts)
		float bob = e * (1 - GebLogCalm(t, dur, seed));
		float y = p[1] + (geb_WhaleMath.CRUISE_DEPTH - geb_WhaleMath.SURFACE_DEPTH) * e + 0.06 * Math.Sin(Math.PI2 * t / 7.0) * bob;
		m_GebPitch = 0.8 * Math.Sin(Math.PI2 * t / 9.0) * bob;
		m_GebRoll = 2.0 * Math.Sin(Math.PI2 * t / 11.0 + seed) * bob;
		float lift = GebLogLift(t, dur, seed);
		m_GebSkull += geb_WhaleMath.HEAD_LIFT * lift;
		m_GebChest += 2.0 * lift;
		m_GebPitch += geb_WhaleMath.HEAD_UP * lift;
		y += geb_WhaleMath.LOG_UP * lift;
		float sc = Math.Sin(Math.PI2 * t / 6.0) * e;
		m_GebRaiseL += 6.0 * sc;
		m_GebRaiseR -= 6.0 * sc;
		m_GebTwistL += 10.0 * sc;
		m_GebTwistR += 10.0 * sc;
		m_GebFluke += 4.0 * Math.Sin(Math.PI2 * t / 8.0) * e;
		m_GebPos = Vector(p[0], y, p[2]);
	}

	protected void GebEvalBreach(float t, vector a, vector b)
	{
		vector c = GebC();
		float depth = c[1];
		float surf = a[1] + geb_WhaleMath.CRUISE_DEPTH;
		float side = 1;
		if (geb_WhaleMath.Rand(m_GebSegSeed, 2) >= 0.5)
			side = -1;
		float vy = geb_WhaleMath.BREACH_EXIT;
		float tAir = 2 * vy / geb_WhaleMath.G;
		float exitY = surf - 1.0;
		float t1 = geb_WhaleMath.BREACH_DOWN + geb_WhaleMath.BREACH_RISE;
		float roll = 0;
		float y;
		float fwd;
		float u;
		float k;
		if (t < geb_WhaleMath.BREACH_DOWN)
		{
			y = geb_WhaleMath.Hermite(a[1], 0.0, a[1] - depth, 0.0, geb_WhaleMath.BREACH_DOWN, t);
			m_GebPitch = -20.0 * geb_WhaleMath.Bump(t, 0.0, 1.2, 0.8, 1.8);
			GebStroke(t / 2.5, 1.0, 1.0);
			fwd = 1.5 * t;
		}
		else if (t < t1)
		{
			u = t - geb_WhaleMath.BREACH_DOWN;
			y = geb_WhaleMath.Hermite(a[1] - depth, 0.0, exitY, vy, geb_WhaleMath.BREACH_RISE, u);
			m_GebPitch = geb_WhaleMath.BREACH_PITCH * geb_WhaleMath.Smooth(u / (0.8 * geb_WhaleMath.BREACH_RISE));
			GebStroke(u / 1.0, 1.0, 1.6);
			fwd = 1.5 * geb_WhaleMath.BREACH_DOWN + 2.0 * u;
		}
		else if (t < t1 + tAir)
		{
			u = t - t1;
			y = exitY + vy * u - 0.5 * geb_WhaleMath.G * u * u;
			k = u / tAir;
			m_GebPitch = geb_WhaleMath.BREACH_PITCH * (1 - 0.35 * k) - 70.0 * geb_WhaleMath.Smooth((k - 0.55) / 0.45);
			roll = 110.0 * geb_WhaleMath.Smooth(k / 0.9) * side;
			fwd = 1.5 * geb_WhaleMath.BREACH_DOWN + 2.0 * geb_WhaleMath.BREACH_RISE + 3.0 * u;
			// the flippers flung out, the flukes trailing
			float fling = geb_WhaleMath.Smooth(k / 0.3);
			m_GebSweepL += 40.0 * fling;
			m_GebSweepR += 40.0 * fling;
			m_GebRaiseL += 50.0 * fling;
			m_GebRaiseR += 50.0 * fling;
			m_GebFluke += 10.0;
		}
		else
		{
			u = t - t1 - tAir;
			float back = m_GebSegDur - t1 - tAir;
			y = geb_WhaleMath.Hermite(exitY, -vy, a[1], 0.0, back, u);
			k = geb_WhaleMath.Smooth(u / (back * 0.6));
			m_GebPitch = (geb_WhaleMath.BREACH_PITCH * 0.65 - 70.0) * (1 - k);
			roll = 110.0 * side * (1 - geb_WhaleMath.Smooth(u / (back * 0.8)));
			fwd = 1.5 * geb_WhaleMath.BREACH_DOWN + 2.0 * geb_WhaleMath.BREACH_RISE + 3.0 * tAir + 2.0 * u * (1 - 0.5 * k);
			GebStroke(u / 3.5, geb_WhaleMath.Smooth((u - 2.0) / 3.0), 1.0);
		}
		m_GebRoll = roll;
		vector p = a + m_GebFwd * fwd;
		m_GebPos = Vector(p[0], y, p[2]);
	}

	// dead: rolled belly up, the flippers limp, bobbing as it drifts ashore
	protected void GebEvalFloat(float t, vector a, vector b)
	{
		float u = Math.Min(t / m_GebSegDur, 1.0);
		vector p = a + (b - a) * u;
		if (vector.Distance(a, b) < 0.1)
			m_GebFwd = geb_WhaleMath.Rotate(Vector(0, 0, 1), vector.Up, m_GebSegSeed * 0.01);
		float k = geb_WhaleMath.Smooth(t / 4.0);
		float side = 1;
		if (geb_WhaleMath.Rand(m_GebSegSeed, 1) >= 0.5)
			side = -1;
		m_GebRoll = 175.0 * side * k;
		m_GebPitch = 2.0 * Math.Sin(Math.PI2 * t / 8.0) * k;
		m_GebRaiseL += (18.0 - m_GebRaiseL) * k;
		m_GebRaiseR += (18.0 - m_GebRaiseR) * k;
		m_GebSweepL += (7.0 - m_GebSweepL) * k;
		m_GebSweepR += (7.0 - m_GebSweepR) * k;
		m_GebJaw += (12.0 - m_GebJaw) * k;
		m_GebFluke += (-8.0 - m_GebFluke) * k;
		float y = a[1] + (m_GebCx - geb_WhaleMath.FLOAT_DEPTH - a[1]) * k + 0.08 * Math.Sin(Math.PI2 * 0.25 * t) * k;
		// in the shallows it lies on the bottom
		y = Math.Max(y, g_Game.SurfaceY(p[0], p[2]) + 1.5);
		m_GebPos = Vector(p[0], y, p[2]);
	}

	// ---------------------------------------------------------------------------------------------------------------
	// clients: the bones, the sounds and the spray
	// ---------------------------------------------------------------------------------------------------------------

	protected float GebPhase(float value, float lo, float hi)
	{
		return Math.Clamp((value - lo) / (hi - lo), 0, 1);
	}

	// the local copy's bones (its model.cfg user sources)
	protected void GebApplyChannels()
	{
		EntityAI look = m_GebLook;
		look.ResetAnimationPhase("chest", GebPhase(m_GebChest, BODY_LO, BODY_HI));
		look.ResetAnimationPhase("skull", GebPhase(m_GebSkull, BODY_LO, BODY_HI));
		look.ResetAnimationPhase("jaw", GebPhase(m_GebJaw, JAW_LO, JAW_HI));
		look.ResetAnimationPhase("spine1", GebPhase(m_GebSpine1, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("spine2", GebPhase(m_GebSpine2, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("tail1", GebPhase(m_GebTail1, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("tail2", GebPhase(m_GebTail2, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("tail3", GebPhase(m_GebTail3, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("tail4", GebPhase(m_GebTail4, TAIL_LO, TAIL_HI));
		look.ResetAnimationPhase("fluke", GebPhase(m_GebFluke, FLUKE_LO, FLUKE_HI));
		look.ResetAnimationPhase("sweep_l", GebPhase(m_GebSweepL, SWEEP_LO, SWEEP_HI));
		look.ResetAnimationPhase("raise_l", GebPhase(m_GebRaiseL, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("twist_l", GebPhase(m_GebTwistL, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("bend_l", GebPhase(m_GebBendL, BEND_LO, BEND_HI));
		look.ResetAnimationPhase("sweep_r", GebPhase(m_GebSweepR, SWEEP_LO, SWEEP_HI));
		look.ResetAnimationPhase("raise_r", GebPhase(m_GebRaiseR, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("twist_r", GebPhase(m_GebTwistR, FLIP_LO, FLIP_HI));
		look.ResetAnimationPhase("bend_r", GebPhase(m_GebBendR, BEND_LO, BEND_HI));
	}

	// a point of the swimming model (relative to its origin) where it is this frame
	protected vector GebWorld(vector point)
	{
		vector right = m_GebUp * m_GebFwd;
		return m_GebPos + right * point[0] + m_GebUp * point[1] + m_GebFwd * point[2];
	}

	protected void GebPlay(string soundSet)
	{
		EffectSound sound = SEffectManager.PlaySoundOnObject(soundSet, m_GebLook);
		if (sound)
			sound.SetSoundAutodestroy(true);
	}

	// once per segment at its moment `at` (bit = which one): a particle where `point` is on the model then (on the
	// water's surface under it if onWater; none: particle -1) and a sound. The engine delays a sound by its distance
	// at the speed of sound, so the sound starts that much earlier (m_GebLag) and is heard as the spray is seen. A
	// client that joined more than 1.5 s late skips what it missed
	protected void GebEffectAt(float at, int bit, string soundSet, int particle, vector point, bool onWater = false)
	{
		int heard = bit << 16;
		float early = at - m_GebLag;
		if ((m_GebSoundMask & heard) == 0 && m_GebT >= early)
		{
			m_GebSoundMask |= heard;
			if (m_GebT <= early + 1.5)
				GebPlay(soundSet);
		}
		if ((m_GebSoundMask & bit) != 0 || m_GebT < at)
			return;
		m_GebSoundMask |= bit;
		if (particle < 0 || m_GebT > at + 1.5)
			return;
		vector where = GebWorld(point);
		if (onWater)
			where = Vector(where[0], geb_WhaleMath.WaterY(where[0], where[2]), where[2]);
		ParticleManager.GetInstance().PlayInWorld(particle, where);
	}

	// a breath's blow (the spray from the blowholes as they break the water, its sound with it) and the breath in
	// after it, the breath starting at t0; bit and bit * 2
	protected void GebBreathEffects(float t0, int bit)
	{
		float tb = t0 + geb_WhaleMath.BLOW_AT;
		GebEffectAt(tb, bit, "geb_Whale_Blow_SoundSet", ParticleList.GEB_WHALE_BLOW, geb_WhaleMath.BLOWHOLE);
		GebEffectAt(tb + geb_WhaleMath.INHALE_AFTER, bit * 2, "geb_Whale_Inhale_SoundSet", -1, vector.Zero);
	}

	protected void GebEffects()
	{
		float dur = m_GebSegDur;
		if ((m_GebSegFlags & 8) != 0)
			GebEffectAt(0, 1, "geb_Whale_Groan_SoundSet", -1, vector.Zero);

		if (m_GebSegType == geb_WhaleSeg.SWIM)
		{
			if ((m_GebSegFlags & 1) != 0)
				GebBreathEffects(geb_WhaleMath.BreathStart(dur), 2);
			return;
		}
		if (m_GebSegType == geb_WhaleSeg.DIVE)
		{
			GebBreathEffects(0, 2);
			GebEffectAt(geb_WhaleMath.POUR_AT, 8, "geb_Whale_Pour_SoundSet", ParticleList.GEB_WHALE_POUR, geb_WhaleMath.POUR_POINT);
			GebEffectAt(geb_WhaleMath.SPLASH_AT, 16, "geb_Whale_Splash_SoundSet", -1, vector.Zero);
			GebBreathEffects(dur - geb_WhaleMath.DIVE_UP + geb_WhaleMath.UP_RISE, 32);
			return;
		}
		if (m_GebSegType == geb_WhaleSeg.LOG)
		{
			// a breath each lift (GebLogLift), five at most in a segment
			float period = geb_WhaleMath.LogPeriod(m_GebSegSeed);
			float lift = 4.0;
			int bit = 2;
			while (lift + geb_WhaleMath.LOG_LIFT <= dur - 3.0 && bit <= 512)
			{
				GebBreathEffects(lift + geb_WhaleMath.LOG_BLOW - geb_WhaleMath.BLOW_AT, bit);
				lift += period;
				bit *= 4;
			}
			return;
		}
		if (m_GebSegType == geb_WhaleSeg.BREACH)
		{
			GebEffectAt(geb_WhaleMath.BreachSplash(), 2, "geb_Whale_Splash_SoundSet", -1, vector.Zero);
			GebEffectAt(geb_WhaleMath.BreachCrash(), 4, "geb_Whale_Crash_SoundSet", ParticleList.GEB_WHALE_CRASH, vector.Zero, true);
		}
	}
};

/*
	What a client sees of a swimming whale: a local object with the swimming model, made, placed and posed every
	frame by its geb_WhaleSwim. Nobody can take it.
*/
class geb_WhaleSwimLook extends ItemBase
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
	Whales near players: every WhalesCheckSeconds (a minute), for a few players by the sea (a few at a time), if fewer
	than WhalesMaxNearPlayer (1) whales are swimming within 1.5 km it looks for open water 250-900 m away at least
	DIVE_WATER deep, no player within 200 m of it, and puts a whale there; never more than WhalesMaxSwimming (6) on
	the server (whales nobody is near remove themselves). Now and then (STRAND_CHANCE a check) it strands a whale on a
	beach 150-600 m from a player, no player within 120 m, never more than WhalesMaxStranded (1) alive at once. The
	numbers and the switch (WhalesEnabled) are the server's settings (geb_GebsAnimalsSettings).
*/
class geb_WhaleSpawner
{
	static const float STRAND_CHANCE = 0.015;

	static void Start()
	{
		if (!g_Game.IsServer())
			return;
		geb_GebsAnimalsSettings settings = geb_GebsAnimalsConfig.Get();
		if (!settings.WhalesEnabled)
			return;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(Tick, settings.WhalesCheckSeconds * 1000, true);
	}

	static void Tick()
	{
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
			if (geb_WhalePod.Count(pos, 0, true) < settings.WhalesMaxSwimming && geb_WhalePod.Count(pos, 1500, true) < settings.WhalesMaxNearPlayer)
			{
				vector spot;
				if (FindSea(pos, spot))
					SpawnSwimming(spot, pos);
			}
			if (Math.RandomFloat(0, 1) < STRAND_CHANCE && CountBeachedAlive() < settings.WhalesMaxStranded)
				Strand(pos);
		}
	}

	static bool FindSea(vector around, out vector spot)
	{
		for (int i = 0; i < 30; i++)
		{
			float a = Math.RandomFloat(0, Math.PI2);
			float d = Math.RandomFloat(250, 900);
			float x = around[0] + Math.Sin(a) * d;
			float z = around[2] + Math.Cos(a) * d;
			if (geb_WhaleMath.Depth(x, z) < geb_WhaleMath.DIVE_WATER)
				continue;
			vector p = Vector(x, geb_WhaleMath.WaterY(x, z), z);
			if (geb_WhaleMath.NearestPlayer(p) < 200)
				continue;
			spot = p;
			return true;
		}
		return false;
	}

	static void SpawnSwimming(vector spot, vector player)
	{
		int flags = ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
		vector at = Vector(spot[0], spot[1] - geb_WhaleMath.CRUISE_DEPTH, spot[2]);
		geb_WhaleSwim whale = geb_WhaleSwim.Cast(g_Game.CreateObjectEx("geb_WhaleSwim", at, flags));
		if (!whale)
			return;
		// heading along the coast more or less: across the line to the player
		vector toPlayer = geb_WhaleMath.Flat(player - spot);
		vector heading = Vector(toPlayer[2], 0, -toPlayer[0]);
		if (Math.RandomFloat(0, 1) < 0.5)
			heading = -heading;
		whale.GebStartAt(at, heading);
	}

	static int CountBeachedAlive()
	{
		if (!geb_WhalePod.s_GebAll)
			return 0;
		int n = 0;
		foreach (EntityAI whale : geb_WhalePod.s_GebAll)
		{
			geb_Whale beached = geb_Whale.Cast(whale);
			if (beached && beached.IsAlive())
				n++;
		}
		return n;
	}

	static void Strand(vector around)
	{
		for (int i = 0; i < 12; i++)
		{
			float a = Math.RandomFloat(0, Math.PI2);
			float d = Math.RandomFloat(150, 600);
			vector p = around + Vector(Math.Sin(a) * d, 0, Math.Cos(a) * d);
			if (geb_WhaleMath.Depth(p[0], p[2]) < 3.0)
				continue;
			vector beach;
			vector heading;
			if (!geb_WhaleMath.FindBeach(p, 200, beach, heading))
				continue;
			if (geb_WhaleMath.NearestPlayer(beach) < 120)
				continue;
			EntityAI whale = EntityAI.Cast(g_Game.CreateObjectEx("geb_Whale", beach, ECE_PLACE_ON_SURFACE | ECE_INITAI));
			if (whale)
				whale.SetDirection(heading);
			return;
		}
	}
};

/*
	Every shot fired is checked against the swimming whales (they are scripted, so the engine's own hit test can't
	find them where they really are).
*/
modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);
		if (g_Game.IsServer())
			geb_WhaleSwim.GebOnShot(this, ammoType);
	}
};
