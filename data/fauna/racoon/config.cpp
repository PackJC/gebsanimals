// The raccoon's AI template; written by tools/raccoon/make_config.py. Its animal class (geb_Racoon) is in
// data/config.cpp. Root classes like this can be defined only once per config file, so each animal keeps its own
// here (merged with vanilla's at load).
class CfgPatches
{
	class gebsanimals_ai_raccoon
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_AI",
			"DZ_Animals"
		};
	};
};
class CfgAIBehaviours
{
	class geb_Raccoon
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.22;
			height=0.38;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=20;
			agentPathUpdateDelta=2;
			agentPathMinLength=2.5;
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
					idle1Weight=10;
					idle2Weight=8;
					idle3Weight=8;
					walkingDurationMin=10;
					walkingDurationMax=30;
					idle1DurationMin=4;
					idle1DurationMax=8;
					idle2DurationMin=4;
					idle2DurationMax=8;
					idle3DurationMin=2;
					idle3DurationMax=6;
					class WalkingMovement
					{
						maxSpeed=0.14;
						minSpeed=0.1;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0.5;
						stopRadius=2;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight=55;
					sniffWeight=45;
					sniffDuration=6;
					lookDuration=4;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=6;
						minSpeed=2.25;
						acceleration=7;
						maxAngleSpeed=180;
						slowRadius=0.2;
						goalRadius=8;
						goalSpeed=6;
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
								"geb_Racoon_Flee_SoundSet"
							};
						};
						probability=0.25;
						RepeatTimeMin=3;
						RepeatTimeMax=6;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=0;
				noiseToAlertMultiplier=18;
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
					maxAlertValue=50;
				};
				class Alerted
				{
					dropSpeed=6;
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
			visionRangeMin=10;
			visionRangeMax=25;
			visionNightMinMult=1;
			visionNightMaxMult=0.5;
		};
	};
};
