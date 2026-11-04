// The giant spider's particle effects (data/fauna/spider/particles, made by tools/spider/make_particles.py): its
// yellow blood where it is hit (its hit geometry's surface, spider_flesh.bisurf, has impact="Hit_GebSpiderBlood"),
// and the splash where its venom or silk lands (played by scripts/4_world/entities/geb_GiantSpider.c)
modded class ParticleList
{
	static const int GEB_SPIDER_BLOOD_ENTER	= RegisterParticle("gebsanimals/data/fauna/spider/particles/", "geb_spider_blood_ent");
	static const int GEB_SPIDER_BLOOD_EXIT	= RegisterParticle("gebsanimals/data/fauna/spider/particles/", "geb_spider_blood_ext");
	static const int GEB_SPIDER_VENOM_HIT	= RegisterParticle("gebsanimals/data/fauna/spider/particles/", "geb_spider_venom_hit");
	static const int GEB_SPIDER_WEB_HIT		= RegisterParticle("gebsanimals/data/fauna/spider/particles/", "geb_spider_web_hit");
};

modded class ImpactMaterials
{
	static int GEB_SPIDER_BLOOD = RegisterSurface("Hit_GebSpiderBlood");
};

// vanilla's meat-and-bones hit with the spider's yellow sprays, and no red blood on the ground under it
class Hit_GebSpiderBlood : Hit_MeatBones
{
	void Hit_GebSpiderBlood()
	{
		SetEnterParticle(ParticleList.GEB_SPIDER_BLOOD_ENTER);
		SetExitParticle(ParticleList.GEB_SPIDER_BLOOD_EXIT);
		SetRicochetParticle(ParticleList.GEB_SPIDER_BLOOD_ENTER);
	}

	override void BloodSplatGround(vector start_pos, vector speed_vector, float decay_coef)
	{
	}
};
