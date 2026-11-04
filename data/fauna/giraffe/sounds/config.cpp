// The giraffe's voice, browsing and footfall weight; written by tools/giraffe/make_sounds.py (sources
// and credits there and in the README).
class CfgPatches
{
	class gebsanimals_sounds_giraffe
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
	class geb_Giraffe_Grunt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\grunt_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\grunt_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\grunt_2",1}
		};
		volume=0.2825;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Giraffe_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\snort_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\snort_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\burst_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\burst_1",1}
		};
		volume=0.3809;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Giraffe_Hum_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\hum_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\hum_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\hum_2",1},
			{"gebsanimals\data\fauna\giraffe\sounds\hum_3",1},
			{"gebsanimals\data\fauna\giraffe\sounds\hum_4",1},
			{"gebsanimals\data\fauna\giraffe\sounds\hum_5",1}
		};
		volume=0.3047;
		range=30;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Giraffe_Browse_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\strip_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\strip_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\strip_2",1},
			{"gebsanimals\data\fauna\giraffe\sounds\strip_3",1}
		};
		volume=0.3135;
		range=20;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Giraffe_Fall_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\fall_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\fall_1",1}
		};
		volume=0.2257;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Giraffe_ThudWalk_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\thud_walk_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_walk_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_walk_2",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_walk_3",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_walk_4",1}
		};
		volume=0.8;
		range=60;
		rangeCurve[]={{0,1},{15,0.5},{35,0.2},{60,0}};
	};
	class geb_Giraffe_ThudRun_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\giraffe\sounds\thud_run_0",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_run_1",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_run_2",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_run_3",1},
			{"gebsanimals\data\fauna\giraffe\sounds\thud_run_4",1}
		};
		volume=1;
		range=60;
		rangeCurve[]={{0,1},{15,0.5},{35,0.2},{60,0}};
	};
};
class CfgSoundSets
{
	class geb_Giraffe_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Giraffe_Grunt_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_Grunt_SoundShader"};
	};
	class geb_Giraffe_Snort_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_Snort_SoundShader"};
	};
	class geb_Giraffe_Hum_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_Hum_SoundShader"};
	};
	class geb_Giraffe_Browse_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_Browse_SoundShader"};
	};
	class geb_Giraffe_Fall_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_Fall_SoundShader"};
	};
	class geb_Giraffe_ThudWalk_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_ThudWalk_SoundShader"};
	};
	class geb_Giraffe_ThudRun_SoundSet: geb_Giraffe_base_SoundSet
	{
		soundShaders[]={"geb_Giraffe_ThudRun_SoundShader"};
	};
};
