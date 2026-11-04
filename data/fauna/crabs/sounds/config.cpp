// The crabs' clicks, snaps and bubbles; written by tools/crab/make_sounds.py (all made there), levelled
// against vanilla's calls by tools/sounds/make_levels.py.
class CfgPatches
{
	class gebsanimals_sounds_crabs
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_Sounds_Effects"
		};
	};
};
class CfgSoundShaders
{
	class geb_Crab_Scuttle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\scuttle_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\scuttle_1",1},
			{"gebsanimals\data\fauna\crabs\sounds\scuttle_2",1},
			{"gebsanimals\data\fauna\crabs\sounds\scuttle_3",1},
			{"gebsanimals\data\fauna\crabs\sounds\scuttle_4",1}
		};
		volume=0.5549;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Snap_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\snap_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\snap_1",1},
			{"gebsanimals\data\fauna\crabs\sounds\snap_2",1}
		};
		volume=1.8683;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Pinch_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\pinch_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\pinch_1",1},
			{"gebsanimals\data\fauna\crabs\sounds\pinch_2",1}
		};
		volume=2.2033;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Bubble_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\bubble_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\bubble_1",1},
			{"gebsanimals\data\fauna\crabs\sounds\bubble_2",1}
		};
		volume=0.2611;
		range=12;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Hiss_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\hiss_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\hiss_1",1}
		};
		volume=0.3538;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\death_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\death_1",1}
		};
		volume=0.8322;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Crab_Settle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\crabs\sounds\settle_0",1},
			{"gebsanimals\data\fauna\crabs\sounds\settle_1",1}
		};
		volume=0.1729;
		range=10;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Crab_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Crab_Scuttle_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Scuttle_SoundShader"};
	};
	class geb_Crab_Snap_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Snap_SoundShader"};
	};
	class geb_Crab_Pinch_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Pinch_SoundShader"};
	};
	class geb_Crab_Bubble_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Bubble_SoundShader"};
	};
	class geb_Crab_Hiss_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Hiss_SoundShader"};
	};
	class geb_Crab_Death_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Death_SoundShader"};
	};
	class geb_Crab_Settle_SoundSet: geb_Crab_base_SoundSet
	{
		soundShaders[]={"geb_Crab_Settle_SoundShader"};
	};
};
