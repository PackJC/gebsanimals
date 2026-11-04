/*
	Mallards (tools/duck). A duck is in one of two forms, and swaps between them:
	- geb_Mallard / geb_MallardHen: on land, an animal on the hen's AI with its own skeleton and clips: it waddles,
	  grazes, preens, flaps and quacks. Every half second the server looks for players: one too close (closer the
	  more upright and quicker they are) and the duck springs into the air; one coming (1.8 times as far) and with
	  water within 25 m it walks in and swims off. Now and then it goes for a swim by itself.
	- geb_MallardFree / geb_MallardHenFree: off the AI, an item nobody can pick up that its script moves: swimming
	  and dabbling on ponds and rivers, walking in and out of the water, flying, falling shot, floating dead. Each
	  thing it does is a segment (where from, where to, how long, a seed for the small choices) the server sends to
	  the clients once; both work out where the duck is from it, the server for its shots and the clients for
	  what they see, so the flight is smooth without positions streaming. The networked item itself is a 2 mm
	  speck of its own (geb_mallard_net.p3d, as the sea lion's swimmer) and stays where its segment began: each
	  client draws a local copy of the model (geb_MallardFreeLook), placed every frame and its bones turned on the
	  model.cfg user sources (the same motions as tools/duck/anims.py). Until Cole's second retest the item wore
	  the drawn model with no animation sources and no texture, and the flying duck's wings never moved. Cole's first test (2026-10-25) drew the networked item and set its transform
	  on the client every frame: it never moved there, it sat head-down where it took off until the server landed
	  it, and then it was gone. Local objects are what vanilla moves on a client every frame (the hologram).
	Flushed, a duck springs up, climbs out, flies 50-110 m away from the player and glides in to land on water if
	there is some, else on open ground (where it becomes the land duck again); the rest of its flock follows.
	Cole's retest: the first flight "just shoots stright up into the air": a Bezier curve that climbed 12 m in its
	first 17 m, slowly. On the water a duck swims off from someone coming, and flies if they come on. The
	networked item stays at the take-off until the duck touches down, so whoever flushed it sees all of the
	flight (an item only goes to players within 150 m of it, networkRangeNear: hence landings no further than
	110 m). A land duck the AI walks into water up to its belly floats. A shot near scares them all. A gun fired
	at a free duck is checked against where the duck will be when the bullet gets there (the shooter has to lead
	a flying one); hit, it falls, floats ashore if it fell in the water, and lies there as a dead geb_Mallard to
	skin. geb_MallardSpawner puts small flocks on the water near players and takes away ducks nobody is near.
*/

// what a free duck is doing (its segment)
enum geb_MallardSeg
{
	IDLE = 0,		// on the water: floating, dabbling, upending, preening, a wing-flap, quacking
	SWIM,			// paddling from A to B, turning onto the way from the heading in C
	WALK,			// from A to B over the waterline, swimming where it's deep and waddling where it isn't
	FLY,			// from A (the take-off) to B (the landing): spring, climb, cruise, glide in, flare; the wings fold
	FALL,			// shot: falling from A with the velocity C until it lands at B
	FLOAT			// dead on the water, drifting from A to B (the shore)
}

class geb_MallardMath
{
	static const float WATERLINE = 0.115;			// model height that sits at the water surface
	static const float MIN_DEPTH = 0.25;			// water a duck swims on
	static const float SWIM_DEPTH = 0.12;			// water up to its belly: it floats from here (walking in, or the land duck wading)
	static const float SETTLE = 0.6;				// seconds after touching down that the wings take to fold
	// a flight (Cole's retest of the first one: "it just shoots stright up into the air doesnt actually simular
	// flying away"): it springs up off the ground or water, climbs out as it speeds up, cruises level, slows on a
	// shallow glide in, flares and touches down. Along the way it goes as these speeds say; its height is the
	// lowest of the climb line, the cruise and the glide line, the corners rounded
	// Cole's second retest, "it just shoots up in the air": the jump was 1.8 m nearly straight up and the climb
	// 22 degrees with the body pitched up to 45; now it leaves low and forward and climbs away at 15. His third,
	// "flies away too fast": it cruised at 14 m/s 12 m up; now 8 m/s 8 m up, speeding up and slowing down longer
	static const float SPRING_TIME = 0.5;			// the jump, wings beating hard
	static const float SPRING_UP = 1.2;				// metres up by the end of it
	static const float SPRING_SPEED = 3.0;			// m/s along the way at the end of it
	static const float MAX_PITCH = 30;				// degrees nose up, climbing
	static const float ACCEL_TIME = 3.0;			// seconds up to cruising speed
	static const float CRUISE_SPEED = 8.0;			// m/s in level flight
	static const float SLOW_TIME = 4.0;				// seconds slowing down on the glide in
	static const float FLARE_SPEED = 4.0;			// m/s as it flares
	static const float FLARE_TIME = 0.7;
	static const float LAND_SPEED = 0.5;			// m/s as it touches down
	static const float FLARE_HEIGHT = 0.5;			// metres over the landing when the flare begins
	static const float CLIMB = 15;					// degrees, climbing out
	static const float GLIDE = 12;					// degrees, gliding in
	static const float CRUISE_HEIGHT = 8.0;			// metres over the highest ground under the flight
	static const float ROUNDING = 8.0;				// metres: how softly the climb, cruise and glide run into each other
	static const float TURN_TIME = 0.7;				// seconds to turn onto its way (taking off, walking, swimming)

	// the water surface at x, z (and wet = deep enough to swim), or the ground there. GetWaterDepth alone: it
	// finds the pond under a point, or the sea, whatever height it is given (engine: the water surface less the
	// point's height, so the depth from the bottom up), and it is cheap. SurfaceIsPond is not: on the first test
	// the server logged "Unknown object class 'pond'" 1000 times a second while a duck walked out of a pond
	static float WaterY(float x, float z, out bool wet)
	{
		float ground = g_Game.SurfaceY(x, z);
		float depth = g_Game.GetWaterDepth(Vector(x, ground, z));
		wet = depth >= MIN_DEPTH;
		if (wet)
			return ground + depth;
		return ground;
	}

	// the duck's origin height at x, z: floating where it's deep, standing where it isn't
	static float RestY(float x, float z)
	{
		bool wet;
		float surface = WaterY(x, z, wet);
		float ground = g_Game.SurfaceY(x, z);
		if (wet)
			return Math.Max(surface - WATERLINE, ground);
		return ground;
	}

	static bool IsWater(vector pos)
	{
		bool wet;
		WaterY(pos[0], pos[2], wet);
		return wet;
	}

	static float Smooth(float x)
	{
		x = Math.Clamp(x, 0, 1);
		return x * x * (3 - 2 * x);
	}

	// a repeatable number in [0, 1) for a segment's seed and a slot
	static float Rand(int seed, int slot)
	{
		int s = seed % 1000;			// in its own int: inside a float expression % would be a float modulo, which Enforce has not
		float v = Math.Sin(s * 12.9898 + slot * 78.233) * 43758.5453;
		return v - Math.Floor(v);
	}

	// the cruising height of a flight from a to b: CRUISE_HEIGHT over the highest ground under it, and well over
	// both ends
	static float CruiseY(vector a, vector b)
	{
		float top = Math.Max(a[1], b[1]);
		float dist = vector.Distance(a, b);
		int steps = Math.Max(2, dist / 10);
		for (int i = 1; i < steps; i++)
		{
			float f = i * 1.0 / steps;
			vector p = a + (b - a) * f;
			top = Math.Max(top, g_Game.SurfaceY(p[0], p[2]));
		}
		return Math.Max(top + CRUISE_HEIGHT, Math.Max(a[1], b[1]) + 8);
	}

	// a flight's timing for a way `dist` long: its cruising speed (less on a short hop) and when each part ends:
	// t1 the spring, t2 speeding up, t3 the cruise, t4 slowing on the glide in, t5 the flare (touchdown)
	static void FlightPlan(float dist, out float speed, out float t1, out float t2, out float t3, out float t4, out float t5)
	{
		float ends = SPRING_SPEED * SPRING_TIME * 0.5 + (FLARE_SPEED + LAND_SPEED) * 0.5 * FLARE_TIME;
		float baseLen = ends + (SPRING_SPEED * ACCEL_TIME + FLARE_SPEED * SLOW_TIME) * 0.5;
		// the speed that leaves no level cruise at all
		float most = (dist - baseLen) * 2 / (ACCEL_TIME + SLOW_TIME);
		speed = Math.Max(Math.Min(CRUISE_SPEED, most), FLARE_SPEED);
		float cruise = Math.Max(0, dist - baseLen - speed * (ACCEL_TIME + SLOW_TIME) * 0.5);
		t1 = SPRING_TIME;
		t2 = t1 + ACCEL_TIME;
		t3 = t2 + cruise / speed;
		t4 = t3 + SLOW_TIME;
		t5 = t4 + FLARE_TIME;
	}

	// how far along the way a flight has come at time t (before scaling to the real distance)
	static float FlightAlong(float t, float speed, float t1, float t2, float t3, float t4, float t5)
	{
		float u = Math.Clamp(t, 0, t1);
		float x = SPRING_SPEED * u * u / (2 * t1);
		if (t <= t1)
			return x;
		u = Math.Min(t, t2) - t1;
		x += SPRING_SPEED * u + (speed - SPRING_SPEED) * u * u / (2 * (t2 - t1));
		if (t <= t2)
			return x;
		u = Math.Min(t, t3) - t2;
		x += speed * u;
		if (t <= t3)
			return x;
		u = Math.Min(t, t4) - t3;
		x += speed * u - (speed - FLARE_SPEED) * u * u / (2 * (t4 - t3));
		if (t <= t4)
			return x;
		u = Math.Min(t, t5) - t4;
		x += FLARE_SPEED * u - (FLARE_SPEED - LAND_SPEED) * u * u / (2 * (t5 - t4));
		return x;
	}

	static float SoftMin(float a, float b, float k)
	{
		float h = Math.Max(k - Math.AbsFloat(a - b), 0) / k;
		return Math.Min(a, b) - h * h * k * 0.25;
	}

	// the flight's height x metres along a way `dist` long from height y0 to y1: the climb line, the cruise and
	// the glide line, whichever is lowest, the corners rounded
	static float FlightLineY(float x, float dist, float y0, float y1, float cruiseY)
	{
		float xs = SPRING_SPEED * SPRING_TIME * 0.5;
		float xf = (FLARE_SPEED + LAND_SPEED) * 0.5 * FLARE_TIME;
		float climb = y0 + SPRING_UP + (x - xs) * Math.Tan(CLIMB * Math.DEG2RAD);
		float glide = y1 + FLARE_HEIGHT + (dist - xf - x) * Math.Tan(GLIDE * Math.DEG2RAD);
		return SoftMin(SoftMin(climb, cruiseY, ROUNDING), glide, ROUNDING);
	}

	// where a flight from a to b (cruising at cruiseY) is at time t
	static vector FlightPos(vector a, vector b, float cruiseY, float t)
	{
		vector flat = Vector(b[0] - a[0], 0, b[2] - a[2]);
		float dist = flat.Length();
		float speed;
		float t1;
		float t2;
		float t3;
		float t4;
		float t5;
		FlightPlan(dist, speed, t1, t2, t3, t4, t5);
		float total = FlightAlong(t5, speed, t1, t2, t3, t4, t5);
		float scale = 1;
		if (total > 0.01)
			scale = dist / total;
		float x = FlightAlong(t, speed, t1, t2, t3, t4, t5) * scale;
		vector dir = Vector(0, 0, 1);
		if (dist > 0.01)
			dir = flat * (1 / dist);
		float y;
		if (t < t1)
		{
			// the spring: up off the ground or water, slowing into the climb
			float yEnd = FlightLineY(FlightAlong(t1, speed, t1, t2, t3, t4, t5) * scale, dist, a[1], b[1], cruiseY);
			float s = t / t1;
			y = a[1] + (yEnd - a[1]) * (1 - (1 - s) * (1 - s));
		}
		else if (t < t4)
		{
			y = FlightLineY(x, dist, a[1], b[1], cruiseY);
		}
		else if (t < t5)
		{
			// the flare: down the last half metre, slowing, onto the landing
			float yStart = FlightLineY(FlightAlong(t4, speed, t1, t2, t3, t4, t5) * scale, dist, a[1], b[1], cruiseY);
			float f = (t - t4) / (t5 - t4);
			y = b[1] + (yStart - b[1]) * (1 - f) * (1 - f);
		}
		else
		{
			y = b[1];
		}
		vector p = a + dir * x;
		p[1] = y;
		return p;
	}

	// how long a flight from a to b takes, touching down and the wings folded
	static float FlightTime(vector a, vector b)
	{
		vector flat = Vector(b[0] - a[0], 0, b[2] - a[2]);
		float dist = flat.Length();
		float speed;
		float t1;
		float t2;
		float t3;
		float t4;
		float t5;
		FlightPlan(dist, speed, t1, t2, t3, t4, t5);
		return t5 + SETTLE;
	}

	// a flat heading turning from yaw0 (radians) onto the way's heading `to` over TURN_TIME, and how fast it is
	// turning (radians a second, + to the right) for the bank
	static vector TurnOnto(float yaw0, vector to, float t, out float rate)
	{
		float yaw1 = Math.Atan2(to[0], to[2]);
		float d = yaw1 - yaw0;
		while (d > Math.PI)
			d -= Math.PI2;
		while (d < -Math.PI)
			d += Math.PI2;
		float s = Math.Clamp(t / TURN_TIME, 0, 1);
		rate = d * 6 * s * (1 - s) / TURN_TIME;
		float yaw = yaw0 + d * Smooth(s);
		return Vector(Math.Sin(yaw), 0, Math.Cos(yaw));
	}

	static float Yaw(vector dir)
	{
		return Math.Atan2(dir[0], dir[2]);
	}

	static vector Rotate(vector v, vector axis, float rad)
	{
		vector k = axis.Normalized();
		float c = Math.Cos(rad);
		float s = Math.Sin(rad);
		return v * c + (k * v) * s + k * (vector.Dot(k, v) * (1 - c));
	}

	// somewhere to land, 50-110 m from `from`, away from `threat`: water if any (a spot with water all round it),
	// else open, level ground with nothing standing on it. No further: the networked item stays where the flight
	// began until the duck touches down and then moves there, and an item only goes to players within 150 m of it
	// (networkRangeNear), so a landing out past that was gone from the screen of whoever flushed it (Cole's third
	// retest: "sometimes dissapears when it lands")
	static bool FindLanding(vector from, vector threat, out vector target, out bool onWater)
	{
		vector away = Vector(from[0] - threat[0], 0, from[2] - threat[2]);
		float baseAngle;
		if (away.Length() < 0.5)
			baseAngle = Math.RandomFloat(0, Math.PI2);
		else
			baseAngle = Math.Atan2(away[0], away[2]);

		vector groundSpot;
		bool haveGround = false;
		for (int i = 0; i < 36; i++)
		{
			float angle = baseAngle + Math.RandomFloat(-1.2, 1.2);
			float dist = Math.RandomFloat(50, 110);
			float x = from[0] + Math.Sin(angle) * dist;
			float z = from[2] + Math.Cos(angle) * dist;
			bool wet;
			float y = WaterY(x, z, wet);
			if (wet && OpenWater(x, z))
			{
				target = Vector(x, y - WATERLINE, z);
				onWater = true;
				return true;
			}
			if (!wet && !haveGround && Depth(x, z) < 0.05 && OpenGround(x, z))
			{
				groundSpot = Vector(x, g_Game.SurfaceY(x, z), z);
				haveGround = true;
			}
		}
		if (!haveGround)
			return false;

		target = groundSpot;
		onWater = false;
		return true;
	}

	// water all round a spot (not a ditch or the very edge)
	static bool OpenWater(float x, float z)
	{
		bool wet;
		for (int k = 0; k < 4; k++)
		{
			float a = k * Math.PI * 0.5;
			WaterY(x + Math.Sin(a) * 2.5, z + Math.Cos(a) * 2.5, wet);
			if (!wet)
				return false;
		}
		return true;
	}

	static bool OpenGround(float x, float z)
	{
		vector n = g_Game.SurfaceGetNormal(x, z);
		if (n[1] < 0.9)
			return false;

		vector pos = Vector(x, g_Game.SurfaceY(x, z), z);
		array<Object> objects = new array<Object>();
		array<CargoBase> proxies = new array<CargoBase>();
		g_Game.GetObjectsAtPosition3D(pos, 3, objects, proxies);
		foreach (Object obj : objects)
		{
			if (obj.IsTree() || obj.IsBush() || obj.IsBuilding() || obj.IsRock() || obj.IsTransport())
				return false;
		}
		return true;
	}

	// a point on the shore near a spot on the water: the first dry ground along 12 directions, a little up the bank
	// (dry: a land duck in water up to its belly would float again at once)
	static bool FindShore(vector from, float maxDist, out vector shore)
	{
		float best = maxDist + 1;
		for (int k = 0; k < 12; k++)
		{
			float a = k * Math.PI2 / 12;
			for (float d = 1; d <= maxDist; d += 1)
			{
				float x = from[0] + Math.Sin(a) * d;
				float z = from[2] + Math.Cos(a) * d;
				if (Depth(x, z) >= 0.05)
					continue;

				if (d < best)
				{
					float x2 = from[0] + Math.Sin(a) * (d + 0.8);
					float z2 = from[2] + Math.Cos(a) * (d + 0.8);
					shore = Vector(x2, g_Game.SurfaceY(x2, z2), z2);
					best = d;
				}
				break;
			}
		}
		return best <= maxDist;
	}

	static float Depth(float x, float z)
	{
		float ground = g_Game.SurfaceY(x, z);
		return Math.Max(0, g_Game.GetWaterDepth(Vector(x, ground, z)));
	}

	// nothing a duck can't walk through within radius of pos (trees, rocks, buildings, vehicles)
	static bool Clear(vector pos, float radius)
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

	// a walk off the land into the water within maxDist of `from`, away from `threat` if it can help it: the spot
	// on the water a few metres out (target, at swimming height) and the water's surface. The way there is
	// stepped every metre: no steps over 0.6 m, nothing standing in it (looked at every 3 m)
	static bool FindWaterRoute(vector from, vector threat, float maxDist, out vector target, out float surface)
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
			for (float d = 1; d <= maxDist + 6; d += 1)
			{
				vector p = from + dir * d;
				float depth = Depth(p[0], p[2]);
				if (shore < 0)
				{
					if (depth >= SWIM_DEPTH)
					{
						shore = d;
						continue;
					}
					if (d > maxDist)
						break;
					float y = g_Game.SurfaceY(p[0], p[2]);
					int step = Math.Floor(d);
					bool look = step % 3 == 0;
					if (Math.AbsFloat(y - lastY) > 0.6 || (look && !Clear(p, 0.8)))
						break;
					lastY = y;
					continue;
				}
				// open water a little past the waterline
				if (d - shore >= 2 && depth >= MIN_DEPTH)
				{
					float score = d + 8 * Math.AbsFloat(turn);
					if (score < best)
					{
						best = score;
						found = true;
						bool wet;
						surface = WaterY(p[0], p[2], wet);
						target = Vector(p[0], surface - WATERLINE, p[2]);
					}
					break;
				}
				if (d - shore > 8)
					break;
			}
		}
		return found;
	}

	// the stance-scaled distance a player flushes a duck from (moving players scare them sooner)
	static float FlushDistance(PlayerBase player)
	{
		HumanMovementState state = new HumanMovementState();
		player.GetMovementState(state);
		float dist = 28;
		if (state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_CROUCH || state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_RAISEDCROUCH)
			dist = 16;
		else if (state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_PRONE || state.m_iStanceIdx == DayZPlayerConstants.STANCEIDX_RAISEDPRONE)
			dist = 8;
		if (state.m_iMovement >= DayZPlayerConstants.MOVEMENTIDX_RUN)
			dist *= 1.3;
		return dist;
	}

	static const float WARY = 1.8;					// times the flush distance a duck starts to move off (into the water, away)

	// the nearest player close enough to flush a duck at pos (scale WARY: to make it move off), or null
	static PlayerBase Threat(vector pos, float scale = 1.0)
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
			if (d < FlushDistance(player) * scale && d < best)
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
};

// every duck on the server, both forms (for the flock and the spawner's counts)
class geb_MallardFlock
{
	static ref array<EntityAI> s_GebDucks;

	static void Add(EntityAI duck)
	{
		if (!s_GebDucks)
			s_GebDucks = new array<EntityAI>();
		s_GebDucks.Insert(duck);
	}

	static void Remove(EntityAI duck)
	{
		if (!s_GebDucks)
			return;
		int i = s_GebDucks.Find(duck);
		if (i >= 0)
			s_GebDucks.Remove(i);
	}

	static int CountNear(vector pos, float radius)
	{
		if (!s_GebDucks)
			return 0;
		int n = 0;
		foreach (EntityAI duck : s_GebDucks)
		{
			if (duck && vector.Distance(duck.GetPosition(), pos) < radius)
				n++;
		}
		return n;
	}

	static int Count()
	{
		if (!s_GebDucks)
			return 0;
		return s_GebDucks.Count();
	}

	// the other ducks within `radius` of a duck that has just taken off follow it, a moment apart, to about
	// the same place
	static void FollowLeader(EntityAI leader, vector threat, vector landing, bool onWater, float radius)
	{
		if (!s_GebDucks)
			return;
		array<EntityAI> near = new array<EntityAI>();
		foreach (EntityAI duck : s_GebDucks)
		{
			if (duck && duck != leader && vector.Distance(duck.GetPosition(), leader.GetPosition()) < radius)
				near.Insert(duck);
		}
		foreach (EntityAI other : near)
		{
			int delay = Math.RandomInt(150, 900);
			vector spot = landing + Vector(Math.RandomFloat(-4, 4), 0, Math.RandomFloat(-4, 4));
			if (onWater && !geb_MallardMath.IsWater(spot))
				spot = landing;
			if (onWater)
			{
				bool wet;
				spot[1] = geb_MallardMath.WaterY(spot[0], spot[2], wet) - geb_MallardMath.WATERLINE;
			}
			else
			{
				spot[1] = g_Game.SurfaceY(spot[0], spot[2]);
			}
			geb_Mallard landDuck = geb_Mallard.Cast(other);
			if (landDuck)
			{
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(landDuck.GebTakeOffTo, delay, false, spot, onWater);
				continue;
			}
			geb_MallardFree freeDuck = geb_MallardFree.Cast(other);
			if (freeDuck)
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(freeDuck.GebFlyTo, delay, false, spot, onWater);
		}
	}

	// a gunshot at `pos`: every duck within 150 m takes off
	static void Gunshot(vector pos)
	{
		if (!s_GebDucks)
			return;
		array<EntityAI> near = new array<EntityAI>();
		foreach (EntityAI duck : s_GebDucks)
		{
			if (duck && vector.Distance(duck.GetPosition(), pos) < 150)
				near.Insert(duck);
		}
		foreach (EntityAI other : near)
		{
			geb_Mallard landDuck = geb_Mallard.Cast(other);
			if (landDuck)
			{
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(landDuck.GebFlush, Math.RandomInt(50, 500), false, pos);
				continue;
			}
			geb_MallardFree freeDuck = geb_MallardFree.Cast(other);
			if (freeDuck)
				g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(freeDuck.GebFlush, Math.RandomInt(50, 500), false, pos);
		}
	}
};

/*
	The land duck: an animal on the hen's AI. The server checks for players every half second and swaps it for a
	free duck when one comes too close (it flies off), or when one is about and there is water within 25 m (it
	walks in and swims off); now and then it goes for a swim by itself the same way.
*/
class geb_Mallard extends AnimalBase
{
	static const float SETTLE_TIME = 3.0;	// seconds a duck that has just appeared (spawned, landed) lets people be
	static const float WATER_REACH = 25;	// metres it walks to get into the water

	protected float m_GebAge;				// seconds since it appeared (counted by GebThink)
	protected float m_GebQuietFor;			// seconds no player has been within 700 m (the spawner's tidy-up)
	protected float m_GebNextSwim;			// seconds until it next thinks of going for a swim
	protected float m_GebDryFor;			// seconds it won't look for water again (none was near)
	protected bool m_GebGone;

	string GebFreeType()
	{
		return "geb_MallardFree";
	}

	override void EEInit()
	{
		super.EEInit();
		if (!g_Game.IsServer())
			return;

		geb_MallardFlock.Add(this);
		m_GebNextSwim = Math.RandomFloat(15, 60);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebThink, Math.RandomInt(400, 600), true);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (!g_Game.IsServer())
			return;

		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebFlush);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebTakeOffTo);
		geb_MallardFlock.Remove(this);
	}

	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);
		if (!g_Game.IsServer())
			return;

		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		geb_MallardFlock.Remove(this);
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
		if (g_Game.IsServer() && IsAlive() && source)
			GebFlush(source.GetPosition());
	}

	override string CaptureSound()
	{
		return "geb_Mallard_Alarm_SoundSet";
	}

	override string ReleaseSound()
	{
		return "geb_Mallard_Quack_SoundSet";
	}

	// removed a moment later (not from inside its own timer)
	protected void GebRemove()
	{
		m_GebGone = true;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebThink);
		geb_MallardFlock.Remove(this);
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
		// the hen's AI walks it into ponds, along the bottom under the water (Cole's third retest: "it was walking
		// underwater"): as soon as the water is up to its belly it floats, the swimming duck where it is
		float depth = geb_MallardMath.Depth(pos[0], pos[2]);
		if (depth >= geb_MallardMath.SWIM_DEPTH)
		{
			float floatY = g_Game.SurfaceY(pos[0], pos[2]) + depth - geb_MallardMath.WATERLINE;
			GebSwapToFree(geb_MallardSeg.IDLE, Vector(pos[0], floatY, pos[2]), true);
			return;
		}
		if (m_GebAge >= SETTLE_TIME)
		{
			PlayerBase threat = geb_MallardMath.Threat(pos);
			if (threat)
			{
				GebFlush(threat.GetPosition());
				return;
			}
			// someone about, not yet that close: with water near it walks in and swims off rather than wait
			PlayerBase wary = geb_MallardMath.Threat(pos, geb_MallardMath.WARY);
			if (wary && m_GebDryFor <= 0)
			{
				GebGoIn(wary.GetPosition());
				return;
			}
		}

		if (geb_MallardMath.NearestPlayer(pos) > 700)
			m_GebQuietFor += 0.5;
		else
			m_GebQuietFor = 0;
		if (m_GebQuietFor > 180)
		{
			GebRemove();
			return;
		}

		m_GebNextSwim -= 0.5;
		if (m_GebNextSwim <= 0)
		{
			m_GebNextSwim = Math.RandomFloat(30, 120);
			if (m_GebDryFor <= 0)
				GebGoIn(pos - GetDirection() * 5);
		}
	}

	// take off away from a threat, the flock with it
	void GebFlush(vector threat)
	{
		if (m_GebGone || !IsAlive())
			return;

		vector landing;
		bool onWater;
		if (!geb_MallardMath.FindLanding(GetPosition(), threat, landing, onWater))
		{
			m_GebAge = 0;				// nowhere to go: settle again before the next try
			return;
		}

		GebSwapToFree(geb_MallardSeg.FLY, landing, onWater);
		geb_MallardFlock.FollowLeader(this, threat, landing, onWater, 18);
	}

	void GebTakeOffTo(vector landing, bool onWater)
	{
		if (m_GebGone || !IsAlive())
			return;
		GebSwapToFree(geb_MallardSeg.FLY, landing, onWater);
	}

	// walks into the water within WATER_REACH, away from `from` if it can: none near, it won't look for a while
	protected void GebGoIn(vector from)
	{
		vector target;
		float surface;
		if (!geb_MallardMath.FindWaterRoute(GetPosition(), from, WATER_REACH, target, surface))
		{
			m_GebDryFor = 30;
			return;
		}
		GebSwapToFree(geb_MallardSeg.WALK, target, true);
	}

	// becomes a free duck at its own place, which then walks into the water or flies off
	protected void GebSwapToFree(int seg, vector target, bool onWater)
	{
		m_GebGone = true;
		vector pos = GetPosition();
		int flags = ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
		geb_MallardFree freeDuck = geb_MallardFree.Cast(g_Game.CreateObjectEx(GebFreeType(), pos, flags));
		if (!freeDuck)
		{
			m_GebGone = false;
			return;
		}

		freeDuck.SetHealth01("", "", GetHealth01("", ""));
		if (seg == geb_MallardSeg.FLY)
			freeDuck.GebStartFlight(pos, GetDirection(), target, false, onWater);
		else if (seg == geb_MallardSeg.IDLE)
			freeDuck.GebStartIdle(target, GetDirection());
		else
			freeDuck.GebStartWalk(pos, GetDirection(), target, false);
		GebRemove();
	}
};

class geb_MallardHen extends geb_Mallard
{
	override string GebFreeType()
	{
		return "geb_MallardHenFree";
	}
};

/*
	The free duck. Server: the segment state, the next segment's choice, the swaps, the shot check. Clients: where
	it is and how it moves this frame, from the segment it was sent.
*/
class geb_MallardFree extends ItemBase
{
	// the model.cfg sources' ranges (tools/duck/build_model.py FREE_RANGES): phase = (value - lo) / (hi - lo)
	static const float FLAP_LO = -90;
	static const float FLAP_HI = 90;
	static const float NECK_LO = -60;
	static const float NECK_HI = 120;
	static const float HEAD_LO = -120;
	static const float HEAD_HI = 60;
	static const float LEG_LO = -90;
	static const float LEG_HI = 90;
	static const float TAIL_LO = -45;
	static const float TAIL_HI = 45;
	static const float FLAP_HZ = 5.5;
	static const float SYNC_EVERY = 0.5;

	static ref array<geb_MallardFree> s_GebAll;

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
	protected int m_GebSegFlags;			// 1: started on water, 2: ends on water, 4: dead
	protected float m_GebSegClock;		// seconds into the segment when last sent

	// both sides
	protected float m_GebT;				// seconds into the segment
	protected int m_GebSeenId = -1;
	protected bool m_GebFrameOn;
	protected float m_GebTurn = 1;		// -1 when the game has the model turned from the p3d (its head at -z)
	protected vector m_GebPos;
	protected vector m_GebFwd;
	protected vector m_GebUp;
	protected float m_GebFlap;
	protected float m_GebHide;
	protected float m_GebSink;
	protected float m_GebNeck;
	protected float m_GebHead;
	protected float m_GebLegL;
	protected float m_GebLegR;
	protected float m_GebToeL;
	protected float m_GebToeR;
	protected float m_GebTail;

	// server
	protected float m_GebSyncIn;
	protected float m_GebThinkIn;
	protected float m_GebQuietFor;
	protected float m_GebFloatingFor;
	protected bool m_GebGone;

	// clients: the duck they see (a local object) and the sounds already played this segment
	protected EntityAI m_GebLook;
	protected int m_GebSoundMask;

	void geb_MallardFree()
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
		RegisterNetSyncVariableInt("m_GebSegFlags", 0, 15);
		RegisterNetSyncVariableFloat("m_GebSegClock");
	}

	void ~geb_MallardFree()
	{
		GebStopFrames();
	}

	string GebLandType()
	{
		return "geb_Mallard";
	}

	string GebLookType()
	{
		return "geb_MallardFreeLook";
	}

	override void EEInit()
	{
		super.EEInit();
		// the p3d has the head at +z; the game turns models 180 degrees about up on loading (the boat trailer's
		// coupler, gebsfish), and then the head is at -z: measured, so the duck faces the way it goes either way
		if (MemoryPointExists("head"))
		{
			vector head = GetMemoryPointPos("head");
			if (head[2] < 0)
				m_GebTurn = -1;
		}
		if (!s_GebAll)
			s_GebAll = new array<geb_MallardFree>();
		s_GebAll.Insert(this);
		if (g_Game.IsServer())
		{
			geb_MallardFlock.Add(this);
			m_GebThinkIn = Math.RandomFloat(0.2, 0.4);
			// spawned by hand or from storage, with no segment yet: settle on the water near it, or go and find some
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
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebFlush);
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebFlyTo);
			geb_MallardFlock.Remove(this);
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

	// clients: the local copy of the duck they see, made on its first frame
	protected bool GebMakeLook()
	{
		if (m_GebLook)
			return true;
		m_GebLook = EntityAI.Cast(g_Game.CreateObjectEx(GebLookType(), GetPosition(), ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN));
		return m_GebLook != null;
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

	// the engine's own hit test sees the networked item, which is only where the duck is while it rests on the
	// water (IDLE); moving, a shot is checked against where it really is (GebOnShot)
	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
		if (g_Game.IsServer() && m_GebSegType == geb_MallardSeg.IDLE)
			GebShot();
	}

	// ---------------------------------------------------------------------------------------------------------------
	// segments (server)
	// ---------------------------------------------------------------------------------------------------------------

	protected void GebSetSegment(int type, vector a, vector b, vector c, float dur, int flags)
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
		m_GebSegSeed = Math.RandomInt(1, 1000000);
		m_GebSegFlags = flags;
		m_GebSegId++;
		m_GebT = 0;
		m_GebSegClock = 0;
		m_GebSyncIn = SYNC_EVERY;
		m_GebSeenId = m_GebSegId;
		SetSynchDirty();
		// the networked item moves only here, to where each segment starts (it is never drawn; it keeps the duck
		// in the network range of players near it, and the shot check works out where the duck is by itself)
		GebEvaluate(0);
		GebPlace(this);
	}

	protected void GebPlace(Object target)
	{
		vector mat[4];
		Math3D.DirectionAndUpMatrix(m_GebFwd * m_GebTurn, m_GebUp, mat);
		mat[3] = m_GebPos;
		target.SetTransform(mat);
	}

	// where it is now (the server works the pose out only when it needs it)
	protected void GebNow()
	{
		GebEvaluate(Math.Min(m_GebT, m_GebSegDur));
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

	protected bool GebEndsOnWater()
	{
		return (m_GebSegFlags & 2) != 0;
	}

	// floating or standing still, facing `heading`
	void GebStartIdle(vector pos, vector heading)
	{
		vector flat = Vector(heading[0], 0, heading[2]).Normalized();
		if (flat.Length() < 0.5)
			flat = Vector(0, 0, 1);
		GebSetSegment(geb_MallardSeg.IDLE, pos, pos + flat, vector.Zero, Math.RandomFloat(3, 10), 3);
	}

	// paddling from `from` to `to` at speed m/s, turning onto the way from `heading` (C: its yaw)
	void GebStartSwim(vector from, vector heading, vector to, float speed)
	{
		float dist = vector.Distance(from, to);
		GebSetSegment(geb_MallardSeg.SWIM, from, to, Vector(geb_MallardMath.Yaw(heading), 0, 0), dist / speed, 3);
	}

	// over the waterline: out onto the bank (fromWater) or into the water, turning onto the way from `heading`
	// (C: the water's surface, how far along the way it swims, the heading's yaw)
	void GebStartWalk(vector from, vector heading, vector to, bool fromWater)
	{
		int flags = 0;
		if (fromWater)
			flags = 1;
		else
			flags = 2;
		float dist = vector.Distance(from, to);
		vector c = GebWaterSplit(from, to, fromWater);
		c[2] = geb_MallardMath.Yaw(heading);
		GebSetSegment(geb_MallardSeg.WALK, from, to, c, dist / 0.45, flags);
	}

	// for a way from a to b that starts (fromWater) or ends in the water: the water's surface height and how far
	// along the way it gets too shallow to swim, worked out once, so the frames need no water queries
	protected vector GebWaterSplit(vector a, vector b, bool fromWater)
	{
		vector wetEnd = b;
		if (fromWater)
			wetEnd = a;
		bool wet;
		float surface = geb_MallardMath.WaterY(wetEnd[0], wetEnd[2], wet);
		float swimY = surface - geb_MallardMath.WATERLINE;
		float split = 1;
		int steps = 16;
		for (int i = 0; i <= steps; i++)
		{
			float f = i * 1.0 / steps;
			vector p = a + (b - a) * f;
			bool deep = swimY > g_Game.SurfaceY(p[0], p[2]);
			if (deep != fromWater)
			{
				split = f;
				break;
			}
		}
		return Vector(surface, split, 0);
	}

	// swimming at s (0..1 along the way) of a segment with a water split in C
	protected bool GebSwimsAt(float s)
	{
		bool fromWater = (m_GebSegFlags & 1) != 0;
		if (fromWater)
			return s < m_GebCy;
		return s >= m_GebCy;
	}

	// up and away from `from` (facing `heading`) to a landing at `to` (C: the cruising height, the heading's yaw)
	void GebStartFlight(vector from, vector heading, vector to, bool fromWater, bool toWater)
	{
		float cruiseY = geb_MallardMath.CruiseY(from, to);
		int flags = 0;
		if (fromWater)
			flags |= 1;
		if (toWater)
			flags |= 2;
		vector c = Vector(cruiseY, geb_MallardMath.Yaw(heading), 0);
		GebSetSegment(geb_MallardSeg.FLY, from, to, c, geb_MallardMath.FlightTime(from, to), flags);
	}

	// on the water with someone coming: it swims off away from them, a little quicker
	protected void GebSwimAway(vector threat)
	{
		vector here = m_GebPos;
		bool wet;
		float y = geb_MallardMath.WaterY(here[0], here[2], wet);
		if (!wet)
			return;
		here[1] = y - geb_MallardMath.WATERLINE;
		vector away = Vector(here[0] - threat[0], 0, here[2] - threat[2]);
		float baseAngle = Math.Atan2(away[0], away[2]);
		for (int k = 0; k < 8; k++)
		{
			float a = baseAngle + Math.RandomFloat(-0.9, 0.9);
			float dist = Math.RandomFloat(6, 14);
			vector to = here + Vector(Math.Sin(a) * dist, 0, Math.Cos(a) * dist);
			if (GebSwimmable(here, to))
			{
				to[1] = here[1];
				GebStartSwim(here, m_GebFwd, to, 0.6);
				return;
			}
		}
	}

	void GebFlyTo(vector landing, bool onWater)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead() || m_GebSegType == geb_MallardSeg.FLY)
			return;
		GebNow();
		GebStartFlight(m_GebPos, m_GebFwd, landing, geb_MallardMath.IsWater(m_GebPos), onWater);
	}

	void GebFlush(vector threat)
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead() || m_GebSegType == geb_MallardSeg.FLY)
			return;

		GebNow();
		vector landing;
		bool onWater;
		if (!geb_MallardMath.FindLanding(m_GebPos, threat, landing, onWater))
			return;
		GebStartFlight(m_GebPos, m_GebFwd, landing, geb_MallardMath.IsWater(m_GebPos), onWater);
		geb_MallardFlock.FollowLeader(this, threat, landing, onWater, 18);
	}

	protected void GebBootstrap()
	{
		if (m_GebSegId > 0 || m_GebGone)
			return;

		vector pos = GetPosition();
		bool wet;
		float y = geb_MallardMath.WaterY(pos[0], pos[2], wet);
		if (wet)
		{
			GebStartIdle(Vector(pos[0], y - geb_MallardMath.WATERLINE, pos[2]), GetDirection());
			return;
		}
		vector landing;
		bool onWater;
		if (geb_MallardMath.FindLanding(pos, pos, landing, onWater))
		{
			GebStartFlight(pos, GetDirection(), landing, false, onWater);
			return;
		}
		GebBecomeLand(Vector(pos[0], g_Game.SurfaceY(pos[0], pos[2]), pos[2]), GetDirection(), false);
	}

	// what it does next, when a segment ends
	protected void GebNext()
	{
		vector b = GebB();
		vector heading = Vector(m_GebFwd[0], 0, m_GebFwd[2]);
		// where it is now, at the water's (or ground's) own height, so small bobs never add up: afloat wherever the
		// water is up to its belly (as the land duck floats), standing only where it isn't
		vector here = m_GebPos;
		float hereGround = g_Game.SurfaceY(here[0], here[2]);
		float hereDepth = geb_MallardMath.Depth(here[0], here[2]);
		if (hereDepth >= geb_MallardMath.SWIM_DEPTH)
			here[1] = hereGround + hereDepth - geb_MallardMath.WATERLINE;
		else
			here[1] = hereGround;
		switch (m_GebSegType)
		{
			case geb_MallardSeg.FLY:
				if (GebEndsOnWater())
					GebStartIdle(b, heading);
				else
					GebBecomeLand(b, heading, false);
				return;
			case geb_MallardSeg.WALK:
				if (GebEndsOnWater())
					GebStartIdle(b, heading);
				else
					GebBecomeLand(b, heading, false);
				return;
			// floating dead: flags 4 (dead) | 1 (from the water), C the water split (GebWaterSplit)
			case geb_MallardSeg.FALL:
				if (GebEndsOnWater())
				{
					vector shore;
					if (geb_MallardMath.FindShore(b, 40, shore))
					{
						float d = vector.Distance(b, shore);
						GebSetSegment(geb_MallardSeg.FLOAT, b, shore, GebWaterSplit(b, shore, true), d / 0.4, 4 | 1);
					}
					else
					{
						GebSetSegment(geb_MallardSeg.FLOAT, b, b, GebWaterSplit(b, b, true), 30, 4 | 1);
					}
				}
				else
				{
					GebBecomeLand(b, heading, true);
				}
				return;
			case geb_MallardSeg.FLOAT:
				if (vector.Distance(GebA(), b) > 0.5)
					GebBecomeLand(b, heading, true);
				else
					GebSetSegment(geb_MallardSeg.FLOAT, b, b, GebWaterSplit(b, b, true), 30, 4 | 1);
				return;
		}

		// in water too shallow to float (it swam into the shallows): it stands up, the land duck again
		if (hereDepth < geb_MallardMath.SWIM_DEPTH)
		{
			GebBecomeLand(here, heading, false);
			return;
		}

		// on the water: swim somewhere near, rest, or (now and then) walk out onto the bank
		float roll = Math.RandomFloat(0, 1);
		if (roll < 0.05)
		{
			vector bank;
			if (geb_MallardMath.FindShore(here, 10, bank) && geb_MallardMath.NearestPlayer(here) > 40)
			{
				GebStartWalk(here, heading, bank, true);
				return;
			}
		}
		if (roll < 0.55)
		{
			for (int k = 0; k < 8; k++)
			{
				float a = Math.RandomFloat(0, Math.PI2);
				float dist = Math.RandomFloat(2, 9);
				vector to = here + Vector(Math.Sin(a) * dist, 0, Math.Cos(a) * dist);
				if (GebSwimmable(here, to))
				{
					bool wet;
					float toY = geb_MallardMath.WaterY(to[0], to[2], wet);
					to[1] = toY - geb_MallardMath.WATERLINE;
					GebStartSwim(here, heading, to, Math.RandomFloat(0.25, 0.4));
					return;
				}
			}
		}
		GebStartIdle(here, heading);
	}

	// water all the way from a to b
	protected bool GebSwimmable(vector a, vector b)
	{
		float dist = vector.Distance(a, b);
		int steps = Math.Max(2, dist);
		for (int i = 1; i <= steps; i++)
		{
			vector p = a + (b - a) * (i * 1.0 / steps);
			if (!geb_MallardMath.IsWater(p))
				return false;
		}
		return true;
	}

	// removed a moment later (not from inside its own frame)
	protected void GebRemove()
	{
		m_GebGone = true;
		geb_MallardFlock.Remove(this);
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(g_Game.ObjectDelete, 10, false, this);
	}

	// on land: becomes the land duck (alive, or dead to be skinned)
	protected void GebBecomeLand(vector pos, vector heading, bool dead)
	{
		if (m_GebGone)
			return;
		EntityAI duck = EntityAI.Cast(g_Game.CreateObjectEx(GebLandType(), pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		if (duck)
		{
			vector flat = Vector(heading[0], 0, heading[2]);
			if (flat.Length() > 0.1)
				duck.SetDirection(flat.Normalized());
			if (dead)
				duck.SetHealth("", "", 0);
			else
				duck.SetHealth01("", "", GetHealth01("", ""));
		}
		GebRemove();
	}

	// hit by a shot: it falls (from where it is, as fast as it was going), and floats or lies where it comes down
	void GebShot()
	{
		if (m_GebGone || m_GebSegId <= 0 || GebDead())
			return;

		GebNow();
		vector pos = m_GebPos;
		vector vel = GebVelocity();
		vector land = pos;
		float t = 0;
		bool wet = false;
		for (int i = 1; i <= 200; i++)
		{
			t = i * 0.05;
			vector p = pos + vel * t + Vector(0, -4.905 * t * t, 0);
			float floor = geb_MallardMath.WaterY(p[0], p[2], wet);
			if (wet)
				floor -= geb_MallardMath.WATERLINE;
			if (p[1] <= floor)
			{
				land = Vector(p[0], floor, p[2]);
				break;
			}
		}
		int flags = 4;
		if (wet)
			flags |= 2;
		GebSetSegment(geb_MallardSeg.FALL, pos, land, vel, Math.Max(t, 0.05), flags);
		geb_MallardFlock.Gunshot(pos);
	}

	// how fast and where it's going now (from the pose a twentieth of a second apart)
	protected vector GebVelocity()
	{
		vector now = m_GebPos;
		GebEvaluate(m_GebT + 0.05);
		vector later = m_GebPos;
		GebEvaluate(m_GebT);
		return (later - now) * 20;
	}

	// where it will be `ahead` seconds from now (for the shot check)
	vector GebPredict(float ahead)
	{
		GebEvaluate(Math.Min(m_GebT + ahead, m_GebSegDur));
		vector future = m_GebPos;
		GebEvaluate(Math.Min(m_GebT, m_GebSegDur));
		return future;
	}

	// a weapon fired (server): any free duck the shot meets is hit; every duck near the shooter is scared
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
		float speed = g_Game.ConfigGetFloat("CfgAmmo " + ammoType + " typicalSpeed");
		if (speed < 50)
			speed = 400;
		bool pellets = ammoType.Contains("Pellet");

		if (s_GebAll)
		{
			array<geb_MallardFree> hit = new array<geb_MallardFree>();
			foreach (geb_MallardFree duck : s_GebAll)
			{
				if (!duck || duck.GebIsDeadOrGone())
					continue;

				vector at = duck.GebHitCentre();
				float range = vector.Distance(at, muzzle);
				if (range > 250)
					continue;

				// where the duck is when the shot has come that far, then how close the shot passes it
				vector ahead = duck.GebPredict(range / speed) + duck.GebHitOffset();
				float along = vector.Dot(ahead - muzzle, dir);
				if (along < 0)
					continue;
				vector closest = muzzle + dir * along;
				float miss = vector.Distance(closest, ahead);
				float radius = 0.2;
				if (pellets)
					radius = 0.25 + along * 0.02;
				if (miss < radius)
					hit.Insert(duck);
			}
			foreach (geb_MallardFree shot : hit)
				shot.GebShot();
		}
		geb_MallardFlock.Gunshot(muzzle);
	}

	// dead, gone, or not yet doing anything (no segment): nothing to shoot
	bool GebIsDeadOrGone()
	{
		return m_GebGone || m_GebSegId <= 0 || GebDead();
	}

	vector GebHitCentre()
	{
		GebNow();
		return m_GebPos + GebHitOffset();
	}

	// the middle of the body from the duck's origin (between its feet)
	vector GebHitOffset()
	{
		return m_GebUp * 0.17;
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

	// clients: the local copy placed where the duck is this frame, its bones turned, its sounds
	protected void GebShowLook()
	{
		if (!GebMakeLook())
			return;

		if (m_GebSegId <= 0)
		{
			// no segment heard of yet: where the networked item is
			vector mat[4];
			GetTransform(mat);
			m_GebLook.SetTransform(mat);
			return;
		}
		GebNow();
		GebPlace(m_GebLook);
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

		GebNow();
		if (GebDead())
		{
			m_GebFloatingFor += 0.3;
			if (m_GebFloatingFor > 600)
				GebRemove();
			return;
		}

		if (geb_MallardMath.NearestPlayer(m_GebPos) > 700)
			m_GebQuietFor += 0.3;
		else
			m_GebQuietFor = 0;
		if (m_GebQuietFor > 180)
		{
			GebRemove();
			return;
		}

		if (m_GebSegType != geb_MallardSeg.FLY)
		{
			PlayerBase threat = geb_MallardMath.Threat(m_GebPos);
			if (threat)
			{
				GebFlush(threat.GetPosition());
				return;
			}
			// resting on the water with someone coming: it swims off before it has to fly
			if (m_GebSegType == geb_MallardSeg.IDLE)
			{
				PlayerBase wary = geb_MallardMath.Threat(m_GebPos, geb_MallardMath.WARY);
				if (wary)
					GebSwimAway(wary.GetPosition());
			}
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
		}
		else if (Math.AbsFloat(m_GebT - m_GebSegClock) > 0.3)
		{
			m_GebT = m_GebSegClock;
		}
	}

	// ---------------------------------------------------------------------------------------------------------------
	// the pose at time t into the segment: m_GebPos, m_GebFwd, m_GebUp and the channels (tools/duck/anims.py)
	// ---------------------------------------------------------------------------------------------------------------

	protected void GebEvaluate(float t)
	{
		vector a = GebA();
		vector b = GebB();
		float dur = m_GebSegDur;
		m_GebUp = Vector(0, 1, 0);
		GebSwimChannels(t, 0);

		switch (m_GebSegType)
		{
			case geb_MallardSeg.IDLE:
				GebEvalIdle(t, a, b, dur);
				return;
			case geb_MallardSeg.SWIM:
				GebEvalSwim(t, a, b, dur);
				return;
			case geb_MallardSeg.WALK:
				GebEvalWalk(t, a, b, dur);
				return;
			case geb_MallardSeg.FLY:
				GebEvalFly(t, a, b, dur);
				return;
			case geb_MallardSeg.FALL:
				GebEvalFall(t, a, b, dur);
				return;
			case geb_MallardSeg.FLOAT:
				GebEvalFloat(t, a, b, dur);
				return;
		}
		m_GebPos = a;
		m_GebFwd = Vector(0, 0, 1);
	}

	protected vector GebHeading(vector a, vector b)
	{
		vector flat = Vector(b[0] - a[0], 0, b[2] - a[2]);
		if (flat.Length() < 0.01)
			return Vector(0, 0, 1);
		return flat.Normalized();
	}

	// paddling (kind 0), dabbling (1) or upending (2)
	protected void GebSwimChannels(float t, int kind)
	{
		float paddle = Math.Sin(Math.PI2 * 1.6 * t);
		m_GebHide = 1;
		m_GebSink = 0;
		m_GebFlap = 0;
		m_GebNeck = -4;
		m_GebHead = 2;
		m_GebTail = 6;
		m_GebLegL = 25 + 35 * paddle;
		m_GebLegR = 25 - 35 * paddle;
		m_GebToeL = 40 * Math.Max(0, -paddle);
		m_GebToeR = 40 * Math.Max(0, paddle);
		if (kind == 1)
		{
			float dip = 0.5 + 0.5 * Math.Sin(Math.PI2 * 0.5 * t);
			m_GebNeck = 30 + 60 * dip;
			m_GebHead = 10 + 30 * dip;
		}
		else if (kind == 2)
		{
			m_GebNeck = 15;
			m_GebHead = 20;
			m_GebTail = -10;
		}
	}

	protected void GebEvalIdle(float t, vector a, vector b, float dur)
	{
		vector fwd = GebHeading(a, b);
		float sway = 0.08 * Math.Sin(Math.PI2 * 0.13 * t + m_GebSegSeed);
		m_GebFwd = geb_MallardMath.Rotate(fwd, Vector(0, 1, 0), sway);
		m_GebPos = a + Vector(0, 0.006 * Math.Sin(Math.PI2 * 0.5 * t), 0);
		int variant = m_GebSegSeed % 6;
		float k = geb_MallardMath.Smooth(t / 0.8) * geb_MallardMath.Smooth((dur - t) / 0.8);
		if (variant == 1)
		{
			GebSwimChannels(t, 1);
			m_GebNeck = -4 + (m_GebNeck + 4) * k;
			m_GebHead = 2 + (m_GebHead - 2) * k;
		}
		else if (variant == 2)
		{
			// upending: tipped nose down about the middle of the body at the waterline, so the head and breast go
			// under and the tail stands up (tipped about its feet it rose out of the water: Cole's third retest)
			GebSwimChannels(t, 2);
			GebTilt(geb_MallardMath.WATERLINE, 0, 80 * Math.DEG2RAD * k);
		}
		else if (variant == 3)
		{
			// preening its breast
			m_GebNeck = -4 + 60 * k;
			m_GebHead = 2 + 55 * k + 6 * k * Math.Sin(Math.PI2 * t * 6);
		}
		else if (variant == 4)
		{
			// a wing-flap: it rises up on the water and beats its wings, tipped up about its rear at the waterline:
			// the rear and feet stay in the water, the breast comes out of it
			float up = geb_MallardMath.Smooth((t - 0.3) / 0.5) * geb_MallardMath.Smooth((dur - 0.6 - t) / 0.5);
			GebTilt(geb_MallardMath.WATERLINE, -0.12, -38 * Math.DEG2RAD * up);
			m_GebHide = 1 - up;
			m_GebSink = up;
			m_GebFlap = up * (20 + 45 * Math.Cos(Math.PI2 * 4 * t));
			m_GebNeck = -4 + 49 * up;
			m_GebHead = 2 - 17 * up;
		}
		else if (variant == 5)
		{
			// quacking: the head bobs forward on each quack
			float q = Math.AbsFloat(Math.Sin(Math.PI * 2.2 * t));
			m_GebNeck = -4 + 10 * q * k;
			m_GebHead = 2 - 6 * q * k;
		}
	}

	// tips the body about its side by rad (+ nose down) around the point py up and pz ahead of its origin (the feet),
	// which stays where it was
	protected void GebTilt(float py, float pz, float rad)
	{
		vector pivot = m_GebPos + m_GebUp * py + m_GebFwd * pz;
		vector side = vector.Up * m_GebFwd;
		m_GebFwd = geb_MallardMath.Rotate(m_GebFwd, side, rad);
		m_GebUp = geb_MallardMath.Rotate(m_GebUp, side, rad);
		m_GebPos = pivot - m_GebUp * py - m_GebFwd * pz;
	}

	protected void GebEvalSwim(float t, vector a, vector b, float dur)
	{
		float s = geb_MallardMath.Smooth(t / dur);
		m_GebPos = a + (b - a) * s + Vector(0, 0.005 * Math.Sin(Math.PI2 * 0.7 * t), 0);
		float rate;
		m_GebFwd = geb_MallardMath.TurnOnto(m_GebCx, b - a, t, rate);
		GebSwimChannels(t, 0);
	}

	protected void GebEvalWalk(float t, vector a, vector b, float dur)
	{
		float s = Math.Clamp(t / dur, 0, 1);
		vector p = a + (b - a) * s;
		float ground = g_Game.SurfaceY(p[0], p[2]);
		float swimY = Math.Max(m_GebCx - geb_MallardMath.WATERLINE, ground);
		float rate;
		m_GebFwd = geb_MallardMath.TurnOnto(m_GebCz, b - a, t, rate);
		// afloat where the water is deep enough (C: how far along that is), lifting over its first 0.6 m
		float len = Math.Max(vector.Distance(a, b), 0.1);
		float afloat;
		if ((m_GebSegFlags & 1) != 0)
			afloat = geb_MallardMath.Smooth((m_GebCy - s) * len / 0.6);
		else
			afloat = geb_MallardMath.Smooth((s - m_GebCy) * len / 0.6);
		p[1] = ground + (swimY - ground) * afloat;
		if (afloat > 0.5)
		{
			GebSwimChannels(t, 0);
		}
		else
		{
			// the waddle: legs swinging in turn, the body rolling over them
			p[1] = ground;
			float step = Math.Sin(Math.PI2 * 2.0 * t);
			m_GebLegL = 25 * step;
			m_GebLegR = -25 * step;
			m_GebToeL = 30 * Math.Max(0, step);
			m_GebToeR = 30 * Math.Max(0, -step);
			m_GebUp = geb_MallardMath.Rotate(m_GebUp, m_GebFwd, 7 * Math.DEG2RAD * Math.Cos(Math.PI2 * 2.0 * t));
		}
		m_GebPos = p;
	}

	// the flight (geb_MallardMath.FlightPos: spring, climb out, cruise, glide in, flare); C: the cruising height
	// and the yaw it faced as it sprang up
	protected void GebEvalFly(float t, vector a, vector b, float dur)
	{
		vector way = Vector(b[0] - a[0], 0, b[2] - a[2]);
		float speed;
		float t1;
		float t2;
		float t3;
		float t4;
		float t5;
		geb_MallardMath.FlightPlan(way.Length(), speed, t1, t2, t3, t4, t5);
		m_GebPos = geb_MallardMath.FlightPos(a, b, m_GebCx, t);
		// its climb or descent: toward where it is a moment later; eased in off the ground, nose up into the flare,
		// level again once down
		vector ahead = geb_MallardMath.FlightPos(a, b, m_GebCx, t + 0.05) - m_GebPos;
		vector aheadFlat = Vector(ahead[0], 0, ahead[2]);
		float pitch = Math.Atan2(ahead[1], Math.Max(aheadFlat.Length(), 0.0001));
		pitch = Math.Clamp(pitch, -20 * Math.DEG2RAD, geb_MallardMath.MAX_PITCH * Math.DEG2RAD) * geb_MallardMath.Smooth(t / 0.2);
		float flare = geb_MallardMath.Smooth((t - t4) / 0.4);
		pitch = pitch + (30 * Math.DEG2RAD - pitch) * flare;
		float fold = geb_MallardMath.Smooth((t - t5) / geb_MallardMath.SETTLE);
		pitch = pitch * (1 - fold);
		// it turns onto its way as it springs up, banking into the turn
		float rate;
		vector heading = geb_MallardMath.TurnOnto(m_GebCy, way, t, rate);
		float roll = Math.Clamp(-rate * 0.35, -0.6, 0.6);
		vector side = vector.Up * heading;
		m_GebFwd = geb_MallardMath.Rotate(heading, side, -pitch);
		m_GebUp = geb_MallardMath.Rotate(vector.Up, side, -pitch);
		m_GebUp = geb_MallardMath.Rotate(m_GebUp, m_GebFwd, roll);

		// the wings: opening as it springs, deep fast strokes, steady beats climbing out and cruising, set for the
		// glide in, back-pedalling in the flare, folding once down. One running phase, so the beat never jumps
		float strongEnd = t1 + 0.6;
		float beatPhase = Math.PI2 * (6.5 * Math.Min(t, strongEnd) + FLAP_HZ * Math.Max(0, t - strongEnd));
		float strong = 1 - geb_MallardMath.Smooth((t - strongEnd) / 0.3);
		float beat = 10 + 45 * Math.Cos(beatPhase) + strong * (5 + 10 * Math.Cos(beatPhase));
		float glideFrom = t3 + (t4 - t3) * 0.4;
		float glide = geb_MallardMath.Smooth((t - glideFrom) / 0.4);
		m_GebFlap = beat + (12 + 2 * Math.Sin(Math.PI2 * 0.7 * t) - beat) * glide;
		float backPedal = 25 + 40 * Math.Cos(Math.PI2 * 6.0 * t);
		m_GebFlap = m_GebFlap + (backPedal - m_GebFlap) * geb_MallardMath.Smooth((t - t4) / 0.15);
		float open = geb_MallardMath.Smooth(t / 0.15);
		m_GebFlap = m_GebFlap * open;
		m_GebHide = 1 - open;
		m_GebSink = open;

		// the body: neck out, legs tucked back after the spring; the feet come forward on the glide in
		float neckOut = geb_MallardMath.Smooth(t / 0.8);
		m_GebNeck = 40 + 32 * neckOut;
		m_GebHead = -40 - 30 * neckOut;
		m_GebTail = 0;
		m_GebLegL = 25 + 55 * geb_MallardMath.Smooth(t / 0.6);
		m_GebToeL = 70;
		float reach = geb_MallardMath.Smooth((t - (t4 - 0.6)) / 0.6);
		m_GebNeck = m_GebNeck + (30 - m_GebNeck) * reach;
		m_GebHead = m_GebHead + (-30 - m_GebHead) * reach;
		m_GebTail = -15 * reach;
		m_GebLegL = m_GebLegL + (-70 - m_GebLegL) * reach;
		m_GebToeL = m_GebToeL + (-20 - m_GebToeL) * reach;

		if (t >= t5)
		{
			// down: the wings fold and it settles (on the water or its feet)
			float lastBeat = 25 + 40 * Math.Cos(Math.PI2 * 6.0 * t5);
			m_GebFlap = lastBeat * (1 - fold);
			m_GebHide = fold;
			m_GebSink = 1 - fold;
			m_GebNeck = 30 * (1 - fold) - 4 * fold;
			m_GebHead = -30 * (1 - fold) + 2 * fold;
			m_GebTail = -15 * (1 - fold) + 6 * fold;
			m_GebLegL = -70 * (1 - fold) + 25 * fold;
			m_GebToeL = -20 * (1 - fold);
		}
		m_GebLegR = m_GebLegL;
		m_GebToeR = m_GebToeL;
	}

	protected void GebEvalFall(float t, vector a, vector b, float dur)
	{
		vector vel = GebC();
		if (t < dur)
			m_GebPos = a + vel * t + Vector(0, -4.905 * t * t, 0);
		else
			m_GebPos = b;
		vector heading = GebHeading(a, a + vel);
		float spin = Math.Min(t, dur) * (4 + 4 * geb_MallardMath.Rand(m_GebSegSeed, 1));
		vector axis = Vector(geb_MallardMath.Rand(m_GebSegSeed, 2) - 0.5, 0.3, geb_MallardMath.Rand(m_GebSegSeed, 3) - 0.5);
		m_GebFwd = geb_MallardMath.Rotate(heading, axis, spin);
		m_GebUp = geb_MallardMath.Rotate(vector.Up, axis, spin);
		m_GebHide = 0;
		m_GebSink = 1;
		m_GebFlap = -30;
		m_GebNeck = 40;
		m_GebHead = 20;
		m_GebLegL = 10;
		m_GebLegR = 30;
	}

	protected void GebEvalFloat(float t, vector a, vector b, float dur)
	{
		float s = Math.Clamp(t / dur, 0, 1);
		vector p = a + (b - a) * s;
		float ground = g_Game.SurfaceY(p[0], p[2]);
		float floatY = m_GebCx - geb_MallardMath.WATERLINE + 0.03;
		if (GebSwimsAt(s) && floatY > ground)
			p[1] = floatY;
		else
			p[1] = ground;
		m_GebPos = p;
		m_GebFwd = GebHeading(a, b);
		if (vector.Distance(a, b) < 0.1)
			m_GebFwd = geb_MallardMath.Rotate(Vector(0, 0, 1), vector.Up, m_GebSegSeed * 0.01);
		// on its side, wings half open and limp, bobbing
		m_GebUp = geb_MallardMath.Rotate(vector.Up, m_GebFwd, 100 * Math.DEG2RAD);
		m_GebPos = m_GebPos + Vector(0, 0.008 * Math.Sin(Math.PI2 * 0.4 * t), 0);
		m_GebHide = 0;
		m_GebSink = 1;
		m_GebFlap = -40;
		m_GebNeck = 50;
		m_GebHead = 20;
		m_GebLegL = 20;
		m_GebLegR = 40;
	}

	// ---------------------------------------------------------------------------------------------------------------
	// clients: the bones and the sounds
	// ---------------------------------------------------------------------------------------------------------------

	// the local copy's bones (its model.cfg user sources)
	protected void GebApplyChannels()
	{
		GebPhase("flap", (m_GebFlap - FLAP_LO) / (FLAP_HI - FLAP_LO));
		GebPhase("hide", m_GebHide);
		// the folded wing sinks as the spread one comes out, gone by the time it is a third of the way (anims.sink_of)
		GebPhase("sink", Math.Max(m_GebSink, geb_MallardMath.Smooth((1 - m_GebHide) * 3)));
		GebPhase("neck", (m_GebNeck - NECK_LO) / (NECK_HI - NECK_LO));
		GebPhase("head", (m_GebHead - HEAD_LO) / (HEAD_HI - HEAD_LO));
		GebPhase("legs_l", (m_GebLegL - LEG_LO) / (LEG_HI - LEG_LO));
		GebPhase("legs_r", (m_GebLegR - LEG_LO) / (LEG_HI - LEG_LO));
		GebPhase("toes_l", (m_GebToeL - LEG_LO) / (LEG_HI - LEG_LO));
		GebPhase("toes_r", (m_GebToeR - LEG_LO) / (LEG_HI - LEG_LO));
		GebPhase("tail", (m_GebTail - TAIL_LO) / (TAIL_HI - TAIL_LO));
	}

	// one source's phase, clamped, set at once and as the target (so it holds whichever way the engine reads it)
	protected void GebPhase(string source, float phase)
	{
		phase = Math.Clamp(phase, 0, 1);
		m_GebLook.ResetAnimationPhase(source, phase);
		m_GebLook.SetAnimationPhase(source, phase);
	}

	// a sound once per segment at its moment (bit = which one)
	protected void GebSoundAt(float at, int bit, string soundSet)
	{
		if ((m_GebSoundMask & bit) != 0 || m_GebT < at)
			return;
		m_GebSoundMask |= bit;
		if (m_GebT > at + 1.5)
			return;					// joined late: too late for this one
		EffectSound sound = SEffectManager.PlaySoundOnObject(soundSet, m_GebLook);
		if (sound)
			sound.SetSoundAutodestroy(true);
	}

	protected void GebSounds()
	{
		if (m_GebSegType == geb_MallardSeg.FLY)
		{
			float flight = m_GebSegDur - geb_MallardMath.SETTLE;
			GebSoundAt(0, 1, "geb_Mallard_Alarm_SoundSet");
			GebSoundAt(0.05, 2, "BirdFlapping_long_SoundSet");
			if ((m_GebSegFlags & 1) != 0)
				GebSoundAt(0.1, 4, "geb_Mallard_Splash_SoundSet");
			GebSoundAt(1.3, 8, "geb_Mallard_Wings_SoundSet");
			GebSoundAt(flight - 0.8, 16, "BirdFlapping_mid_SoundSet");
			if (GebEndsOnWater())
				GebSoundAt(flight, 32, "geb_Mallard_Splash_SoundSet");
			return;
		}
		if (m_GebSegType == geb_MallardSeg.FALL)
		{
			GebSoundAt(0, 1, "geb_Mallard_Alarm_SoundSet");
			if (GebEndsOnWater())
				GebSoundAt(m_GebSegDur, 2, "geb_Mallard_Splash_SoundSet");
			return;
		}
		if (m_GebSegType == geb_MallardSeg.IDLE)
		{
			int variant = m_GebSegSeed % 6;
			if (variant == 5)
				GebSoundAt(0.4, 1, GebCallSoundSet());
			else if (variant == 4)
				GebSoundAt(0.4, 1, "BirdFlapping_short_SoundSet");
			else if (geb_MallardMath.Rand(m_GebSegSeed, 7) < 0.3)
				GebSoundAt(geb_MallardMath.Rand(m_GebSegSeed, 8) * m_GebSegDur, 2, "geb_Mallard_Chatter_SoundSet");
		}
	}

	// the drake's quieter rasp or the hen's quacking
	string GebCallSoundSet()
	{
		return "geb_Mallard_Chatter_SoundSet";
	}
};

class geb_MallardHenFree extends geb_MallardFree
{
	override string GebLandType()
	{
		return "geb_MallardHen";
	}

	override string GebLookType()
	{
		return "geb_MallardHenFreeLook";
	}

	override string GebCallSoundSet()
	{
		return "geb_Mallard_Quack_SoundSet";
	}
};

/*
	What a client sees of a free duck: a local object with the free duck's model, made, placed and posed every
	frame by its geb_MallardFree (geb_MallardHenFreeLook in the hen's colours is config only). Nobody can take it.
*/
class geb_MallardFreeLook extends ItemBase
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
	Puts small flocks of mallards on the water near players and keeps the numbers down. Every MallardsCheckSeconds
	(45 s), for each player (a few at a time), if fewer than MallardsMaxNearPlayer (3) ducks are within 400 m it looks
	for open water 120-350 m away, out of every player's sight range (60 m), and lands a flock of 2-5 there, drakes
	and hens. Never more than MallardsMaxOnServer (40) on the server; ducks nobody has been near for three minutes
	remove themselves. The numbers and the switch (MallardsEnabled) are the server's settings (geb_GebsAnimalsSettings).
*/
class geb_MallardSpawner
{
	static void Start()
	{
		if (!g_Game.IsServer())
			return;
		geb_GebsAnimalsSettings settings = geb_GebsAnimalsConfig.Get();
		if (!settings.MallardsEnabled)
			return;
		g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(Tick, settings.MallardsCheckSeconds * 1000, true);
	}

	static void Tick()
	{
		geb_GebsAnimalsSettings settings = geb_GebsAnimalsConfig.Get();
		array<Man> players = new array<Man>();
		g_Game.GetPlayers(players);
		int checked = 0;
		foreach (Man man : players)
		{
			if (geb_MallardFlock.Count() >= settings.MallardsMaxOnServer)
				return;
			if (!man || checked >= 6)
				continue;
			if (Math.RandomFloat(0, 1) < 0.5)
				continue;			// a few players a tick, so a full server doesn't search every time
			checked++;
			vector pos = man.GetPosition();
			if (geb_MallardFlock.CountNear(pos, 400) >= settings.MallardsMaxNearPlayer)
				continue;
			vector spot;
			if (FindPond(pos, spot))
				SpawnFlock(spot);
		}
	}

	static bool FindPond(vector around, out vector spot)
	{
		for (int i = 0; i < 40; i++)
		{
			float a = Math.RandomFloat(0, Math.PI2);
			float d = Math.RandomFloat(120, 350);
			float x = around[0] + Math.Sin(a) * d;
			float z = around[2] + Math.Cos(a) * d;
			if (!g_Game.SurfaceIsPond(x, z))
				continue;
			bool wet;
			float y = geb_MallardMath.WaterY(x, z, wet);
			if (!wet || !geb_MallardMath.OpenWater(x, z))
				continue;
			vector p = Vector(x, y, z);
			if (geb_MallardMath.NearestPlayer(p) < 60)
				continue;
			spot = Vector(x, y - geb_MallardMath.WATERLINE, z);
			return true;
		}
		return false;
	}

	static void SpawnFlock(vector spot)
	{
		int count = Math.RandomInt(2, 6);
		int flags = ECE_SETUP | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
		for (int i = 0; i < count; i++)
		{
			vector p = spot + Vector(Math.RandomFloat(-4, 4), 0, Math.RandomFloat(-4, 4));
			bool wet;
			float y = geb_MallardMath.WaterY(p[0], p[2], wet);
			if (!wet)
				p = spot;
			else
				p[1] = y - geb_MallardMath.WATERLINE;
			string duckType = "geb_MallardFree";
			if (i % 2 == 1)
				duckType = "geb_MallardHenFree";
			geb_MallardFree duck = geb_MallardFree.Cast(g_Game.CreateObjectEx(duckType, p, flags));
			if (duck)
				duck.GebStartIdle(p, Vector(Math.RandomFloat(-1, 1), 0, Math.RandomFloat(-1, 1)));
		}
	}
};

/*
	Every shot fired is checked against the free ducks (they are scripted, so the engine's own hit test can't be
	trusted to find them where they really are) and scares the ducks around the shooter.
*/
modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);
		if (g_Game.IsServer())
			geb_MallardFree.GebOnShot(this, ammoType);
	}
};
