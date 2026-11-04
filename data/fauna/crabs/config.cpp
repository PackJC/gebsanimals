// The crabs' AI template and the pinch's damage; written by tools/crab/make_config.py. Their classes are in
// data/config.cpp. A root class can be defined only once per config file, so the crabs keep theirs here.
class CfgPatches
{
	class gebsanimals_ai_crabs
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_AI",
			"DZ_data_aiconfigs_bliss",
			"DZ_Animals",
			"DZ_Weapons_Melee"
		};
	};
};
class CfgAmmo
{
	class MeleeWolf;
	// the pinch's hit on the foot (geb_Crab.c): small, no bleeding; the script takes the 5 health itself
	class geb_CrabPinch: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=1;
			class Health
			{
				damage=5;
				armorDamage=1;
			};
			class Blood
			{
				damage=0;
			};
			class Shock
			{
				damage=8;
			};
		};
	};
};
class CfgAIBehaviours
{
	class geb_AmbientLife_Crab
	{
		HeadLookBoneName="pin_lookat";
		teamName="AmbientLife";
		class PathAgent
		{
			radius=0.30000001;
			height=0.25;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength=12;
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
					idle1Weight=50;
					idle2Weight=0;
					idle3Weight=25;
					walkingDurationMin=6;
					walkingDurationMax=20;
					idle1DurationMin=10;
					idle1DurationMax=40;
					idle2DurationMin=5;
					idle2DurationMax=20;
					idle3DurationMin=5;
					idle3DurationMax=15;
					class WalkingMovement
					{
						maxSpeed=0.25;
						minSpeed=0.1;
						acceleration=5;
						maxAngleSpeed=60;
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
						maxSpeed=1.2;
						minSpeed=0.60000002;
						acceleration=3;
						maxAngleSpeed=180;
						slowRadius=1;
						stopRadius=1.5;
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
								"geb_Crab_Hiss_SoundSet"
							};
						};
						probability=0.30000001;
						RepeatTimeMin=4;
						RepeatTimeMax=9;
						RepeatEnabled="true";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=6;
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
			rangeMin=2;
			rangeMax=12;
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
