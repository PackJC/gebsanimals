// The water buffalo's voice, snorts and grazing; written by tools/waterbuffalo/make_sounds.py (sources and
// credits there and in tools/waterbuffalo/source/SOURCES.md: Freesound CC0 recordings, an NPS grazing herd).
class CfgPatches
{
	class gebsanimals_sounds_waterbuffalo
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
	class geb_WaterBuffalo_Bellow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_2",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_3",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_4",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_5",1}
		};
		volume=0.5599;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_WaterBuffalo_Bellow_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_0_taildistant",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_1_taildistant",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_2_taildistant",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_3_taildistant",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_4_taildistant",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\bellow_5_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_WaterBuffalo_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\grunt_2",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\grunt_3",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\grunt_4",1}
		};
		volume=0.3625;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\snort_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\snort_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\snort_2",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\snort_3",1}
		};
		volume=0.2201;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Groan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\groan_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\groan_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\groan_2",1}
		};
		volume=0.7026;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\hurt_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\hurt_2",1}
		};
		volume=0.5923;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Dying_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\dying_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\dying_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\dying_2",1}
		};
		volume=0.522;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Crop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\crop_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\crop_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\crop_2",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\crop_3",1}
		};
		volume=0.3965;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_WaterBuffalo_Cud_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\waterbuffalo\sounds\cud_0",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\cud_1",1},
			{"gebsanimals\data\fauna\waterbuffalo\sounds\cud_2",1}
		};
		volume=0.3894;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_WaterBuffalo_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_WaterBuffalo_Bellow_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Bellow_SoundShader","geb_WaterBuffalo_Bellow_tailDistant_SoundShader"};
	};
	class geb_WaterBuffalo_Grunt_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Grunt_SoundShader"};
	};
	class geb_WaterBuffalo_Snort_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Snort_SoundShader"};
	};
	class geb_WaterBuffalo_Groan_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Groan_SoundShader"};
	};
	class geb_WaterBuffalo_Hurt_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Hurt_SoundShader"};
	};
	class geb_WaterBuffalo_Dying_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Dying_SoundShader"};
	};
	class geb_WaterBuffalo_Crop_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Crop_SoundShader"};
	};
	class geb_WaterBuffalo_Cud_SoundSet: geb_WaterBuffalo_base_SoundSet
	{
		soundShaders[]={"geb_WaterBuffalo_Cud_SoundShader"};
	};
};
