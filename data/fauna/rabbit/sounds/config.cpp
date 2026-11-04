class CfgPatches
{
	class gebsanimals_sounds_rabbit
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data"
		};
	};
};
class CfgSoundSets
{
	class rabbit_Calm_soundset
	{
		soundShaders[]=
		{
			"rabbit_Calm"
		};
		sound3DProcessingType="infected3DProcessingType";
		volumeCurve="infectedAttenuationCurve";
		spatial=1;
		doppler=0;
		loop=0;
	};

	class rabbit_Attack_soundset
	{
		soundShaders[] =
		{
			"rabbit_Attack"
		};
		sound3DProcessingType = "infected3DProcessingType";
		volumeCurve = "infectedAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
	class rabbit_Agr_soundset
	{
		soundShaders[] =
		{
			"rabbit_Agr"
		};
		sound3DProcessingType = "infected3DProcessingType";
		volumeCurve = "infectedAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
	class rabbit_Soundset
	{
		soundShaders[] =
		{
			"rabbit_Run"
		};
		sound3DProcessingType = "infected3DProcessingType";
		volumeCurve = "infectedAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
	class rabbit_Onhit_soundset
	{
		soundShaders[] =
		{
			"rabbit_OnHit"
		};
		sound3DProcessingType = "infected3DProcessingType";
		volumeCurve = "infectedAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
};

class CfgSoundShaders
{
	class rabbit_Attack
	{
		samples[]=
		{
			
			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_01",
				0.80000001
			}
		};
		volume=0.30000001;
		range=44;
	};
	class rabbit_Onhit
	{
		samples[]=
		{
			
			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_01",
				0.80000001
			},
			
			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_02",
				0.80000001
			},
			
			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_03",
				0.80000001
			},
			
			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_01",
				0.80000001
			}
		};
		volume=0.2;
		range=44;
	};


	class rabbit_Agr
	{
		samples[] =
		{

			{
				"DZ\sounds\ai\animals\brown_hare\pain\brown_hare_pain_01",
				0.80000001
			}
		};
		volume = 1.4400001;
		range = 120;
	};
	class rabbit_Calm
	{
		samples[] =
		{

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_01",
				0.80000001
			}
		};
		volume = 0.40000001;
		range = 65;
	};
	class rabbit_Run
	{
		samples[] =
		{

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_01",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_02",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_03",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_04",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_05",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_06",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_07",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_08",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_09",
				0.80000001
			},

			{
				"DZ\sounds\ai\animals\brown_hare\idle\brown_hare_idle_10",
				0.80000001
			}
		};
		volume = 0.1;
		range = 33;
	};
};
