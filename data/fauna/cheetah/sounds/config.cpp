// The cheetah's voice; written by tools/cheetah/make_sounds.py (sources and credits in
// tools/cheetah/source/SOURCES.md and the README).
class CfgPatches
{
	class gebsanimals_sounds_cheetah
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
	class geb_Cheetah_Chirp_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_3",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_4",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_5",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_6",1},
			{"gebsanimals\data\fauna\cheetah\sounds\chirp_7",1}
		};
		volume=1.0897;
		range=150;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Churr_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\churr_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\churr_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\churr_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\churr_3",1}
		};
		volume=0.5272;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Purr_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\purr_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\purr_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\purr_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\purr_3",1}
		};
		volume=0.383;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Growl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\growl_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\growl_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\growl_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\growl_3",1}
		};
		volume=0.353;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Hiss_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\hiss_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\hiss_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\hiss_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\hiss_3",1}
		};
		volume=0.4447;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Spit_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\spit_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\spit_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\spit_2",1}
		};
		volume=0.4669;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Moan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\moan_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\moan_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\moan_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\moan_3",1}
		};
		volume=0.4685;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Meow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\meow_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\meow_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\meow_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\meow_3",1}
		};
		volume=0.6015;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Snarl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\snarl_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\snarl_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\snarl_2",1}
		};
		volume=0.5741;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\hurt_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\hurt_2",1}
		};
		volume=0.7268;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\death_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\death_1",1}
		};
		volume=0.6222;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Pant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\pant_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\pant_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\pant_2",1}
		};
		volume=0.6652;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Yawn_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\yawn_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\yawn_1",1}
		};
		volume=0.588;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Cheetah_Eat_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\cheetah\sounds\eat_0",1},
			{"gebsanimals\data\fauna\cheetah\sounds\eat_1",1},
			{"gebsanimals\data\fauna\cheetah\sounds\eat_2",1},
			{"gebsanimals\data\fauna\cheetah\sounds\eat_3",1}
		};
		volume=0.6198;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Cheetah_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Cheetah_Chirp_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Chirp_SoundShader"};
	};
	class geb_Cheetah_Churr_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Churr_SoundShader"};
	};
	class geb_Cheetah_Purr_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Purr_SoundShader"};
	};
	class geb_Cheetah_Growl_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Growl_SoundShader"};
	};
	class geb_Cheetah_Hiss_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Hiss_SoundShader"};
	};
	class geb_Cheetah_Spit_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Spit_SoundShader"};
	};
	class geb_Cheetah_Moan_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Moan_SoundShader"};
	};
	class geb_Cheetah_Meow_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Meow_SoundShader"};
	};
	class geb_Cheetah_Snarl_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Snarl_SoundShader"};
	};
	class geb_Cheetah_Hurt_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Hurt_SoundShader"};
	};
	class geb_Cheetah_Death_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Death_SoundShader"};
	};
	class geb_Cheetah_Pant_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Pant_SoundShader"};
	};
	class geb_Cheetah_Yawn_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Yawn_SoundShader"};
	};
	class geb_Cheetah_Eat_SoundSet: geb_Cheetah_base_SoundSet
	{
		soundShaders[]={"geb_Cheetah_Eat_SoundShader"};
	};
};
