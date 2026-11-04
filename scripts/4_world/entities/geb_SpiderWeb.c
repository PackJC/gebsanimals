/*
	The giant spider's web (geb_GiantSpider.c shoots it): geb_SpiderWebLocked is the silk round a webbed player's arms,
	a RopeLocked in their hands, so they are restrained as with rope and a blade cuts them free as it cuts rope; torn
	or cut, it becomes geb_SpiderSilk (its OnRestrainChange).
	- Struggling out takes STRUGGLES struggles (the action's StruggleLength each, config): each finished struggle
	  tears a strand, the last one frees them.
	- The server counts how long it has been on them (saved with it). From geb_GiantSpider.FEED_AFTER seconds it
	  calls the spider that webbed them (or the nearest free one) to come and eat them, and asks again every
	  FEED_RETRY seconds while none comes.
	- While wrapped: the player can't walk (movement held at 0), the spiders' bites and spit don't touch them (the
	  meal is the spider's to finish), and every client draws the cocoon round them: two local shells
	  (geb_SpiderCocoonTorso, geb_SpiderCocoonLegs, tools/spider/props.py) put on their bones each frame.
*/
class geb_SpiderWebLocked extends RopeLocked
{
	static const int STRUGGLES = 3;
	static const float FEED_RETRY = 10.0;	// s between calls for a spider once it is time

	protected float m_GebBound;				// s on the player (server, saved)
	protected int m_GebStruggles;			// struggles finished (server, saved)
	protected float m_GebAskIn;
	protected bool m_GebTicking;
	protected geb_GiantSpider m_GebSpider;	// the one that webbed them (server, not saved)

	static bool GebIsWebbed(PlayerBase p)
	{
		if (!p || !p.GetHumanInventory())
			return false;
		return geb_SpiderWebLocked.Cast(p.GetHumanInventory().GetEntityInHands()) != null;
	}

	void GebSetSpider(geb_GiantSpider spider)
	{
		m_GebSpider = spider;
	}

	// one struggle finished: true when that was the last
	bool GebStruggled()
	{
		m_GebStruggles++;
		return m_GebStruggles >= STRUGGLES;
	}

	override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
	{
		super.EEItemLocationChanged(oldLoc, newLoc);
		if (!g_Game.IsServer())
			return;
		bool inHands = newLoc.GetType() == InventoryLocationType.HANDS && PlayerBase.Cast(newLoc.GetParent()) != null;
		if (inHands && !m_GebTicking)
		{
			m_GebTicking = true;
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(GebTick, 1000, true);
		}
		else if (!inHands && m_GebTicking)
		{
			m_GebTicking = false;
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebTick);
		}
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_GebTicking)
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(GebTick);
	}

	// server, every second while on a player
	protected void GebTick()
	{
		PlayerBase p = PlayerBase.Cast(GetHierarchyRootPlayer());
		if (!p || !p.IsAlive())
			return;
		m_GebBound += 1.0;
		if (m_GebBound < geb_GiantSpider.FEED_AFTER)
			return;
		m_GebAskIn -= 1.0;
		if (m_GebAskIn > 0)
			return;
		m_GebAskIn = FEED_RETRY;
		geb_GiantSpider spider = geb_GiantSpider.GebFeeder(m_GebSpider, p);
		if (spider)
			spider.GebFeedOn(p);
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write(m_GebBound);
		ctx.Write(m_GebStruggles);
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if (!super.OnStoreLoad(ctx, version))
			return false;
		if (!ctx.Read(m_GebBound))
			return false;
		if (!ctx.Read(m_GebStruggles))
			return false;
		return true;
	}
};

modded class ActionUnrestrainSelf
{
	// a struggle out of the web tears one strand; only the last one frees them
	override void OnFinishProgressServer(ActionData action_data)
	{
		geb_SpiderWebLocked web = geb_SpiderWebLocked.Cast(action_data.m_MainItem);
		if (web && !web.GebStruggled())
			return;
		super.OnFinishProgressServer(action_data);
	}
};

modded class PlayerBase
{
	protected Object m_GebCocoonTorso;
	protected Object m_GebCocoonLegs;

	override void CommandHandler(float pDt, int pCurrentCommandID, bool pCurrentCommandFinished)
	{
		if (geb_SpiderWebLocked.GebIsWebbed(this) && GetInputController())
			GetInputController().OverrideMovementSpeed(HumanInputControllerOverrideType.ONE_FRAME, 0);
		super.CommandHandler(pDt, pCurrentCommandID, pCurrentCommandFinished);
	}

	override bool EEOnDamageCalculated(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		if (source && geb_GiantSpider.Cast(source) && geb_SpiderWebLocked.GebIsWebbed(this))
			return false;
		return super.EEOnDamageCalculated(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
	}

	override void EOnPostFrame(IEntity other, int extra)
	{
		super.EOnPostFrame(other, extra);
		if (g_Game.IsDedicatedServer())
			return;
		if (IsAlive() && geb_SpiderWebLocked.GebIsWebbed(this))
			GebPlaceCocoon();
		else if (m_GebCocoonTorso || m_GebCocoonLegs)
			GebRemoveCocoon();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		GebRemoveCocoon();
	}

	protected void GebRemoveCocoon()
	{
		if (m_GebCocoonTorso)
			m_GebCocoonTorso.Delete();
		if (m_GebCocoonLegs)
			m_GebCocoonLegs.Delete();
		m_GebCocoonTorso = null;
		m_GebCocoonLegs = null;
	}

	protected vector GebBone(string bone, vector fallback)
	{
		int i = GetBoneIndexByName(bone);
		if (i < 0)
			return ModelToWorld(fallback);
		return GetBonePositionWS(i);
	}

	static vector GebCross(vector a, vector b)
	{
		return Vector(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
	}

	// axes with +Y along `along` and +Z as near `front` as it can be
	static void GebAxes(vector along, vector front, out vector x, out vector y, out vector z)
	{
		y = along.Normalized();
		x = GebCross(y, front);
		if (x.Length() < 0.001)
			x = GebCross(y, "0 0 1");
		x = x.Normalized();
		z = GebCross(x, y);
	}

	// the two shells on the body: origin at the pelvis, +Y up the spine to the neck (torso) or down to the feet
	// (legs), +Z the chest's front
	protected void GebPlaceCocoon()
	{
		if (!m_GebCocoonTorso)
			m_GebCocoonTorso = g_Game.CreateObjectEx("geb_SpiderCocoonTorso", GetPosition(), ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN);
		if (!m_GebCocoonLegs)
			m_GebCocoonLegs = g_Game.CreateObjectEx("geb_SpiderCocoonLegs", GetPosition(), ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN);
		vector pelvis = GebBone("Pelvis", "0 1.0 0");
		vector neck = GebBone("Neck", "0 1.55 0");
		vector lsh = GebBone("LeftShoulder", "-0.2 1.45 0");
		vector rsh = GebBone("RightShoulder", "0.2 1.45 0");
		vector lfoot = GebBone("LeftFoot", "-0.1 0.1 0");
		vector rfoot = GebBone("RightFoot", "0.1 0.1 0");
		// the chest's front: square to the shoulders and the spine
		vector spine = neck - pelvis;
		vector front = GebCross(rsh - lsh, spine);
		if (front.Length() < 0.001)
			front = GetDirection();
		front = front.Normalized();
		if (vector.Dot(front, GetDirection()) < -0.5 && spine[1] > 0.5)
			front = front * -1;
		vector m[4];
		vector ax;
		vector ay;
		vector az;
		m[3] = pelvis;
		if (m_GebCocoonTorso)
		{
			GebAxes(spine, front, ax, ay, az);
			m[0] = ax;
			m[1] = ay;
			m[2] = az;
			m_GebCocoonTorso.SetTransform(m);
		}
		if (m_GebCocoonLegs)
		{
			vector feet = (lfoot + rfoot) * 0.5;
			GebAxes(feet - pelvis, front, ax, ay, az);
			m[0] = ax;
			m[1] = ay;
			m[2] = az;
			m_GebCocoonLegs.SetTransform(m);
		}
	}
};
