// The penguin's voice and body sounds; written by tools/penguin/make_sounds.py (sources and credits
// there and in the README).
class CfgPatches
{
	class gebsanimals_sounds_penguin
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
	class geb_Penguin_Call_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\call_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\call_1",1},
			{"gebsanimals\data\fauna\penguin\sounds\call_2",1}
		};
		volume=0.6217;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Penguin_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\penguin\sounds\grunt_2",1},
			{"gebsanimals\data\fauna\penguin\sounds\grunt_3",1}
		};
		volume=0.3915;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Penguin_Death_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\death_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\death_1",1}
		};
		volume=0.5862;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Penguin_Flap_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\flap_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\flap_1",1}
		};
		volume=0.2518;
		range=35;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Penguin_Bite_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\bite_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\bite_1",1},
			{"gebsanimals\data\fauna\penguin\sounds\bite_2",1}
		};
		volume=0.6255;
		range=15;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Penguin_Slide_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\penguin\sounds\slide_0",1},
			{"gebsanimals\data\fauna\penguin\sounds\slide_1",1},
			{"gebsanimals\data\fauna\penguin\sounds\slide_2",1}
		};
		volume=0.4494;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Penguin_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Penguin_Call_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Call_SoundShader"};
	};
	class geb_Penguin_Grunt_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Grunt_SoundShader"};
	};
	class geb_Penguin_Death_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Death_SoundShader"};
	};
	class geb_Penguin_Flap_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Flap_SoundShader"};
	};
	class geb_Penguin_Bite_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Bite_SoundShader"};
	};
	class geb_Penguin_Slide_SoundSet: geb_Penguin_base_SoundSet
	{
		soundShaders[]={"geb_Penguin_Slide_SoundShader"};
	};
};
