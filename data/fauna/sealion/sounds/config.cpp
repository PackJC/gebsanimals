// The sea lions' voices (the bull's and the cow's); written by tools/sealion/make_sounds.py (sources and
// credits there and in tools/sealion/source/SOURCES.md).
class CfgPatches
{
	class gebsanimals_sounds_sealion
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
	class geb_SeaLion_Bark_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\bark_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_2",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_3",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_4",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_5",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_6",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_7",1}
		};
		volume=0.8527;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_SeaLion_Bark_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\bark_0_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_1_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_2_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_3_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_4_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_5_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_6_taildistant",1},
			{"gebsanimals\data\fauna\sealion\sounds\bark_7_taildistant",1}
		};
		volume=3.1623;
		range=450;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{450,1}};
	};
	class geb_SeaLion_Growl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\growl_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\growl_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\growl_2",1}
		};
		volume=0.4131;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLion_Pain_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\pain_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\pain_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\pain_2",1}
		};
		volume=0.5024;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLion_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\grunt_2",1}
		};
		volume=0.4693;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLion_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\snort_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\snort_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\snort_2",1}
		};
		volume=0.3983;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLion_Sigh_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\sigh_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\sigh_1",1}
		};
		volume=0.5676;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLionCow_Bark_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_1",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_2",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_3",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_4",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_5",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowbark_6",1}
		};
		volume=0.7552;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLionCow_Growl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\cowgrowl_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowgrowl_1",1}
		};
		volume=0.3739;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLionCow_Pain_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\cowpain_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowpain_1",1}
		};
		volume=0.514;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_SeaLionCow_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\sealion\sounds\cowgrunt_0",1},
			{"gebsanimals\data\fauna\sealion\sounds\cowgrunt_1",1}
		};
		volume=0.4687;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_SeaLion_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_SeaLion_Bark_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Bark_SoundShader","geb_SeaLion_Bark_tailDistant_SoundShader"};
	};
	class geb_SeaLion_Growl_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Growl_SoundShader"};
	};
	class geb_SeaLion_Pain_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Pain_SoundShader"};
	};
	class geb_SeaLion_Grunt_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Grunt_SoundShader"};
	};
	class geb_SeaLion_Snort_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Snort_SoundShader"};
	};
	class geb_SeaLion_Sigh_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLion_Sigh_SoundShader"};
	};
	class geb_SeaLionCow_Bark_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLionCow_Bark_SoundShader"};
	};
	class geb_SeaLionCow_Growl_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLionCow_Growl_SoundShader"};
	};
	class geb_SeaLionCow_Pain_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLionCow_Pain_SoundShader"};
	};
	class geb_SeaLionCow_Grunt_SoundSet: geb_SeaLion_base_SoundSet
	{
		soundShaders[]={"geb_SeaLionCow_Grunt_SoundShader"};
	};
};
