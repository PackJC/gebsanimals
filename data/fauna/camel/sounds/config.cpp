// The camel's voice, cud chewing and grazing; written by tools/camel/make_sounds.py (sources and credits
// there and in tools/camel/source/SOURCES.md).
class CfgPatches
{
	class gebsanimals_sounds_camel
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
	class geb_Camel_Groan_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\groan_0",1},
			{"gebsanimals\data\fauna\camel\sounds\groan_1",1},
			{"gebsanimals\data\fauna\camel\sounds\groan_2",1},
			{"gebsanimals\data\fauna\camel\sounds\groan_3",1}
		};
		volume=0.4161;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Bellow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\bellow_0",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_1",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_2",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_3",1}
		};
		volume=0.3686;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Camel_Bellow_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\bellow_0_taildistant",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_1_taildistant",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_2_taildistant",1},
			{"gebsanimals\data\fauna\camel\sounds\bellow_3_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_Camel_Alarm_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\alarm_0",1},
			{"gebsanimals\data\fauna\camel\sounds\alarm_1",1},
			{"gebsanimals\data\fauna\camel\sounds\alarm_2",1}
		};
		volume=0.3778;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Camel_Alarm_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\alarm_0_taildistant",1},
			{"gebsanimals\data\fauna\camel\sounds\alarm_1_taildistant",1},
			{"gebsanimals\data\fauna\camel\sounds\alarm_2_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_Camel_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\camel\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\camel\sounds\grunt_2",1},
			{"gebsanimals\data\fauna\camel\sounds\grunt_3",1}
		};
		volume=0.3461;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Dying_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\dying_0",1},
			{"gebsanimals\data\fauna\camel\sounds\dying_1",1},
			{"gebsanimals\data\fauna\camel\sounds\dying_2",1}
		};
		volume=0.5186;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Rumble_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\rumble_0",1},
			{"gebsanimals\data\fauna\camel\sounds\rumble_1",1},
			{"gebsanimals\data\fauna\camel\sounds\rumble_2",1}
		};
		volume=0.4916;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Growl_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\growl_0",1},
			{"gebsanimals\data\fauna\camel\sounds\growl_1",1},
			{"gebsanimals\data\fauna\camel\sounds\growl_2",1}
		};
		volume=0.3876;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Spit_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\spit_0",1},
			{"gebsanimals\data\fauna\camel\sounds\spit_1",1}
		};
		volume=0.3494;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Regurgitate_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\regurgitate_0",1}
		};
		volume=0.2574;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Cud_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\cud_0",1},
			{"gebsanimals\data\fauna\camel\sounds\cud_1",1},
			{"gebsanimals\data\fauna\camel\sounds\cud_2",1}
		};
		volume=0.333;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Crop_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\crop_0",1},
			{"gebsanimals\data\fauna\camel\sounds\crop_1",1},
			{"gebsanimals\data\fauna\camel\sounds\crop_2",1}
		};
		volume=0.396;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Camel_Fall_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\camel\sounds\fall_0",1},
			{"gebsanimals\data\fauna\camel\sounds\fall_1",1}
		};
		volume=0.2243;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Camel_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Camel_Groan_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Groan_SoundShader"};
	};
	class geb_Camel_Bellow_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Bellow_SoundShader","geb_Camel_Bellow_tailDistant_SoundShader"};
	};
	class geb_Camel_Alarm_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Alarm_SoundShader","geb_Camel_Alarm_tailDistant_SoundShader"};
	};
	class geb_Camel_Grunt_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Grunt_SoundShader"};
	};
	class geb_Camel_Dying_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Dying_SoundShader"};
	};
	class geb_Camel_Rumble_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Rumble_SoundShader"};
	};
	class geb_Camel_Growl_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Growl_SoundShader"};
	};
	class geb_Camel_Spit_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Spit_SoundShader"};
	};
	class geb_Camel_Regurgitate_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Regurgitate_SoundShader"};
	};
	class geb_Camel_Cud_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Cud_SoundShader"};
	};
	class geb_Camel_Crop_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Crop_SoundShader"};
	};
	class geb_Camel_Fall_SoundSet: geb_Camel_base_SoundSet
	{
		soundShaders[]={"geb_Camel_Fall_SoundShader"};
	};
};
