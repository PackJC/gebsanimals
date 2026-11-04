// The mallard's calls, splashes and wing whistle; written by tools/duck/make_sounds.py (sources and
// credits there and in the README).
class CfgPatches
{
	class gebsanimals_sounds_mallard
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
	class geb_Mallard_Quack_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\mallard\sounds\quack_0",1},
			{"gebsanimals\data\fauna\mallard\sounds\quack_1",1},
			{"gebsanimals\data\fauna\mallard\sounds\quack_2",1},
			{"gebsanimals\data\fauna\mallard\sounds\quack_3",1},
			{"gebsanimals\data\fauna\mallard\sounds\quack_4",1}
		};
		volume=0.73;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Mallard_Alarm_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\mallard\sounds\alarm_0",1},
			{"gebsanimals\data\fauna\mallard\sounds\alarm_1",1},
			{"gebsanimals\data\fauna\mallard\sounds\alarm_2",1},
			{"gebsanimals\data\fauna\mallard\sounds\alarm_3",1}
		};
		volume=0.7177;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Mallard_Chatter_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\mallard\sounds\chatter_0",1},
			{"gebsanimals\data\fauna\mallard\sounds\chatter_1",1},
			{"gebsanimals\data\fauna\mallard\sounds\chatter_2",1},
			{"gebsanimals\data\fauna\mallard\sounds\chatter_3",1}
		};
		volume=0.3794;
		range=35;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Mallard_Splash_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\mallard\sounds\splash_0",1},
			{"gebsanimals\data\fauna\mallard\sounds\splash_1",1},
			{"gebsanimals\data\fauna\mallard\sounds\splash_2",1},
			{"gebsanimals\data\fauna\mallard\sounds\splash_3",1}
		};
		volume=0.3845;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Mallard_Wings_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\mallard\sounds\wings_0",1},
			{"gebsanimals\data\fauna\mallard\sounds\wings_1",1},
			{"gebsanimals\data\fauna\mallard\sounds\wings_2",1}
		};
		volume=0.3358;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Mallard_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Mallard_Quack_SoundSet: geb_Mallard_base_SoundSet
	{
		soundShaders[]={"geb_Mallard_Quack_SoundShader"};
	};
	class geb_Mallard_Alarm_SoundSet: geb_Mallard_base_SoundSet
	{
		soundShaders[]={"geb_Mallard_Alarm_SoundShader"};
	};
	class geb_Mallard_Chatter_SoundSet: geb_Mallard_base_SoundSet
	{
		soundShaders[]={"geb_Mallard_Chatter_SoundShader"};
	};
	class geb_Mallard_Splash_SoundSet: geb_Mallard_base_SoundSet
	{
		soundShaders[]={"geb_Mallard_Splash_SoundShader"};
	};
	class geb_Mallard_Wings_SoundSet: geb_Mallard_base_SoundSet
	{
		soundShaders[]={"geb_Mallard_Wings_SoundShader"};
	};
};
