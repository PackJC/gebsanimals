// The giant spider's hisses, clicks, screeches, spit and silk; written by tools/spider/make_sounds.py (all
// made there), levelled against vanilla's calls by tools/sounds/make_levels.py.
class CfgPatches
{
	class gebsanimals_sounds_spider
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
	class geb_GiantSpider_Hiss_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\hiss_0",1},
			{"gebsanimals\data\fauna\spider\sounds\hiss_1",1},
			{"gebsanimals\data\fauna\spider\sounds\hiss_2",1}
		};
		volume=0.6762;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Click_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\click_0",1},
			{"gebsanimals\data\fauna\spider\sounds\click_1",1},
			{"gebsanimals\data\fauna\spider\sounds\click_2",1}
		};
		volume=1.0871;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Chitter_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\chitter_0",1},
			{"gebsanimals\data\fauna\spider\sounds\chitter_1",1},
			{"gebsanimals\data\fauna\spider\sounds\chitter_2",1}
		};
		volume=0.7782;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Rattle_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\rattle_0",1},
			{"gebsanimals\data\fauna\spider\sounds\rattle_1",1}
		};
		volume=0.8745;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Screech_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\screech_0",1},
			{"gebsanimals\data\fauna\spider\sounds\screech_1",1},
			{"gebsanimals\data\fauna\spider\sounds\screech_2",1}
		};
		volume=1.3363;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Hurt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\hurt_0",1},
			{"gebsanimals\data\fauna\spider\sounds\hurt_1",1},
			{"gebsanimals\data\fauna\spider\sounds\hurt_2",1}
		};
		volume=1.8245;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\death_0",1},
			{"gebsanimals\data\fauna\spider\sounds\death_1",1}
		};
		volume=1.0948;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Spit_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\spit_0",1},
			{"gebsanimals\data\fauna\spider\sounds\spit_1",1},
			{"gebsanimals\data\fauna\spider\sounds\spit_2",1}
		};
		volume=1.0884;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Web_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\web_0",1},
			{"gebsanimals\data\fauna\spider\sounds\web_1",1},
			{"gebsanimals\data\fauna\spider\sounds\web_2",1}
		};
		volume=0.525;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_Eat_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\eat_0",1},
			{"gebsanimals\data\fauna\spider\sounds\eat_1",1}
		};
		volume=0.6047;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_VenomHit_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\venomhit_0",1},
			{"gebsanimals\data\fauna\spider\sounds\venomhit_1",1},
			{"gebsanimals\data\fauna\spider\sounds\venomhit_2",1}
		};
		volume=0.6288;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_GiantSpider_WebHit_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\spider\sounds\webhit_0",1},
			{"gebsanimals\data\fauna\spider\sounds\webhit_1",1},
			{"gebsanimals\data\fauna\spider\sounds\webhit_2",1}
		};
		volume=0.7547;
		range=25;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_GiantSpider_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_GiantSpider_Hiss_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Hiss_SoundShader"};
	};
	class geb_GiantSpider_Click_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Click_SoundShader"};
	};
	class geb_GiantSpider_Chitter_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Chitter_SoundShader"};
	};
	class geb_GiantSpider_Rattle_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Rattle_SoundShader"};
	};
	class geb_GiantSpider_Screech_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Screech_SoundShader"};
	};
	class geb_GiantSpider_Hurt_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Hurt_SoundShader"};
	};
	class geb_GiantSpider_Death_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Death_SoundShader"};
	};
	class geb_GiantSpider_Spit_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Spit_SoundShader"};
	};
	class geb_GiantSpider_Web_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Web_SoundShader"};
	};
	class geb_GiantSpider_Eat_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_Eat_SoundShader"};
	};
	class geb_GiantSpider_VenomHit_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_VenomHit_SoundShader"};
	};
	class geb_GiantSpider_WebHit_SoundSet: geb_GiantSpider_base_SoundSet
	{
		soundShaders[]={"geb_GiantSpider_WebHit_SoundShader"};
	};
};
