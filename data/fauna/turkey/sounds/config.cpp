// The turkeys' calls and body sounds (both birds' sets); written by tools/turkey/make_sounds.py (sources
// and credits there, in tools/turkey/source/SOURCES.md and in the README).
class CfgPatches
{
	class gebsanimals_sounds_turkey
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
	class geb_Turkey_Gobble_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\gobble_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_2",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_3",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_4",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_5",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_6",1},
			{"gebsanimals\data\fauna\turkey\sounds\gobble_7",1}
		};
		volume=1.0833;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Drum_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\drum_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\drum_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\spit_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\spit_1",1}
		};
		volume=0.411;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Putt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\putt_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_2",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_3",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_4",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_5",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_6",1},
			{"gebsanimals\data\fauna\turkey\sounds\putt_7",1}
		};
		volume=1.4183;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Cluck_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\cluck_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\cluck_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\cluck_2",1}
		};
		volume=0.3885;
		range=35;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Purr_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\purr_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\purr_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\purr_2",1}
		};
		volume=0.3412;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Flap_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\flapburst_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\flapburst_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\flapburst_2",1}
		};
		volume=0.3003;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Takeoff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\takeoff_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\takeoff_1",1}
		};
		volume=0.369;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Dust_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\dust_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\dust_1",1}
		};
		volume=0.3827;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Turkey_Yelp_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\turkey\sounds\yelp_0",1},
			{"gebsanimals\data\fauna\turkey\sounds\yelp_1",1},
			{"gebsanimals\data\fauna\turkey\sounds\yelp_2",1}
		};
		volume=0.5778;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Turkey_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Turkey_Gobble_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Gobble_SoundShader"};
	};
	class geb_Turkey_Drum_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Drum_SoundShader"};
	};
	class geb_Turkey_Putt_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Putt_SoundShader"};
	};
	class geb_Turkey_Cluck_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Cluck_SoundShader"};
	};
	class geb_Turkey_Purr_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Purr_SoundShader"};
	};
	class geb_Turkey_Flap_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Flap_SoundShader"};
	};
	class geb_Turkey_Takeoff_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Takeoff_SoundShader"};
	};
	class geb_Turkey_Dust_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Dust_SoundShader"};
	};
	class geb_Turkey_Yelp_SoundSet: geb_Turkey_base_SoundSet
	{
		soundShaders[]={"geb_Turkey_Yelp_SoundShader"};
	};
};
