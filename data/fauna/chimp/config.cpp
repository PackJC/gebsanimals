// The chimpanzee's AI template, group template and damages; written by tools/chimp/make_config.py. Its animal
// class is in data/config.cpp. Root classes like these can be defined only once per config file, so each animal
// keeps its own here (merged with vanilla's at load).
class CfgPatches
{
	class gebsanimals_ai_chimp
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
			"DZ_Animals_Bliss",
			"DZ_Weapons_Melee"
		};
	};
};
class CfgAIBehaviours
{
	class geb_Chimp
	{
		HeadLookBoneName="pin_lookat";
		teamName="Predator";
		defaultGroupTemplateName="geb_ChimpGroupBeh";
		class PathAgent
		{
			radius=0.22;
			height=1.0;
		};
		class BehaviourHLBear
		{
			instantAlertRangeMin=10;
			instantAlertRangeMax=35;
			instantAlertStrength=10;
			enragedReachDistanceMax=5;
			enragedReachDistanceMin=2;
			predictReachFollowingMaxDistance=10;
			predictReachFollowingTime=0.5;
			annoyanceDistance=25;
			annoyanceTimerMin=6;
			annoyanceTimerMax=10;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction="Resting";
				};
			};
			class SlotCalmResting
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=5;
					grazeWalkingWeight=5;
					restWeight=30;
					travelWeight=0;
					grazeOnSpotDurationMin=20;
					grazeOnSpotDurationMax=60;
					grazeWalkingDurationMin=20;
					grazeWalkingDurationMax=60;
					restingDurationMin=60;
					restingDurationMax=180;
					travelingDurationMin=0;
					travelingDurationMax=0;
					safetyDurationMin=15;
					safetyDurationMax=20;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=2.5999999;
					safetyLookAngleChangeInterval=7;
					class GrazeMovement
					{
						maxSpeed=0.23999999;
						minSpeed=0.23999999;
						acceleration=5;
						maxAngleSpeed=5;
						slowRadius=0;
						stopRadius=2;
					};
					class TravelingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
					class CatchUpMovement
					{
						maxSpeed=3.5;
						minSpeed=0.55000001;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=5;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
				};
			};
			class SlotCalmGrazing
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=8;
					travelWeight=0;
					grazeOnSpotDurationMin=20;
					grazeOnSpotDurationMax=40;
					grazeWalkingDurationMin=10;
					grazeWalkingDurationMax=15;
					restingDurationMin=60;
					restingDurationMax=180;
					travelingDurationMin=0;
					travelingDurationMax=0;
					safetyDurationMin=15;
					safetyDurationMax=25;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=2.5999999;
					safetyLookAngleChangeInterval=7;
					class GrazeMovement
					{
						maxSpeed=0.23999999;
						minSpeed=0.23999999;
						acceleration=5;
						maxAngleSpeed=5;
						slowRadius=0;
						stopRadius=2;
					};
					class TravelingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
					class CatchUpMovement
					{
						maxSpeed=3.5;
						minSpeed=0.55000001;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=5;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
				};
			};
			class SlotCalmTravelling
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=10;
					grazeWalkingWeight=10;
					restWeight=0;
					travelWeight=20;
					grazeOnSpotDurationMin=20;
					grazeOnSpotDurationMax=30;
					grazeWalkingDurationMin=10;
					grazeWalkingDurationMax=15;
					restingDurationMin=0;
					restingDurationMax=0;
					travelingDurationMin=30;
					travelingDurationMax=50;
					safetyDurationMin=15;
					safetyDurationMax=25;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=2.5999999;
					safetyLookAngleChangeInterval=7;
					class GrazeMovement
					{
						maxSpeed=0.23999999;
						minSpeed=0.23999999;
						acceleration=5;
						maxAngleSpeed=5;
						slowRadius=0;
						stopRadius=2;
					};
					class TravelingMovement
					{
						maxSpeed=1.4;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
					class CatchUpMovement
					{
						maxSpeed=3.5;
						minSpeed=0.55000001;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=5;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
				};
			};
			class SlotDrinking
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=10;
					grazeWalkingWeight=10;
					restWeight=0;
					travelWeight=10;
					drinkingWeight=0;
					grazeOnSpotDurationMin=100;
					grazeOnSpotDurationMax=100;
					grazeWalkingDurationMin=100;
					grazeWalkingDurationMax=100;
					restingDurationMin=200;
					restingDurationMax=200;
					travelingDurationMin=0;
					travelingDurationMax=0;
					drinkingDurationMin=150;
					drinkingDurationMax=150;
					safetyDurationMin=15;
					safetyDurationMax=20;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=2.5999999;
					safetyLookAngleChangeInterval=7;
					class DrinkingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=0;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.81;
					};
					class GrazeMovement
					{
						maxSpeed=0.23999999;
						minSpeed=0.23999999;
						acceleration=5;
						maxAngleSpeed=5;
						slowRadius=0;
						stopRadius=2;
					};
					class TravelingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
					class CatchUpMovement
					{
						maxSpeed=3.5;
						minSpeed=0.55000001;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=5;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourSpecificThreat
				{
					walkAwayWeight=10;
					walkToWeight=0;
					stayLookAtWeight=20;
					stayWeight=0;
					walkAwaySpreadAngle=3.5;
					walkAwayInitialAngle=3.5;
					walkToSpreadAngle=1.5;
					walkToInitialAngle=2;
					walkAwayDurationMin=12;
					walkAwayDurationMax=18;
					walkToDurationMin=4;
					walkToDurationMax=8;
					stayLookAtDurationMin=10;
					stayLookAtDurationMax=15;
					stayDurationMin=5;
					stayDurationMax=15;
					pathLength=10;
					class WalkingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.55000001;
					};
				};
			};
			class SlotSpecificThreat
			{
				class BehaviourSpecificThreat
				{
					walkAwayWeight=15;
					walkToWeight=6;
					stayLookAtWeight=20;
					stayWeight=0;
					walkAwaySpreadAngle=3.5;
					walkAwayInitialAngle=3.5;
					walkToSpreadAngle=1.5;
					walkToInitialAngle=2;
					walkAwayDurationMin=12;
					walkAwayDurationMax=18;
					walkToDurationMin=10;
					walkToDurationMax=15;
					stayLookAtDurationMin=10;
					stayLookAtDurationMax=15;
					stayDurationMin=5;
					stayDurationMax=15;
					pathLength=10;
					class WalkingMovement
					{
						maxSpeed=1;
						minSpeed=0.55000001;
						acceleration=0.1;
						maxAngleSpeed=10;
						slowRadius=3;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
						useStartAnimation="true";
						startAnimationMaxSpeed=0.56;
					};
				};
			};
			class SlotIntimidate
			{
				class BehaviourInfectedPackEnraged
				{
					class Movement
					{
						maxSpeed=9;
						minSpeed=0.55000001;
						acceleration=4;
						maxAngleSpeed=120;
						slowRadius=1.5;
						stopRadius=0.80000001;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
					class MovementApproaching
					{
						maxSpeed=6;
						minSpeed=0.55000001;
						optimalSpeed=0.60000002;
						acceleration=1.5;
						maxAngleSpeed=40;
						slowRadius=1;
						stopRadius=0.2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
					class MovementReach
					{
						maxSpeed=9;
						minSpeed=0.55000001;
						acceleration=4;
						maxAngleSpeed=120;
						slowRadius=5;
						stopRadius=0.5;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
				};
			};
			class SlotEnraged
			{
				class BehaviourInfectedPackEnraged
				{
					class Movement
					{
						maxSpeed=9;
						minSpeed=0.55000001;
						acceleration=4;
						maxAngleSpeed=120;
						slowRadius=1.5;
						stopRadius=0.80000001;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
					class MovementApproaching
					{
						maxSpeed=6;
						minSpeed=0.55000001;
						acceleration=1.5;
						maxAngleSpeed=40;
						slowRadius=1;
						stopRadius=0.2;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
					class MovementReach
					{
						maxSpeed=9;
						minSpeed=0.55000001;
						acceleration=4;
						maxAngleSpeed=120;
						slowRadius=5;
						stopRadius=0.5;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="DeerOnRun";
					};
				};
			};
			class SlotScared
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed=6;
						optimalSpeed=4;
						minSpeed=0.55000001;
						maxSpeedRange=30;
						optimalSpeedRange=20;
						acceleration=5;
						maxAngleSpeed=60;
						slowRadius=4;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
						useStartAnimation="true";
						pathFilter="DeerOnRun";
						startAnimationMaxSpeed=0.61000001;
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=6;
				noiseToAlertMultiplier=1.2;
				noiseShotToAlertMultiplier=0.5;
				damageToAlertMultiplier=1000000;
				class Calm
				{
					dropSpeed=9;
					dropDelay=1;
					maxAlertValue=25;
				};
				class NonSpecificThreat
				{
					dropSpeed=9;
					dropDelay=25;
					maxAlertValue=50;
				};
				class SpecificThreat
				{
					dropSpeed=5;
					dropDelay=15;
					maxAlertValue=75;
				};
				class Alerted
				{
					dropSpeed=5;
					dropDelay=5;
					maxAlertValue=200;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin=20;
			rangeMax=110;
			rangeShotMin=100;
			rangeShotMax=300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame=0.80000001;
				Zombies=1;
				Player=1;
			};
		};
		class TargetSystemDZBase
		{
			class VisionTeamMultipliers
			{
				BigGame=1;
				Zombies=1;
				Player=1;
				Predator=1;
			};
			visionManSizeStand=1;
			visionManSizeCrouch=0.80000001;
			visionManSizeProne=0.5;
			visionAngularSpeedMin=0.1;
			visionAngularSpeedMax=0.5;
			visionAngularSpeedMaxMult=1.5;
			visionRangeMin=20;
			visionRangeMax=70;
			visionFov=2;
			visionPeripheralRangeMin=1;
			visionPeripheralRangeMax=30;
			visionPeripheralFov=3.2;
			visionNightMinMult=1;
			visionNightMaxMult=0.75;
			visionRainMinMult=1;
			visionRainMaxMult=0.89999998;
			visionFogMinMult=1;
			visionFogMaxMult=0.69999999;
		};
	};
};
class GroupBehaviourTemplates
{
	class geb_ChimpGroupBeh
	{
		type="Bear";
		agentPathLength=20;
		simpleLodGroupSpeed=1;
		singleAgentSafeKeeperDelayMin=30;
		singleAgentSafeKeeperDelayMax=50;
		safeKeeperIntervalMin=30;
		safeKeeperIntervalMax=50;
		class LifeCycleDayTime
		{
			class Activity1
			{
				endTimeMin=8;
				endTimeMax=9;
				zoneType="Graze";
			};
			class Activity2
			{
				endTimeMin=10;
				endTimeMax=11;
				zoneType="Graze";
			};
			class Activity3
			{
				endTimeMin=13;
				endTimeMax=14;
				zoneType="Graze";
			};
			class Activity4
			{
				endTimeMin=17;
				endTimeMax=18;
				zoneType="Graze";
			};
			class Activity5
			{
				endTimeMin=20;
				endTimeMax=21;
				zoneType="Graze";
			};
		};
	};
};
class CfgAmmo
{
	class MeleeWolf;
	class geb_MeleeChimpHand: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=0.25;
			class Health
			{
				damage=8;
			};
			class Blood
			{
				damage=30;
			};
			class Shock
			{
				damage=12;
			};
		};
	};
	class geb_MeleeChimpBite: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=1;
			class Health
			{
				damage=12;
			};
			class Blood
			{
				damage=80;
			};
			class Shock
			{
				damage=8;
			};
		};
	};
};
class CfgDamages
{
	class geb_ChimpBiteDamage
	{
		bone="Jaw";
		ammo="geb_MeleeChimpBite";
		radius=0.5;
		duration=0.2;
	};
	class geb_ChimpLeftHandDamage
	{
		bone="LHand";
		ammo="geb_MeleeChimpHand";
		radius=0.6;
		duration=0.2;
	};
	class geb_ChimpRightHandDamage
	{
		bone="RHand";
		ammo="geb_MeleeChimpHand";
		radius=0.6;
		duration=0.2;
	};
	class geb_ChimpBiteDamageIntimidate: geb_ChimpBiteDamage
	{
	};
	class geb_ChimpLeftHandDamageIntimidate: geb_ChimpLeftHandDamage
	{
	};
	class geb_ChimpRightHandDamageIntimidate: geb_ChimpRightHandDamage
	{
	};
};
