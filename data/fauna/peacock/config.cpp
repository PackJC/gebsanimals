// The peacock's AI template; written by tools/peacock/make_config.py. Its animal class is in data/config.cpp.
// A root class can be defined only once per config file, so the peacock keeps its own here (merged at load).
class CfgPatches
{
	class gebsanimals_ai_peacock
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_AI",
			"DZ_AI_Bliss",
			"DZ_data_aiconfigs_bliss",
			"DZ_Animals"
		};
	};
};
class CfgAIBehaviours
{
	class geb_AmbientLife_Peacock
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.34999999;
			height=1;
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
					idle3Weight=15;
					walkingDurationMin=8;
					walkingDurationMax=25;
					idle1DurationMin=10;
					idle1DurationMax=40;
					idle2DurationMin=5;
					idle2DurationMax=20;
					idle3DurationMin=3;
					idle3DurationMax=8;
					class WalkingMovement
					{
						maxSpeed=0.34999999;
						minSpeed=0.28;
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
						maxSpeed=4.4000001;
						minSpeed=3;
						acceleration=6;
						maxAngleSpeed=200;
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
								"geb_Peacock_Alarm_SoundSet"
							};
						};
						probability=0.30000001;
						RepeatTimeMin=4;
						RepeatTimeMax=8;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=12;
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
			rangeMin=4;
			rangeMax=25;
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
			visionRangeMin=10;
			visionRangeMax=35;
			visionNightMinMult=1;
			visionNightMaxMult=0.5;
		};
	};
};
