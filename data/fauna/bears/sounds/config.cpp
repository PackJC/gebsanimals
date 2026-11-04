// The black bear's and the panda's own calls; written by tools/bears/make_sounds.py (sources and credits
// there and in the README). The polar bear keeps vanilla's bear voice.
class CfgPatches
{
	class gebsanimals_sounds_bears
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
	class geb_BlackBear_Huff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bears\sounds\blackbear_huff_0",1},
			{"gebsanimals\data\fauna\bears\sounds\blackbear_huff_1",1},
			{"gebsanimals\data\fauna\bears\sounds\blackbear_huff_2",1},
			{"gebsanimals\data\fauna\bears\sounds\blackbear_huff_3",1}
		};
		volume=0.7632;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_BlackBear_Pop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bears\sounds\blackbear_pop_0",1},
			{"gebsanimals\data\fauna\bears\sounds\blackbear_pop_1",1}
		};
		volume=0.7829;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Panda_Bleat_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bears\sounds\panda_bleat_0",1},
			{"gebsanimals\data\fauna\bears\sounds\panda_bleat_1",1},
			{"gebsanimals\data\fauna\bears\sounds\panda_bleat_2",1},
			{"gebsanimals\data\fauna\bears\sounds\panda_bleat_3",1}
		};
		volume=0.446;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Bears_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_BlackBear_Huff_SoundSet: geb_Bears_base_SoundSet
	{
		soundShaders[]={"geb_BlackBear_Huff_SoundShader"};
	};
	class geb_BlackBear_Pop_SoundSet: geb_Bears_base_SoundSet
	{
		soundShaders[]={"geb_BlackBear_Pop_SoundShader"};
	};
	class geb_Panda_Bleat_SoundSet: geb_Bears_base_SoundSet
	{
		soundShaders[]={"geb_Panda_Bleat_SoundShader"};
	};
};
