// The gazelle's voice, its stamps, grazing and fall; written by tools/gazelle/make_sounds.py
// (sources and credits there and in tools/gazelle/source/SOURCES.md).
class CfgPatches
{
	class gebsanimals_sounds_gazelle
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
	class geb_Gazelle_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\snort_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\snort_1",1},
			{"gebsanimals\data\fauna\gazelle\sounds\snort_2",1},
			{"gebsanimals\data\fauna\gazelle\sounds\snort_3",1},
			{"gebsanimals\data\fauna\gazelle\sounds\snort_4",1},
			{"gebsanimals\data\fauna\gazelle\sounds\snort_5",1}
		};
		volume=0.5536;
		range=120;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Alarm_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\alarm_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\alarm_1",1},
			{"gebsanimals\data\fauna\gazelle\sounds\alarm_2",1},
			{"gebsanimals\data\fauna\gazelle\sounds\alarm_3",1}
		};
		volume=0.856;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Bleat_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\bleat_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\bleat_1",1}
		};
		volume=0.356;
		range=55;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\grunt_1",1}
		};
		volume=0.4307;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Huff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\huff_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\huff_1",1}
		};
		volume=0.6324;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Stamp_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\stamp_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\stamp_1",1}
		};
		volume=0.3349;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Stare_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\stare_0",1}
		};
		volume=0.3295;
		range=120;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Toss_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\toss_0",1}
		};
		volume=0.2552;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\hurt_1",1}
		};
		volume=0.6262;
		range=100;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Dying_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\dying_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\dying_1",1}
		};
		volume=0.6281;
		range=100;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Crop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\crop_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\crop_1",1},
			{"gebsanimals\data\fauna\gazelle\sounds\crop_2",1}
		};
		volume=0.396;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Cud_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\cud_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\cud_1",1}
		};
		volume=0.462;
		range=12;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Gazelle_Fall_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\gazelle\sounds\fall_0",1},
			{"gebsanimals\data\fauna\gazelle\sounds\fall_1",1}
		};
		volume=0.1852;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Gazelle_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Gazelle_Snort_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Snort_SoundShader"};
	};
	class geb_Gazelle_Alarm_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Alarm_SoundShader"};
	};
	class geb_Gazelle_Bleat_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Bleat_SoundShader"};
	};
	class geb_Gazelle_Grunt_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Grunt_SoundShader"};
	};
	class geb_Gazelle_Huff_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Huff_SoundShader"};
	};
	class geb_Gazelle_Stamp_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Stamp_SoundShader"};
	};
	class geb_Gazelle_Stare_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Stare_SoundShader"};
	};
	class geb_Gazelle_Toss_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Toss_SoundShader"};
	};
	class geb_Gazelle_Hurt_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Hurt_SoundShader"};
	};
	class geb_Gazelle_Dying_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Dying_SoundShader"};
	};
	class geb_Gazelle_Crop_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Crop_SoundShader"};
	};
	class geb_Gazelle_Cud_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Cud_SoundShader"};
	};
	class geb_Gazelle_Fall_SoundSet: geb_Gazelle_base_SoundSet
	{
		soundShaders[]={"geb_Gazelle_Fall_SoundShader"};
	};
};
