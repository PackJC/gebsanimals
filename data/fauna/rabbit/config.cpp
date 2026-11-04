// The cottontail's AI template; written by tools/rabbit/make_ai.py. Its animal class is in data/config.cpp. A root
// class can be defined only once per config file, so each animal keeps its own here (merged at load).
class CfgPatches
{
	class gebsanimals_ai_rabbit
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
	class geb_AmbientLife_Rabbit
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.30000001;
			height=0.30000001;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=8;
			agentPathUpdateDelta=2;
			agentPathMinLength=1;
			agentChanceForAggressiveTurns="true";
			instantAlertEnabled="true";
			instantAlertRangeMin=3;
			instantAlertRangeMax=5;
			instantAlertStrength=100;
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
					walkWeight=35;
					idle1Weight=20;
					idle2Weight=20;
					idle3Weight=15;
					walkingDurationMin=5;
					walkingDurationMax=20;
					idle1DurationMin=5;
					idle1DurationMax=15;
					idle2DurationMin=5;
					idle2DurationMax=15;
					idle3DurationMin=2;
					idle3DurationMax=15;
					class WalkingMovement
					{
						maxSpeed=1.8;
						minSpeed=1.5;
						acceleration=1.5;
						maxAngleSpeed=45;
						slowRadius=0.5;
						goalRadius=2;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight=80;
					sniffWeight=20;
					lookDuration=4;
					sniffDuration=2;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=5;
						minSpeed=3;
						acceleration=5;
						maxAngleSpeed=180;
						slowRadius=0.2;
						goalRadius=8;
						goalSpeed=5;
						useStartAnimation="true";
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
								"BrownHarePain_SoundSet"
							};
						};
						probability=0.03;
						RepeatTimeMin=8;
						RepeatTimeMax=15;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=0;
				noiseToAlertMultiplier=10;
				damageToAlertMultiplier=1000000;
				class Calm
				{
					dropSpeed=8;
					dropDelay=2;
					maxAlertValue=20;
				};
				class NonSpecificThreat
				{
					dropSpeed=8;
					dropDelay=3;
					maxAlertValue=55;
				};
				class Alerted
				{
					dropSpeed=8;
					dropDelay=2;
					maxAlertValue=100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin=3;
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
			visionManSizeStand=1;
			visionManSizeCrouch=1;
			visionManSizeProne=1;
			visionRangeMin=7;
			visionRangeMax=25;
			visionNightMinMult=1;
			visionNightMaxMult=0.80000001;
		};
	};
};
