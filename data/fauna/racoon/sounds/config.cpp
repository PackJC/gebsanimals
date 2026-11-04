// The raccoon's voice and the sounds of its habits; written by tools/raccoon/make_sounds.py (sources and
// credits there, in tools/raccoon/source/SOURCES.md and in the README).
class CfgPatches
{
	class gebsanimals_sounds_racoon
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
	class geb_Racoon_Alert_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\alert_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\alert_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\alert_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\alert_3",1},
			{"gebsanimals\data\fauna\racoon\sounds\alert_4",1},
			{"gebsanimals\data\fauna\racoon\sounds\alert_5",1}
		};
		volume=0.7079;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\death_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\death_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\death_2",1}
		};
		volume=0.6572;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Eat_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\eat_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\eat_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\eat_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\eat_3",1}
		};
		volume=0.6114;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Chitter_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\chitter_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\chitter_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\chitter_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\chitter_3",1},
			{"gebsanimals\data\fauna\racoon\sounds\chitter_4",1}
		};
		volume=0.481;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Purr_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\purr_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\purr_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\purr_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\purr_3",1},
			{"gebsanimals\data\fauna\racoon\sounds\purr_4",1},
			{"gebsanimals\data\fauna\racoon\sounds\purr_5",1}
		};
		volume=0.3663;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Flee_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\flee_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\flee_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\flee_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\flee_3",1}
		};
		volume=0.6596;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Shake_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\shake_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\shake_1",1}
		};
		volume=0.3886;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Sniff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\sniff_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\sniff_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\sniff_2",1},
			{"gebsanimals\data\fauna\racoon\sounds\sniff_3",1}
		};
		volume=0.4459;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Scratch_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\scratch_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\scratch_1",1}
		};
		volume=0.6228;
		range=18;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Racoon_Rustle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\racoon\sounds\rustle_0",1},
			{"gebsanimals\data\fauna\racoon\sounds\rustle_1",1},
			{"gebsanimals\data\fauna\racoon\sounds\rustle_2",1}
		};
		volume=0.5012;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Racoon_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Racoon_Alert_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Alert_SoundShader"};
	};
	class geb_Racoon_Death_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Death_SoundShader"};
	};
	class geb_Racoon_Eat_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Eat_SoundShader"};
	};
	class geb_Racoon_Chitter_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Chitter_SoundShader"};
	};
	class geb_Racoon_Purr_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Purr_SoundShader"};
	};
	class geb_Racoon_Flee_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Flee_SoundShader"};
	};
	class geb_Racoon_Shake_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Shake_SoundShader"};
	};
	class geb_Racoon_Sniff_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Sniff_SoundShader"};
	};
	class geb_Racoon_Scratch_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Scratch_SoundShader"};
	};
	class geb_Racoon_Rustle_SoundSet: geb_Racoon_base_SoundSet
	{
		soundShaders[]={"geb_Racoon_Rustle_SoundShader"};
	};
};
