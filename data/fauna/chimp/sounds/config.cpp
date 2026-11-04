// The chimpanzee's voice and the slap of its hands; written by tools/chimp/make_sounds.py (sources and
// credits there and in the README).
class CfgPatches
{
	class gebsanimals_sounds_chimp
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
	class geb_Chimp_Pant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\pant_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\pant_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\pant_2",1},
			{"gebsanimals\data\fauna\chimp\sounds\pant_3",1}
		};
		volume=0.8258;
		range=35;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\grunt_2",1}
		};
		volume=0.6805;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Hoot_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\hoot_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_2",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_3",1}
		};
		volume=1.1813;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Chimp_Hoot_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\hoot_0_taildistant",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_1_taildistant",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_2_taildistant",1},
			{"gebsanimals\data\fauna\chimp\sounds\hoot_3_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_Chimp_Bark_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\bark_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\bark_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\bark_2",1}
		};
		volume=1.0041;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Scream_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\scream_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\scream_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\scream_2",1},
			{"gebsanimals\data\fauna\chimp\sounds\scream_3",1},
			{"gebsanimals\data\fauna\chimp\sounds\scream_4",1},
			{"gebsanimals\data\fauna\chimp\sounds\scream_5",1}
		};
		volume=0.9823;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Display_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\display_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\display_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\display_2",1}
		};
		volume=1.0297;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Chimp_Display_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\display_0_taildistant",1},
			{"gebsanimals\data\fauna\chimp\sounds\display_1_taildistant",1},
			{"gebsanimals\data\fauna\chimp\sounds\display_2_taildistant",1}
		};
		volume=3.1623;
		range=650;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1}};
	};
	class geb_Chimp_Attack_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\attack_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\attack_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\attack_2",1},
			{"gebsanimals\data\fauna\chimp\sounds\attack_3",1}
		};
		volume=0.7747;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\death_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\death_1",1}
		};
		volume=0.7589;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Chimp_Slap_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\chimp\sounds\slap_0",1},
			{"gebsanimals\data\fauna\chimp\sounds\slap_1",1},
			{"gebsanimals\data\fauna\chimp\sounds\slap_2",1},
			{"gebsanimals\data\fauna\chimp\sounds\slap_3",1}
		};
		volume=0.8439;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Chimp_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Chimp_Pant_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Pant_SoundShader"};
	};
	class geb_Chimp_Grunt_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Grunt_SoundShader"};
	};
	class geb_Chimp_Hoot_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Hoot_SoundShader","geb_Chimp_Hoot_tailDistant_SoundShader"};
	};
	class geb_Chimp_Bark_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Bark_SoundShader"};
	};
	class geb_Chimp_Scream_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Scream_SoundShader"};
	};
	class geb_Chimp_Display_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Display_SoundShader","geb_Chimp_Display_tailDistant_SoundShader"};
	};
	class geb_Chimp_Attack_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Attack_SoundShader"};
	};
	class geb_Chimp_Death_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Death_SoundShader"};
	};
	class geb_Chimp_Slap_SoundSet: geb_Chimp_base_SoundSet
	{
		soundShaders[]={"geb_Chimp_Slap_SoundShader"};
	};
};
