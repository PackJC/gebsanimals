// The humpback whale's particle effects (data/fauna/whale/particles, made by tools/whale/make_particles.py), played
// by scripts/4_world/entities/geb_Whale.c: a swimming whale's blow, a beached whale's, the water off its raised
// flukes, a breach's crash
modded class ParticleList
{
	static const int GEB_WHALE_BLOW			= RegisterParticle("gebsanimals/data/fauna/whale/particles/", "geb_whale_blow");
	static const int GEB_WHALE_BLOW_LAND	= RegisterParticle("gebsanimals/data/fauna/whale/particles/", "geb_whale_blow_land");
	static const int GEB_WHALE_POUR			= RegisterParticle("gebsanimals/data/fauna/whale/particles/", "geb_whale_pour");
	static const int GEB_WHALE_CRASH		= RegisterParticle("gebsanimals/data/fauna/whale/particles/", "geb_whale_crash");
};
