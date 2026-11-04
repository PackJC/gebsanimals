// The turkeys' AI templates; written by tools/turkey/make_config.py. Their animal classes are in data/config.cpp.
// A root class can be defined only once per config file, so the turkeys keep theirs here (merged at load).
class CfgPatches
{
	class gebsanimals_ai_turkey
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_AI",
			"DZ_data_aiconfigs_bliss",
			"DZ_Animals"
		};
	};
};
class CfgAIBehaviours
{
	class geb_AmbientLife_Turkey
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.30000001;
			height=0.9;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=30;
			agentPathUpdateDelta=2;
			agentPathMinLength=2.5;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction="Idle1";
				};
			};
			class SlotCalm
			{
				class BehaviourAmbientLifeCalm
				{
					walkWeight=30;
					idle1Weight=50;
					idle2Weight=0;
					idle3Weight=20;
					walkingDurationMin=8;
					walkingDurationMax=25;
					idle1DurationMin=10;
					idle1DurationMax=40;
					idle2DurationMin=5;
					idle2DurationMax=20;
					idle3DurationMin=4;
					idle3DurationMax=12;
					class WalkingMovement
					{
						maxSpeed=0.30000001;
						minSpeed=0.25;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight=30;
					sniffWeight=0;
					sniffDuration=0.5;
					lookDuration=8;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=6.5;
						minSpeed=5;
						acceleration=8;
						maxAngleSpeed=220;
						slowRadius=2;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="ChickenOnRun";
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_Turkey_Putt_SoundSet"
							};
						};
						probability=0.5;
						RepeatTimeMin=3;
						RepeatTimeMax=7;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=14;
				noiseToAlertMultiplier=2;
				damageToAlertMultiplier=1000000;
				class Calm
				{
					dropSpeed=6;
					dropDelay=3;
					maxAlertValue=20;
				};
				class NonSpecificThreat
				{
					dropSpeed=6;
					dropDelay=3;
					maxAlertValue=40;
				};
				class Alerted
				{
					dropSpeed=10;
					dropDelay=4;
					maxAlertValue=100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin=5;
			rangeMax=30;
			rangeShotMin=100;
			rangeShotMax=300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame=0.80000001;
				Zombies=1;
				Player=1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand=1.5;
			visionManSizeCrouch=0.80000001;
			visionManSizeProne=0.44999999;
			visionRangeMin=15;
			visionRangeMax=45;
			visionNightMinMult=1;
			visionNightMaxMult=0.5;
		};
	};
	class geb_AmbientLife_TurkeyHen
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.30000001;
			height=0.75;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=30;
			agentPathUpdateDelta=2;
			agentPathMinLength=2.5;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction="Idle1";
				};
			};
			class SlotCalm
			{
				class BehaviourAmbientLifeCalm
				{
					walkWeight=30;
					idle1Weight=50;
					idle2Weight=0;
					idle3Weight=20;
					walkingDurationMin=8;
					walkingDurationMax=25;
					idle1DurationMin=10;
					idle1DurationMax=40;
					idle2DurationMin=5;
					idle2DurationMax=20;
					idle3DurationMin=4;
					idle3DurationMax=12;
					class WalkingMovement
					{
						maxSpeed=0.30000001;
						minSpeed=0.25;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight=30;
					sniffWeight=0;
					sniffDuration=0.5;
					lookDuration=8;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=6.5;
						minSpeed=5;
						acceleration=8;
						maxAngleSpeed=220;
						slowRadius=2;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="ChickenOnRun";
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_Turkey_Putt_SoundSet"
							};
						};
						probability=0.5;
						RepeatTimeMin=3;
						RepeatTimeMax=7;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=14;
				noiseToAlertMultiplier=2;
				damageToAlertMultiplier=1000000;
				class Calm
				{
					dropSpeed=6;
					dropDelay=3;
					maxAlertValue=20;
				};
				class NonSpecificThreat
				{
					dropSpeed=6;
					dropDelay=3;
					maxAlertValue=40;
				};
				class Alerted
				{
					dropSpeed=10;
					dropDelay=4;
					maxAlertValue=100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin=5;
			rangeMax=30;
			rangeShotMin=100;
			rangeShotMax=300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame=0.80000001;
				Zombies=1;
				Player=1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand=1.5;
			visionManSizeCrouch=0.80000001;
			visionManSizeProne=0.44999999;
			visionRangeMin=15;
			visionRangeMax=45;
			visionNightMinMult=1;
			visionNightMaxMult=0.5;
		};
	};
};
