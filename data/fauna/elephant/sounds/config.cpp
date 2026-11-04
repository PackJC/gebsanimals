// The elephant's calls, breaths and footfalls, and its own footstep tables; written by
// tools/elephant/make_sounds.py (sources and credits there and in the README).
class CfgPatches
{
	class gebsanimals_sounds_elephant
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
	class geb_Elephant_Trumpet_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0",1}
		};
		volume=0.6614;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Trumpet_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Alarm_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\chirp_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\chirp_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0",1}
		};
		volume=1.0113;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Alarm_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\chirp_0_taildistant",1},
			{"gebsanimals\data\fauna\elephant\sounds\chirp_1_taildistant",1},
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Distress_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\roar_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\roar_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\roar_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0",1}
		};
		volume=0.8094;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Distress_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\roar_0_taildistant",1},
			{"gebsanimals\data\fauna\elephant\sounds\roar_1_taildistant",1},
			{"gebsanimals\data\fauna\elephant\sounds\roar_2_taildistant",1},
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Rumble_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\rumble_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_5",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_6",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_7",1},
			{"gebsanimals\data\fauna\elephant\sounds\rumble_8",1}
		};
		volume=0.5826;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Breath_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\breath_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\breath_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\breath_2",1}
		};
		volume=0.5831;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Snort_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\snort_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\snort_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\snort_2",1}
		};
		volume=0.5135;
		range=75;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Sigh_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\sigh_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\sigh_1",1}
		};
		volume=0.3746;
		range=45;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Call14_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0",1}
		};
		volume=0.6614;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Call14_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Call16_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\roar_2",1}
		};
		volume=0.9485;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Call16_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\roar_2_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Call18_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0",1}
		};
		volume=0.6614;
		range=200;
		rangeCurve[]={{0,1},{80,0.3},{100,0.3},{150,0.2},{300,0.1},{400,0}};
	};
	class geb_Elephant_Call18_tailDistant_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\trumpet_0_taildistant",1}
		};
		volume=5.0119;
		range=900;
		rangeCurve[]={{0,0},{310,0.1},{400,0.5},{650,1},{900,1}};
	};
	class geb_Elephant_Call20_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\rumble_2",1}
		};
		volume=0.546;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Call22_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\rumble_4",1}
		};
		volume=0.5674;
		range=140;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_StompWalk_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\stomp_walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_walk_4",1}
		};
		volume=0.8;
		range=150;
		rangeCurve[]={{0,1},{25,0.5},{50,0.25},{100,0.08},{150,0}};
	};
	class geb_Elephant_StompRun_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\stomp_run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\stomp_run_4",1}
		};
		volume=1;
		range=150;
		rangeCurve[]={{0,1},{25,0.5},{50,0.25},{100,0.08},{150,0}};
	};
	class geb_Elephant_BodyThud_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\thud_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\thud_1",1}
		};
		volume=1;
		range=120;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_BodyKnee_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\knee_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\knee_1",1}
		};
		volume=1;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_BodyHaunch_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\haunch_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\haunch_1",1}
		};
		volume=1;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_BodyLie_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\lie_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\lie_1",1}
		};
		volume=1;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_BodyPush_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\push_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\push_1",1}
		};
		volume=1;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_BodyRise_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\rise_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\body\rise_1",1}
		};
		volume=1;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Concrete_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Concrete_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Concrete_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Concrete_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Concrete_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\concrete\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Dirt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Dirt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Dirt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Dirt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Dirt_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\dirt\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Forest_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Forest_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Forest_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Forest_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Forest_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\forest\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Grass_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Grass_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Grass_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Grass_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Grass_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grass\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_GrassDry_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_GrassDry_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_GrassDry_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_GrassDry_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_GrassDry_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\grassdry\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Gravel_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Gravel_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Gravel_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Gravel_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Gravel_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\gravel\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Ice_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Ice_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Ice_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Ice_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Ice_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\ice\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Metal_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Metal_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Metal_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Metal_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Metal_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\metal\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Road_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Road_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Road_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Road_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Road_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\road\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Rock_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Rock_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Rock_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Rock_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Rock_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\rock\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Sand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Sand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Sand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Sand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Sand_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\sand\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Snow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Snow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Snow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Snow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Snow_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\snow\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Water_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Water_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Water_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Water_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Water_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\water\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Walk_Wood_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\walk_5",1}
		};
		volume=0.6;
		range=60;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Run_Wood_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_3",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_4",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\run_5",1}
		};
		volume=0.7;
		range=70;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Graze_Wood_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\graze_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\graze_1",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\graze_2",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\graze_3",1}
		};
		volume=0.6;
		range=40;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_Fall_Wood_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\fall_1",1}
		};
		volume=1;
		range=80;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
	class geb_Elephant_LieGround_Wood_SoundShader
	{
		samples[]=
		{
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\fall_0",1},
			{"gebsanimals\data\fauna\elephant\sounds\steps\wood\fall_1",1}
		};
		volume=0.5;
		range=50;
		rangeCurve="defaultAnimalAttenuationCurve";
	};
};
class CfgSoundSets
{
	class geb_Elephant_base_SoundSet
	{
		sound3DProcessingType="animal3DProcessingType";
		volumeCurve="animalAttenuationCurve";
		spatial="true";
		doppler="false";
		loop="false";
	};
	class geb_Elephant_Trumpet_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Trumpet_SoundShader","geb_Elephant_Trumpet_tailDistant_SoundShader"};
	};
	class geb_Elephant_Alarm_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Alarm_SoundShader","geb_Elephant_Alarm_tailDistant_SoundShader"};
	};
	class geb_Elephant_Distress_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Distress_SoundShader","geb_Elephant_Distress_tailDistant_SoundShader"};
	};
	class geb_Elephant_Rumble_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Rumble_SoundShader"};
	};
	class geb_Elephant_Breath_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Breath_SoundShader"};
	};
	class geb_Elephant_Snort_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Snort_SoundShader"};
	};
	class geb_Elephant_Sigh_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Sigh_SoundShader"};
	};
	class geb_Elephant_Call14_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Call14_SoundShader","geb_Elephant_Call14_tailDistant_SoundShader"};
	};
	class geb_Elephant_Call16_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Call16_SoundShader","geb_Elephant_Call16_tailDistant_SoundShader"};
	};
	class geb_Elephant_Call18_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Call18_SoundShader","geb_Elephant_Call18_tailDistant_SoundShader"};
	};
	class geb_Elephant_Call20_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Call20_SoundShader"};
	};
	class geb_Elephant_Call22_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Call22_SoundShader"};
	};
	class geb_Elephant_StompWalk_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_StompWalk_SoundShader"};
	};
	class geb_Elephant_StompRun_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_StompRun_SoundShader"};
	};
	class geb_Elephant_Walk_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Concrete_SoundShader"};
	};
	class geb_Elephant_Run_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Concrete_SoundShader"};
	};
	class geb_Elephant_Graze_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Concrete_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Concrete_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Concrete_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Concrete_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Concrete_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Concrete_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Concrete_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Concrete_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Dirt_SoundShader"};
	};
	class geb_Elephant_Run_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Dirt_SoundShader"};
	};
	class geb_Elephant_Graze_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Dirt_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Dirt_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Dirt_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Dirt_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Dirt_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Dirt_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Dirt_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Dirt_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Forest_SoundShader"};
	};
	class geb_Elephant_Run_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Forest_SoundShader"};
	};
	class geb_Elephant_Graze_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Forest_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Forest_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Forest_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Forest_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Forest_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Forest_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Forest_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Forest_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Grass_SoundShader"};
	};
	class geb_Elephant_Run_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Grass_SoundShader"};
	};
	class geb_Elephant_Graze_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Grass_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Grass_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Grass_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Grass_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Grass_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Grass_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Grass_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Grass_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_GrassDry_SoundShader"};
	};
	class geb_Elephant_Run_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_GrassDry_SoundShader"};
	};
	class geb_Elephant_Graze_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_GrassDry_SoundShader"};
	};
	class geb_Elephant_Bodyfall_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_GrassDry_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_GrassDry_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_GrassDry_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_GrassDry_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_GrassDry_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_GrassDry_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_GrassDry_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Gravel_SoundShader"};
	};
	class geb_Elephant_Run_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Gravel_SoundShader"};
	};
	class geb_Elephant_Graze_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Gravel_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Gravel_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Gravel_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Gravel_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Gravel_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Gravel_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Gravel_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Gravel_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Ice_SoundShader"};
	};
	class geb_Elephant_Run_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Ice_SoundShader"};
	};
	class geb_Elephant_Graze_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Ice_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Ice_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Ice_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Ice_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Ice_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Ice_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Ice_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Ice_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Metal_SoundShader"};
	};
	class geb_Elephant_Run_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Metal_SoundShader"};
	};
	class geb_Elephant_Graze_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Metal_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Metal_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Metal_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Metal_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Metal_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Metal_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Metal_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Metal_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Road_SoundShader"};
	};
	class geb_Elephant_Run_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Road_SoundShader"};
	};
	class geb_Elephant_Graze_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Road_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Road_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Road_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Road_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Road_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Road_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Road_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Road_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Rock_SoundShader"};
	};
	class geb_Elephant_Run_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Rock_SoundShader"};
	};
	class geb_Elephant_Graze_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Rock_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Rock_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Rock_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Rock_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Rock_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Rock_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Rock_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Rock_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Sand_SoundShader"};
	};
	class geb_Elephant_Run_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Sand_SoundShader"};
	};
	class geb_Elephant_Graze_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Sand_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Sand_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Sand_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Sand_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Sand_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Sand_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Sand_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Sand_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Snow_SoundShader"};
	};
	class geb_Elephant_Run_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Snow_SoundShader"};
	};
	class geb_Elephant_Graze_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Snow_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Snow_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Snow_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Snow_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Snow_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Snow_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Snow_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Snow_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Water_SoundShader"};
	};
	class geb_Elephant_Run_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Water_SoundShader"};
	};
	class geb_Elephant_Graze_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Water_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Water_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Water_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Water_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Water_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Water_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Water_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Water_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
	class geb_Elephant_Walk_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Walk_Wood_SoundShader"};
	};
	class geb_Elephant_Run_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Run_Wood_SoundShader"};
	};
	class geb_Elephant_Graze_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Wood_SoundShader"};
	};
	class geb_Elephant_Bodyfall_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Fall_Wood_SoundShader","geb_Elephant_BodyThud_SoundShader"};
	};
	class geb_Elephant_Stand2restA_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Wood_SoundShader","geb_Elephant_BodyKnee_SoundShader"};
	};
	class geb_Elephant_Stand2restB_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Wood_SoundShader","geb_Elephant_BodyHaunch_SoundShader"};
	};
	class geb_Elephant_Stand2restC_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_LieGround_Wood_SoundShader","geb_Elephant_BodyLie_SoundShader"};
	};
	class geb_Elephant_Rest2standA_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Wood_SoundShader","geb_Elephant_BodyPush_SoundShader"};
	};
	class geb_Elephant_Rest2standB_Wood_SoundSet: geb_Elephant_base_SoundSet
	{
		soundShaders[]={"geb_Elephant_Graze_Wood_SoundShader","geb_Elephant_BodyRise_SoundShader"};
	};
};
class CfgSoundTables
{
	class CfgStepSoundTables
	{
		class geb_ElephantWalk_LookupTable
		{
			class geb_ElephantWalk_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Walk_Concrete_SoundSet"};
			};
			class geb_ElephantWalk_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Walk_Dirt_SoundSet"};
			};
			class geb_ElephantWalk_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Walk_Forest_SoundSet"};
			};
			class geb_ElephantWalk_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Walk_Grass_SoundSet"};
			};
			class geb_ElephantWalk_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Walk_Grass_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Walk_Grass_SoundSet"};
			};
			class geb_ElephantWalk_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Walk_GrassDry_SoundSet"};
			};
			class geb_ElephantWalk_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Walk_Gravel_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Walk_Ice_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Walk_Ice_SoundSet"};
			};
			class geb_ElephantWalk_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Walk_Metal_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Walk_Road_SoundSet"};
			};
			class geb_ElephantWalk_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Walk_Rock_SoundSet"};
			};
			class geb_ElephantWalk_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Walk_Rock_SoundSet"};
			};
			class geb_ElephantWalk_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Walk_Rock_SoundSet"};
			};
			class geb_ElephantWalk_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Walk_Sand_SoundSet"};
			};
			class geb_ElephantWalk_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Walk_Sand_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Walk_Sand_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Walk_Snow_SoundSet"};
			};
			class geb_ElephantWalk_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Walk_Snow_SoundSet"};
			};
			class geb_ElephantWalk_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Walk_Water_SoundSet"};
			};
			class geb_ElephantWalk_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Walk_Water_SoundSet"};
			};
			class geb_ElephantWalk_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Walk_Water_SoundSet"};
			};
			class geb_ElephantWalk_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Walk_Water_SoundSet"};
			};
			class geb_ElephantWalk_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Walk_Water_SoundSet"};
			};
			class geb_ElephantWalk_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
			class geb_ElephantWalk_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
			class geb_ElephantWalk_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
			class geb_ElephantWalk_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
			class geb_ElephantWalk_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
			class geb_ElephantWalk_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Walk_Wood_SoundSet"};
			};
		};
		class geb_ElephantRun_LookupTable
		{
			class geb_ElephantRun_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Run_Concrete_SoundSet"};
			};
			class geb_ElephantRun_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Run_Dirt_SoundSet"};
			};
			class geb_ElephantRun_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Run_Forest_SoundSet"};
			};
			class geb_ElephantRun_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Run_Grass_SoundSet"};
			};
			class geb_ElephantRun_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Run_Grass_SoundSet"};
			};
			class geb_ElephantRun_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Run_Grass_SoundSet"};
			};
			class geb_ElephantRun_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Run_GrassDry_SoundSet"};
			};
			class geb_ElephantRun_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Run_Gravel_SoundSet"};
			};
			class geb_ElephantRun_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Run_Ice_SoundSet"};
			};
			class geb_ElephantRun_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Run_Ice_SoundSet"};
			};
			class geb_ElephantRun_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Run_Metal_SoundSet"};
			};
			class geb_ElephantRun_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Run_Road_SoundSet"};
			};
			class geb_ElephantRun_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Run_Rock_SoundSet"};
			};
			class geb_ElephantRun_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Run_Rock_SoundSet"};
			};
			class geb_ElephantRun_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Run_Rock_SoundSet"};
			};
			class geb_ElephantRun_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Run_Sand_SoundSet"};
			};
			class geb_ElephantRun_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Run_Sand_SoundSet"};
			};
			class geb_ElephantRun_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Run_Sand_SoundSet"};
			};
			class geb_ElephantRun_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Run_Snow_SoundSet"};
			};
			class geb_ElephantRun_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Run_Snow_SoundSet"};
			};
			class geb_ElephantRun_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Run_Water_SoundSet"};
			};
			class geb_ElephantRun_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Run_Water_SoundSet"};
			};
			class geb_ElephantRun_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Run_Water_SoundSet"};
			};
			class geb_ElephantRun_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Run_Water_SoundSet"};
			};
			class geb_ElephantRun_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Run_Water_SoundSet"};
			};
			class geb_ElephantRun_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
			class geb_ElephantRun_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
			class geb_ElephantRun_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
			class geb_ElephantRun_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
			class geb_ElephantRun_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
			class geb_ElephantRun_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Run_Wood_SoundSet"};
			};
		};
		class geb_ElephantGrazing_LookupTable
		{
			class geb_ElephantGrazing_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantGrazing_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantGrazing_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantGrazing_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantGrazing_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantGrazing_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantGrazing_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Graze_Ice_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Graze_Ice_SoundSet"};
			};
			class geb_ElephantGrazing_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantGrazing_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantGrazing_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantGrazing_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantGrazing_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantGrazing_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Graze_Snow_SoundSet"};
			};
			class geb_ElephantGrazing_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Graze_Snow_SoundSet"};
			};
			class geb_ElephantGrazing_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantGrazing_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantGrazing_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantGrazing_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantGrazing_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantGrazing_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantGrazing_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantGrazing_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantGrazing_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantGrazing_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantGrazing_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
		};
		class geb_ElephantRub_LookupTable
		{
			class geb_ElephantRub_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Graze_Concrete_SoundSet"};
			};
			class geb_ElephantRub_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Graze_Dirt_SoundSet"};
			};
			class geb_ElephantRub_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Graze_Forest_SoundSet"};
			};
			class geb_ElephantRub_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantRub_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantRub_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Graze_Grass_SoundSet"};
			};
			class geb_ElephantRub_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Graze_GrassDry_SoundSet"};
			};
			class geb_ElephantRub_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Graze_Gravel_SoundSet"};
			};
			class geb_ElephantRub_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Graze_Ice_SoundSet"};
			};
			class geb_ElephantRub_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Graze_Ice_SoundSet"};
			};
			class geb_ElephantRub_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Graze_Metal_SoundSet"};
			};
			class geb_ElephantRub_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Graze_Road_SoundSet"};
			};
			class geb_ElephantRub_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantRub_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantRub_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Graze_Rock_SoundSet"};
			};
			class geb_ElephantRub_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantRub_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantRub_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Graze_Sand_SoundSet"};
			};
			class geb_ElephantRub_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Graze_Snow_SoundSet"};
			};
			class geb_ElephantRub_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Graze_Snow_SoundSet"};
			};
			class geb_ElephantRub_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantRub_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantRub_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantRub_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantRub_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Graze_Water_SoundSet"};
			};
			class geb_ElephantRub_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantRub_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantRub_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantRub_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantRub_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
			class geb_ElephantRub_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Graze_Wood_SoundSet"};
			};
		};
		class geb_ElephantBodyfall_LookupTable
		{
			class geb_ElephantBodyfall_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Bodyfall_Concrete_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Bodyfall_Dirt_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Bodyfall_Forest_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Bodyfall_Grass_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Bodyfall_Grass_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Bodyfall_Grass_SoundSet"};
			};
			class geb_ElephantBodyfall_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Bodyfall_GrassDry_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Bodyfall_Gravel_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Bodyfall_Ice_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Bodyfall_Ice_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Bodyfall_Metal_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Bodyfall_Road_SoundSet"};
			};
			class geb_ElephantBodyfall_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Bodyfall_Rock_SoundSet"};
			};
			class geb_ElephantBodyfall_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Rock_SoundSet"};
			};
			class geb_ElephantBodyfall_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Bodyfall_Rock_SoundSet"};
			};
			class geb_ElephantBodyfall_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Sand_SoundSet"};
			};
			class geb_ElephantBodyfall_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Bodyfall_Sand_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Bodyfall_Sand_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Bodyfall_Snow_SoundSet"};
			};
			class geb_ElephantBodyfall_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Bodyfall_Snow_SoundSet"};
			};
			class geb_ElephantBodyfall_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Water_SoundSet"};
			};
			class geb_ElephantBodyfall_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Bodyfall_Water_SoundSet"};
			};
			class geb_ElephantBodyfall_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Water_SoundSet"};
			};
			class geb_ElephantBodyfall_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Bodyfall_Water_SoundSet"};
			};
			class geb_ElephantBodyfall_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Bodyfall_Water_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
			class geb_ElephantBodyfall_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Bodyfall_Wood_SoundSet"};
			};
		};
		class geb_ElephantSettle_LookupTable
		{
			class geb_ElephantSettle_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantSettle_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantSettle_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantSettle_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantSettle_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantSettle_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantSettle_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Stand2restC_Ice_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Stand2restC_Ice_SoundSet"};
			};
			class geb_ElephantSettle_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantSettle_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantSettle_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantSettle_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantSettle_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantSettle_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Stand2restC_Snow_SoundSet"};
			};
			class geb_ElephantSettle_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Stand2restC_Snow_SoundSet"};
			};
			class geb_ElephantSettle_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantSettle_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantSettle_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantSettle_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantSettle_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantSettle_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantSettle_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantSettle_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantSettle_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantSettle_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantSettle_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
		};
		class geb_ElephantRest2standA_LookupTable
		{
			class geb_ElephantRest2standA_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Rest2standA_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Rest2standA_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Rest2standA_Forest_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Rest2standA_Grass_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Rest2standA_Grass_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Rest2standA_Grass_SoundSet"};
			};
			class geb_ElephantRest2standA_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Rest2standA_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Rest2standA_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Rest2standA_Ice_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Rest2standA_Ice_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Rest2standA_Metal_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Rest2standA_Road_SoundSet"};
			};
			class geb_ElephantRest2standA_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Rest2standA_Rock_SoundSet"};
			};
			class geb_ElephantRest2standA_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Rock_SoundSet"};
			};
			class geb_ElephantRest2standA_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Rest2standA_Rock_SoundSet"};
			};
			class geb_ElephantRest2standA_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Sand_SoundSet"};
			};
			class geb_ElephantRest2standA_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Rest2standA_Sand_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Rest2standA_Sand_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Rest2standA_Snow_SoundSet"};
			};
			class geb_ElephantRest2standA_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Rest2standA_Snow_SoundSet"};
			};
			class geb_ElephantRest2standA_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Water_SoundSet"};
			};
			class geb_ElephantRest2standA_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Rest2standA_Water_SoundSet"};
			};
			class geb_ElephantRest2standA_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Water_SoundSet"};
			};
			class geb_ElephantRest2standA_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Rest2standA_Water_SoundSet"};
			};
			class geb_ElephantRest2standA_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Rest2standA_Water_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
			class geb_ElephantRest2standA_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standA_Wood_SoundSet"};
			};
		};
		class geb_ElephantRest2standB_LookupTable
		{
			class geb_ElephantRest2standB_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Rest2standB_Concrete_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Rest2standB_Dirt_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Rest2standB_Forest_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Rest2standB_Grass_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Rest2standB_Grass_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Rest2standB_Grass_SoundSet"};
			};
			class geb_ElephantRest2standB_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Rest2standB_GrassDry_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Rest2standB_Gravel_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Rest2standB_Ice_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Rest2standB_Ice_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Rest2standB_Metal_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Rest2standB_Road_SoundSet"};
			};
			class geb_ElephantRest2standB_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Rest2standB_Rock_SoundSet"};
			};
			class geb_ElephantRest2standB_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Rock_SoundSet"};
			};
			class geb_ElephantRest2standB_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Rest2standB_Rock_SoundSet"};
			};
			class geb_ElephantRest2standB_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Sand_SoundSet"};
			};
			class geb_ElephantRest2standB_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Rest2standB_Sand_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Rest2standB_Sand_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Rest2standB_Snow_SoundSet"};
			};
			class geb_ElephantRest2standB_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Rest2standB_Snow_SoundSet"};
			};
			class geb_ElephantRest2standB_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Water_SoundSet"};
			};
			class geb_ElephantRest2standB_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Rest2standB_Water_SoundSet"};
			};
			class geb_ElephantRest2standB_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Water_SoundSet"};
			};
			class geb_ElephantRest2standB_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Rest2standB_Water_SoundSet"};
			};
			class geb_ElephantRest2standB_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Rest2standB_Water_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
			class geb_ElephantRest2standB_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Rest2standB_Wood_SoundSet"};
			};
		};
		class geb_ElephantStand2restA_LookupTable
		{
			class geb_ElephantStand2restA_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Stand2restA_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Stand2restA_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Stand2restA_Forest_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Stand2restA_Grass_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Stand2restA_Grass_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Stand2restA_Grass_SoundSet"};
			};
			class geb_ElephantStand2restA_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Stand2restA_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Stand2restA_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Stand2restA_Ice_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Stand2restA_Ice_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Stand2restA_Metal_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Stand2restA_Road_SoundSet"};
			};
			class geb_ElephantStand2restA_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Stand2restA_Rock_SoundSet"};
			};
			class geb_ElephantStand2restA_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Rock_SoundSet"};
			};
			class geb_ElephantStand2restA_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Stand2restA_Rock_SoundSet"};
			};
			class geb_ElephantStand2restA_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Sand_SoundSet"};
			};
			class geb_ElephantStand2restA_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Stand2restA_Sand_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Stand2restA_Sand_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Stand2restA_Snow_SoundSet"};
			};
			class geb_ElephantStand2restA_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Stand2restA_Snow_SoundSet"};
			};
			class geb_ElephantStand2restA_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Water_SoundSet"};
			};
			class geb_ElephantStand2restA_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Stand2restA_Water_SoundSet"};
			};
			class geb_ElephantStand2restA_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Water_SoundSet"};
			};
			class geb_ElephantStand2restA_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Stand2restA_Water_SoundSet"};
			};
			class geb_ElephantStand2restA_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Stand2restA_Water_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
			class geb_ElephantStand2restA_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restA_Wood_SoundSet"};
			};
		};
		class geb_ElephantStand2restB_LookupTable
		{
			class geb_ElephantStand2restB_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Stand2restB_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Stand2restB_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Stand2restB_Forest_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Stand2restB_Grass_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Stand2restB_Grass_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Stand2restB_Grass_SoundSet"};
			};
			class geb_ElephantStand2restB_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Stand2restB_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Stand2restB_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Stand2restB_Ice_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Stand2restB_Ice_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Stand2restB_Metal_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Stand2restB_Road_SoundSet"};
			};
			class geb_ElephantStand2restB_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Stand2restB_Rock_SoundSet"};
			};
			class geb_ElephantStand2restB_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Rock_SoundSet"};
			};
			class geb_ElephantStand2restB_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Stand2restB_Rock_SoundSet"};
			};
			class geb_ElephantStand2restB_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Sand_SoundSet"};
			};
			class geb_ElephantStand2restB_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Stand2restB_Sand_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Stand2restB_Sand_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Stand2restB_Snow_SoundSet"};
			};
			class geb_ElephantStand2restB_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Stand2restB_Snow_SoundSet"};
			};
			class geb_ElephantStand2restB_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Water_SoundSet"};
			};
			class geb_ElephantStand2restB_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Stand2restB_Water_SoundSet"};
			};
			class geb_ElephantStand2restB_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Water_SoundSet"};
			};
			class geb_ElephantStand2restB_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Stand2restB_Water_SoundSet"};
			};
			class geb_ElephantStand2restB_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Stand2restB_Water_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
			class geb_ElephantStand2restB_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restB_Wood_SoundSet"};
			};
		};
		class geb_ElephantStand2restC_LookupTable
		{
			class geb_ElephantStand2restC_concrete_ext
			{
				surface="concrete_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_concrete_int
			{
				surface="concrete_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_concrete_stairs_ext
			{
				surface="concrete_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_concrete_stairs_int
			{
				surface="concrete_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_concrete1
			{
				surface="cp_concrete1";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_concrete2
			{
				surface="cp_concrete2";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_concrete
			{
				surface="sakhal_concrete";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_ceramic_tiles_ext
			{
				surface="ceramic_tiles_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_ceramic_tiles_int
			{
				surface="ceramic_tiles_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_ceramic_tiles_roof_ext
			{
				surface="ceramic_tiles_roof_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_ceramic_tiles_roof_int
			{
				surface="ceramic_tiles_roof_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_lino_ext
			{
				surface="lino_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_lino_int
			{
				surface="lino_int";
				soundSets[]={"geb_Elephant_Stand2restC_Concrete_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_dirt
			{
				surface="cp_dirt";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_dirt_ext
			{
				surface="dirt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_dirt_int
			{
				surface="dirt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_en_soil
			{
				surface="en_soil";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_forest_spruce
			{
				surface="sakhal_forest_spruce";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_volcanic_yellow
			{
				surface="sakhal_volcanic_yellow";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_textile_carpet_ext
			{
				surface="textile_carpet_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_textile_carpet_int
			{
				surface="textile_carpet_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_trash_ext
			{
				surface="trash_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_trash_int
			{
				surface="trash_int";
				soundSets[]={"geb_Elephant_Stand2restC_Dirt_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_broadleaf_dense1
			{
				surface="cp_broadleaf_dense1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_broadleaf_dense2
			{
				surface="cp_broadleaf_dense2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_broadleaf_sparse1
			{
				surface="cp_broadleaf_sparse1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_broadleaf_sparse2
			{
				surface="cp_broadleaf_sparse2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_conifer_common1
			{
				surface="cp_conifer_common1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_conifer_common2
			{
				surface="cp_conifer_common2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_conifer_moss1
			{
				surface="cp_conifer_moss1";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_conifer_moss2
			{
				surface="cp_conifer_moss2";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_en_forestcon
			{
				surface="en_forestcon";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_en_forestdec
			{
				surface="en_forestdec";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_forest_birch
			{
				surface="sakhal_forest_birch";
				soundSets[]={"geb_Elephant_Stand2restC_Forest_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_grass
			{
				surface="cp_grass";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_grass_tall
			{
				surface="cp_grass_tall";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_grass_green
			{
				surface="sakhal_grass_green";
				soundSets[]={"geb_Elephant_Stand2restC_Grass_SoundSet"};
			};
			class geb_ElephantStand2restC_en_deforested
			{
				surface="en_deforested";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_flowers1
			{
				surface="en_flowers1";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_flowers2
			{
				surface="en_flowers2";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_flowers3
			{
				surface="en_flowers3";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_grass1
			{
				surface="en_grass1";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_grass2
			{
				surface="en_grass2";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_en_stubble
			{
				surface="en_stubble";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_grass_dry_ext
			{
				surface="grass_dry_ext";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_grass_dry_int
			{
				surface="grass_dry_int";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_grass_brown
			{
				surface="sakhal_grass_brown";
				soundSets[]={"geb_Elephant_Stand2restC_GrassDry_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_gravel
			{
				surface="cp_gravel";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_en_stones
			{
				surface="en_stones";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_gravel_large_ext
			{
				surface="gravel_large_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_gravel_large_int
			{
				surface="gravel_large_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_gravel_small_ext
			{
				surface="gravel_small_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_gravel_small_int
			{
				surface="gravel_small_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_rubble_large_ext
			{
				surface="rubble_large_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_rubble_large_int
			{
				surface="rubble_large_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_rubble_small_ext
			{
				surface="rubble_small_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_rubble_small_int
			{
				surface="rubble_small_int";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_gravel
			{
				surface="sakhal_gravel";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_volcanic_red
			{
				surface="sakhal_volcanic_red";
				soundSets[]={"geb_Elephant_Stand2restC_Gravel_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_ice_lake
			{
				surface="sakhal_ice_lake";
				soundSets[]={"geb_Elephant_Stand2restC_Ice_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_ice_sea
			{
				surface="sakhal_ice_sea";
				soundSets[]={"geb_Elephant_Stand2restC_Ice_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_stairs_ext
			{
				surface="metal_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_stairs_int
			{
				surface="metal_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thick_ext
			{
				surface="metal_thick_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thick_int
			{
				surface="metal_thick_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thin_ext
			{
				surface="metal_thin_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thin_int
			{
				surface="metal_thin_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thin_mesh_ext
			{
				surface="metal_thin_mesh_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_metal_thin_mesh_int
			{
				surface="metal_thin_mesh_int";
				soundSets[]={"geb_Elephant_Stand2restC_Metal_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_destroyed_ext
			{
				surface="asphalt_destroyed_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_destroyed_int
			{
				surface="asphalt_destroyed_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_ext
			{
				surface="asphalt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_felt_ext
			{
				surface="asphalt_felt_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_felt_int
			{
				surface="asphalt_felt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_asphalt_int
			{
				surface="asphalt_int";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_en_tarmacold
			{
				surface="en_tarmacold";
				soundSets[]={"geb_Elephant_Stand2restC_Road_SoundSet"};
			};
			class geb_ElephantStand2restC_cp_rock
			{
				surface="cp_rock";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantStand2restC_stone_ext
			{
				surface="stone_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantStand2restC_stone_int
			{
				surface="stone_int";
				soundSets[]={"geb_Elephant_Stand2restC_Rock_SoundSet"};
			};
			class geb_ElephantStand2restC_sand_ext
			{
				surface="sand_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantStand2restC_sand_int
			{
				surface="sand_int";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_beach
			{
				surface="sakhal_beach";
				soundSets[]={"geb_Elephant_Stand2restC_Sand_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_snow
			{
				surface="sakhal_snow";
				soundSets[]={"geb_Elephant_Stand2restC_Snow_SoundSet"};
			};
			class geb_ElephantStand2restC_sakhal_snow_forest
			{
				surface="sakhal_snow_forest";
				soundSets[]={"geb_Elephant_Stand2restC_Snow_SoundSet"};
			};
			class geb_ElephantStand2restC_fresh_water_ext
			{
				surface="fresh_water_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantStand2restC_fresh_water_int
			{
				surface="fresh_water_int";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantStand2restC_still_water_ext
			{
				surface="still_water_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantStand2restC_still_water_int
			{
				surface="still_water_int";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantStand2restC_water
			{
				surface="water";
				soundSets[]={"geb_Elephant_Stand2restC_Water_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_parquet_ext
			{
				surface="wood_parquet_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_parquet_int
			{
				surface="wood_parquet_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_planks_ext
			{
				surface="wood_planks_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_planks_int
			{
				surface="wood_planks_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_planks_stairs_ext
			{
				surface="wood_planks_stairs_ext";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
			class geb_ElephantStand2restC_wood_planks_stairs_int
			{
				surface="wood_planks_stairs_int";
				soundSets[]={"geb_Elephant_Stand2restC_Wood_SoundSet"};
			};
		};
	};
};
