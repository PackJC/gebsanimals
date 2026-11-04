// The humpback's blows, voice and splashes; written by tools/whale/make_sounds.py (all made there),
// levelled against vanilla's calls by tools/sounds/make_levels.py.
class CfgPatches
{
	class gebsanimals_sounds_whale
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
	class geb_Whale_Blow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\blow_0",1},
			{"gebsanimals\data\fauna\whale\sounds\blow_1",1},
			{"gebsanimals\data\fauna\whale\sounds\blow_2",1}
		};
		volume=1.2329;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Whale_Blow_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\blow_0_taildistant",1},
			{"gebsanimals\data\fauna\whale\sounds\blow_1_taildistant",1},
			{"gebsanimals\data\fauna\whale\sounds\blow_2_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Whale_Inhale_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\inhale_0",1},
			{"gebsanimals\data\fauna\whale\sounds\inhale_1",1}
		};
		volume=0.2614;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_BlowLand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\blow_land_0",1},
			{"gebsanimals\data\fauna\whale\sounds\blow_land_1",1}
		};
		volume=0.7596;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Moan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\moan_0",1},
			{"gebsanimals\data\fauna\whale\sounds\moan_1",1},
			{"gebsanimals\data\fauna\whale\sounds\moan_2",1}
		};
		volume=0.4301;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Whale_Moan_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\moan_0_taildistant",1},
			{"gebsanimals\data\fauna\whale\sounds\moan_1_taildistant",1},
			{"gebsanimals\data\fauna\whale\sounds\moan_2_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_Whale_Groan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\groan_0",1},
			{"gebsanimals\data\fauna\whale\sounds\groan_1",1}
		};
		volume=0.3832;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Exhale_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\exhale_0",1}
		};
		volume=0.3959;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Thump_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\thump_0",1},
			{"gebsanimals\data\fauna\whale\sounds\thump_1",1},
			{"gebsanimals\data\fauna\whale\sounds\thump_2",1}
		};
		volume=0.4853;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Splash_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\splash_0",1},
			{"gebsanimals\data\fauna\whale\sounds\splash_1",1}
		};
		volume=0.8643;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Pour_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\pour_0",1},
			{"gebsanimals\data\fauna\whale\sounds\pour_1",1}
		};
		volume=0.3513;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Whale_Crash_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\crash_0",1},
			{"gebsanimals\data\fauna\whale\sounds\crash_1",1}
		};
		volume=0.9762;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Whale_Crash_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\whale\sounds\crash_0_taildistant",1},
			{"gebsanimals\data\fauna\whale\sounds\crash_1_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
};
class CfgSoundSets
{
	class geb_Whale_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Whale_Blow_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Blow_SoundShader","geb_Whale_Blow_tailDistant_SoundShader"};
	};
	class geb_Whale_Inhale_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Inhale_SoundShader"};
	};
	class geb_Whale_BlowLand_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_BlowLand_SoundShader"};
	};
	class geb_Whale_Moan_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Moan_SoundShader","geb_Whale_Moan_tailDistant_SoundShader"};
	};
	class geb_Whale_Groan_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Groan_SoundShader"};
	};
	class geb_Whale_Exhale_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Exhale_SoundShader"};
	};
	class geb_Whale_Thump_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Thump_SoundShader"};
	};
	class geb_Whale_Splash_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Splash_SoundShader"};
	};
	class geb_Whale_Pour_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Pour_SoundShader"};
	};
	class geb_Whale_Crash_SoundSet: geb_Whale_base_SoundSet
	{
		soundShaders[]={"geb_Whale_Crash_SoundShader","geb_Whale_Crash_tailDistant_SoundShader"};
	};
};
