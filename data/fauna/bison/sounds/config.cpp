// The bison's voice, snorts and grazing; written by tools/bison/make_sounds.py (sources and credits there:
// the US National Park Service's recordings in Yellowstone, public domain).
class CfgPatches
{
	class gebsanimals_sounds_bison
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
	class geb_Bison_Bellow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\bellow_0",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_1",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_2",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_3",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_4",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_5",1}
		};
		volume=0.6478;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Bison_Bellow_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\bellow_0_taildistant",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_1_taildistant",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_2_taildistant",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_3_taildistant",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_4_taildistant",1},
			{"gebsanimals\data\fauna\bison\sounds\bellow_5_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Bison_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\bison\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\bison\sounds\grunt_2",1},
			{"gebsanimals\data\fauna\bison\sounds\grunt_3",1},
			{"gebsanimals\data\fauna\bison\sounds\grunt_4",1}
		};
		volume=0.4166;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\snort_0",1},
			{"gebsanimals\data\fauna\bison\sounds\snort_1",1},
			{"gebsanimals\data\fauna\bison\sounds\snort_2",1},
			{"gebsanimals\data\fauna\bison\sounds\snort_3",1}
		};
		volume=0.2211;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Groan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\groan_0",1},
			{"gebsanimals\data\fauna\bison\sounds\groan_1",1},
			{"gebsanimals\data\fauna\bison\sounds\groan_2",1}
		};
		volume=0.7413;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\bison\sounds\hurt_1",1},
			{"gebsanimals\data\fauna\bison\sounds\hurt_2",1}
		};
		volume=0.6061;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Dying_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\dying_0",1},
			{"gebsanimals\data\fauna\bison\sounds\dying_1",1},
			{"gebsanimals\data\fauna\bison\sounds\dying_2",1}
		};
		volume=0.5153;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Crop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\crop_0",1},
			{"gebsanimals\data\fauna\bison\sounds\crop_1",1},
			{"gebsanimals\data\fauna\bison\sounds\crop_2",1},
			{"gebsanimals\data\fauna\bison\sounds\crop_3",1}
		};
		volume=0.3965;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Bison_Cud_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\bison\sounds\cud_0",1},
			{"gebsanimals\data\fauna\bison\sounds\cud_1",1},
			{"gebsanimals\data\fauna\bison\sounds\cud_2",1}
		};
		volume=0.3894;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Bison_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Bison_Bellow_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Bellow_SoundShader","geb_Bison_Bellow_tailDistant_SoundShader"};
	};
	class geb_Bison_Grunt_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Grunt_SoundShader"};
	};
	class geb_Bison_Snort_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Snort_SoundShader"};
	};
	class geb_Bison_Groan_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Groan_SoundShader"};
	};
	class geb_Bison_Hurt_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Hurt_SoundShader"};
	};
	class geb_Bison_Dying_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Dying_SoundShader"};
	};
	class geb_Bison_Crop_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Crop_SoundShader"};
	};
	class geb_Bison_Cud_SoundSet: geb_Bison_base_SoundSet
	{
		soundShaders[]={"geb_Bison_Cud_SoundShader"};
	};
};
