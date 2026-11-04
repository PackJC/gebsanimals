// The peacock's voice and body sounds; written by tools/peacock/make_sounds.py (sources and credits
// there and in tools/peacock/source/SOURCES.md).
class CfgPatches
{
	class gebsanimals_sounds_peacock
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
	class geb_Peacock_Call_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\call_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_2",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_3",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_4",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_5",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_6",1},
			{"gebsanimals\data\fauna\peacock\sounds\call_7",1}
		};
		volume=0.6527;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Alarm_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\alarm_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\alarm_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\alarm_2",1},
			{"gebsanimals\data\fauna\peacock\sounds\alarm_3",1}
		};
		volume=0.7129;
		range=100;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Honk_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\honk_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\honk_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\honk_2",1}
		};
		volume=0.6463;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Rattle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\rattle_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\rattle_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\rattle_2",1}
		};
		volume=0.4168;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Peck_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\peck_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\peck_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\peck_2",1}
		};
		volume=0.5708;
		range=10;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Flap_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\flap_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\flap_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\flap_2",1},
			{"gebsanimals\data\fauna\peacock\sounds\flap_3",1}
		};
		volume=0.1897;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Takeoff_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\takeoff_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\takeoff_1",1}
		};
		volume=0.2258;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Ruffle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\ruffle_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\ruffle_1",1},
			{"gebsanimals\data\fauna\peacock\sounds\ruffle_2",1}
		};
		volume=0.3257;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Peacock_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\peacock\sounds\death_0",1},
			{"gebsanimals\data\fauna\peacock\sounds\death_1",1}
		};
		volume=0.546;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Peacock_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Peacock_Call_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Call_SoundShader"};
	};
	class geb_Peacock_Alarm_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Alarm_SoundShader"};
	};
	class geb_Peacock_Honk_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Honk_SoundShader"};
	};
	class geb_Peacock_Rattle_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Rattle_SoundShader"};
	};
	class geb_Peacock_Peck_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Peck_SoundShader"};
	};
	class geb_Peacock_Flap_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Flap_SoundShader"};
	};
	class geb_Peacock_Takeoff_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Takeoff_SoundShader"};
	};
	class geb_Peacock_Ruffle_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Ruffle_SoundShader"};
	};
	class geb_Peacock_Death_SoundSet: geb_Peacock_base_SoundSet
	{
		soundShaders[]={"geb_Peacock_Death_SoundShader"};
	};
};
