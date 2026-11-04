// The mallard's AI template; written by tools/duck/make_config.py. Its animal classes are in data/config.cpp. A
// root class can be defined only once per config file, so each animal keeps its own here (merged at load).
class CfgPatches
{
	class gebsanimals_ai_mallard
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
	class geb_AmbientLife_Mallard
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.30000001;
			height=0.5;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=20;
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
					walkWeight=25;
					idle1Weight=25;
					idle2Weight=0;
					idle3Weight=25;
					walkingDurationMin=5;
					walkingDurationMax=20;
					idle1DurationMin=5;
					idle1DurationMax=20;
					idle2DurationMin=5;
					idle2DurationMax=20;
					idle3DurationMin=5;
					idle3DurationMax=20;
					class WalkingMovement
					{
						maxSpeed=0.14;
						minSpeed=0.1;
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
					lookDuration=6;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=2.2;
						minSpeed=1;
						acceleration=5;
						maxAngleSpeed=180;
						slowRadius=1;
						stopRadius=2;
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
								"geb_Mallard_Alarm_SoundSet"
							};
						};
						probability=0.3;
						RepeatTimeMin=4;
						RepeatTimeMax=8;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=10;
				noiseToAlertMultiplier=1.5;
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
			rangeMin=2;
			rangeMax=15;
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
			visionRangeMin=2;
			visionRangeMax=10;
			visionNightMinMult=1;
			visionNightMaxMult=0.5;
		};
	};
};
