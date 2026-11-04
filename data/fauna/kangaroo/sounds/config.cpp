// The kangaroo's voice, its thump, its landings and grazing; written by tools/kangaroo/make_sounds.py
// (sources and credits there and in tools/kangaroo/source/SOURCES.md).
class CfgPatches
{
	class gebsanimals_sounds_kangaroo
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
	class geb_Kangaroo_Cough_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_1",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_2",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_3",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_4",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_5",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\cough_6",1}
		};
		volume=0.3558;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Coughs_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\coughs_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\coughs_1",1}
		};
		volume=0.2968;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Growl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\growl_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\growl_1",1}
		};
		volume=0.3854;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\grunt_2",1}
		};
		volume=0.3711;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Hiss_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\hiss_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\hiss_1",1}
		};
		volume=0.3957;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\hurt_1",1}
		};
		volume=0.5718;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Dying_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\dying_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\dying_1",1}
		};
		volume=0.4985;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Huff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\huff_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\huff_1",1}
		};
		volume=0.7946;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Thump_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\thump_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\thump_1",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\thump_2",1}
		};
		volume=0.2378;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Hop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\hop_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\hop_1",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\hop_2",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\hop_3",1}
		};
		volume=0.4969;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Crop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\crop_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\crop_1",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\crop_2",1}
		};
		volume=0.396;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Kangaroo_Fall_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\kangaroo\sounds\fall_0",1},
			{"gebsanimals\data\fauna\kangaroo\sounds\fall_1",1}
		};
		volume=0.1582;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Kangaroo_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Kangaroo_Cough_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Cough_SoundShader"};
	};
	class geb_Kangaroo_Coughs_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Coughs_SoundShader"};
	};
	class geb_Kangaroo_Growl_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Growl_SoundShader"};
	};
	class geb_Kangaroo_Grunt_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Grunt_SoundShader"};
	};
	class geb_Kangaroo_Hiss_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Hiss_SoundShader"};
	};
	class geb_Kangaroo_Hurt_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Hurt_SoundShader"};
	};
	class geb_Kangaroo_Dying_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Dying_SoundShader"};
	};
	class geb_Kangaroo_Huff_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Huff_SoundShader"};
	};
	class geb_Kangaroo_Thump_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Thump_SoundShader"};
	};
	class geb_Kangaroo_Hop_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Hop_SoundShader"};
	};
	class geb_Kangaroo_Crop_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Crop_SoundShader"};
	};
	class geb_Kangaroo_Fall_SoundSet: geb_Kangaroo_base_SoundSet
	{
		soundShaders[]={"geb_Kangaroo_Fall_SoundShader"};
	};
};
