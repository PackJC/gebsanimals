// The giant spider's own AI, its day, its bites, ammo and props; written by tools/spider/make_config.py
// (why: its header and tools/spider/README.md). The animal and its meat are in data/config.cpp.
class CfgPatches
{
	class gebsanimals_ai_spider
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_AI",
			"DZ_data_aiconfigs",
			"DZ_Animals",
			"DZ_Weapons_Melee",
			"DZ_Gear_Crafting",
			"DZ_Gear_Consumables"
		};
	};
};
class CfgAmmo
{
	class MeleeWolf;
	// the bite (CfgDamages below): heavier than a wolf's, a bleeding wound; the venom it carries is the script's
	class geb_SpiderBite: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=0.8;
			class Health
			{
				damage=22;
				armorDamage=1.4;
			};
			class Blood
			{
				damage=160;
			};
			class Shock
			{
				damage=18;
			};
		};
	};
	// the venom's sting where the spit lands (geb_GiantSpider.c): the flinch and a little shock, no bleeding; the
	// script takes the health and adds the poison
	class geb_SpiderVenomHit: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=1;
			class Health
			{
				damage=0;
				armorDamage=0.5;
			};
			class Blood
			{
				damage=0;
			};
			class Shock
			{
				damage=15;
			};
		};
	};
	// the silk shot's hit: only the flinch (the script knocks the player out and binds them)
	class geb_SpiderWebHit: MeleeWolf
	{
		class DamageApplied
		{
			type="Melee";
			bleedThreshold=1;
			class Health
			{
				damage=0;
				armorDamage=0;
			};
			class Blood
			{
				damage=0;
			};
			class Shock
			{
				damage=0;
			};
		};
	};
};
class CfgAIBehaviours
{
	class geb_GiantSpider
	{
		HeadLookBoneName="pin_lookat";
		teamName="Predator";
		defaultGroupTemplateName="geb_GiantSpiderGroupBeh";
		class PathAgent
		{
			radius=0.45;
			height=0.9;
			lengthRadius=0.8;
		};
		class BehaviourHLPredator
		{
			instantAlertRangeMin=0;
			instantAlertRangeMax=0;
			instantAlertStrength=0;
			proximityAttackRange=2.8;
			attackCooldown=3;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction="Resting";
				};
			};
			class SlotCalmGrazing
			{
				class BehaviourCalm
				{
					travelingMode="true";
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=0;
					travelWeight=0;
					grazeOnSpotDurationMin=5;
					grazeOnSpotDurationMax=10;
					grazeWalkingDurationMin=500;
					grazeWalkingDurationMax=500;
					restingDurationMin=5;
					restingDurationMax=10;
					travelingDurationMin=15;
					travelingDurationMax=30;
					grazeWalkingSpeed=0.2;
					travelingWalkingSpeed=1.4;
					safetyDurationMin=10;
					safetyDurationMax=10;
					safetyLookAngleMin=0.30000001;
					safetyLookAngleMax=0.69999999;
					safetyLookAngleChangeInterval=3;
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
					};
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
					class CatchUpMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
				};
			};
			class SlotSiege
			{
				class BehaviourSiege
				{
					class SoundsEntering
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Hiss_SoundSet"
							};
						};
						probability=0.8;
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Hiss_SoundSet"
							};
						};
						class Sound2
						{
							sounds[]=
							{
								"geb_GiantSpider_Rattle_SoundSet"
							};
						};
						class Sound3
						{
							sounds[]=
							{
								"geb_GiantSpider_Chitter_SoundSet"
							};
						};
						probability=0.5;
						RepeatTimeMin=5;
						RepeatTimeMax=12;
						RepeatEnabled="true";
					};
					innerRadius=7;
					innerRadiusMin=4.5;
					innerRadiusMax=10;
					outerRadius=16;
					directionChangeTimeMin=7;
					directionChangeTimeMax=25;
					PlayerFOV=1.4;
					preferPlayerFOVCooldown=1;
					attackDistance=3.5;
					class InnerCircleMovement
					{
						maxSpeed=2.5;
						optimalSpeed=2.5;
						optimalSpeedRange=1;
						minSpeed=1;
						acceleration=7;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=2;
						maxSpeedRange=2;
						pathFilter="WolfOnHunt";
						startAnimationMaxSpeed=0.54000002;
					};
					class Movement
					{
						maxSpeed=4;
						optimalSpeed=4;
						optimalSpeedRange=15;
						minSpeed=1;
						acceleration=10;
						maxAngleSpeed=180;
						slowRadius=0;
						stopRadius=2;
						maxSpeedRange=20;
						pathFilter="WolfOnOuterCircle";
						startAnimationMaxSpeed=0.54000002;
					};
					class AttackMovement
					{
						maxSpeed=8;
						optimalSpeed=8;
						optimalSpeedRange=6;
						minSpeed=0.80000001;
						acceleration=10;
						maxAngleSpeed=180;
						slowRadius=2;
						stopRadius=3;
						maxSpeedRange=30;
						pathFilter="WolfOnHunt";
					};
				};
			};
			class SlotEating
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=0;
					travelWeight=20;
					eatingWeight=20;
					grazeOnSpotDurationMin=5;
					grazeOnSpotDurationMax=10;
					grazeWalkingDurationMin=10;
					grazeWalkingDurationMax=15;
					restingDurationMin=15;
					restingDurationMax=25;
					travelingDurationMin=15;
					travelingDurationMax=30;
					eatingDurationMin=15;
					eatingDurationMax=25;
					safetyDurationMin=10;
					safetyDurationMax=20;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=1.5;
					safetyLookAngleChangeInterval=7;
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
					};
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
					class CatchUpMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
				};
			};
			class SlotHunting
			{
				class BehaviourHunt
				{
					attackRange=2.8;
					followingRadius=15;
					followingRadiusReqroupCooldownMin=5;
					followingRadiusReqroupCooldownMax=15;
					followingRadiusRegroupMinSpeed=1.5;
					predictFollowingMinDistance=10;
					minDistanceToTargetRatio=0.30000001;
					class SoundsEntering
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Rattle_SoundSet"
							};
						};
						probability=0.3;
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Chitter_SoundSet"
							};
						};
						class Sound2
						{
							sounds[]=
							{
								"geb_GiantSpider_Click_SoundSet"
							};
						};
						probability=0.25;
						RepeatTimeMin=8;
						RepeatTimeMax=18;
						RepeatEnabled="true";
					};
					class Movement
					{
						maxSpeed=1.6;
						optimalSpeed=0.8;
						minSpeed=0.8;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						maxSpeedRange=40;
						optimalSpeedRange=20;
						pathFilter="WolfOnHunt";
					};
					class MovementAttack
					{
						maxSpeed=8;
						optimalSpeed=8;
						minSpeed=4;
						acceleration=14;
						maxAngleSpeed=360;
						slowRadius=0;
						stopRadius=0;
						maxSpeedRange=3;
						optimalSpeedRange=1;
						pathFilter="WolfOnHunt";
					};
				};
			};
			class SlotCalmResting
			{
				class BehaviourCalm
				{
					travelingMode="true";
					grazeOnSpotWeight=50;
					grazeWalkingWeight=50;
					restWeight=50;
					travelWeight=0;
					grazeOnSpotDurationMin=5;
					grazeOnSpotDurationMax=10;
					grazeWalkingDurationMin=15;
					grazeWalkingDurationMax=25;
					restingDurationMin=25;
					restingDurationMax=35;
					travelingDurationMin=15;
					travelingDurationMax=30;
					safetyDurationMin=10;
					safetyDurationMax=10;
					safetyLookAngleMin=0.1;
					safetyLookAngleMax=1.5;
					safetyLookAngleChangeInterval=7;
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
					};
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
					class CatchUpMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
				};
			};
			class SlotCalmTravelling
			{
				class BehaviourCalm
				{
					travelingMode="true";
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=0;
					travelWeight=50;
					grazeOnSpotDurationMin=10;
					grazeOnSpotDurationMax=20;
					grazeWalkingDurationMin=25;
					grazeWalkingDurationMax=35;
					restingDurationMin=5;
					restingDurationMax=10;
					travelingDurationMin=10;
					travelingDurationMax=50;
					safetyDurationMin=10;
					safetyDurationMax=10;
					safetyLookAngleMin=0.30000001;
					safetyLookAngleMax=0.69999999;
					safetyLookAngleChangeInterval=3;
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=4;
						stopRadius=2;
						slowToTurn="true";
						smoothAcceleration="true";
					};
					class CatchUpMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
						slowToTurn="true";
						smoothAcceleration="true";
					};
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=2;
						stopRadius=1;
						pathFilter="WolfOnHunt";
					};
				};
			};
			class SlotAttracted
			{
				class BehaviourCalm
				{
					class SoundsEntering
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Click_SoundSet"
							};
						};
						probability=0.3;
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Click_SoundSet"
							};
						};
						class Sound2
						{
							sounds[]=
							{
								"geb_GiantSpider_Chitter_SoundSet"
							};
						};
						probability=0.2;
						RepeatTimeMin=25;
						RepeatTimeMax=70;
						RepeatEnabled="true";
					};
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=0;
					travelWeight=50;
					grazeOnSpotDurationMin=5;
					grazeOnSpotDurationMax=10;
					grazeWalkingDurationMin=5;
					grazeWalkingDurationMax=10;
					restingDurationMin=5;
					restingDurationMax=10;
					travelingDurationMin=50;
					travelingDurationMax=100;
					grazeWalkingSpeed=0.54400003;
					travelingWalkingSpeed=1.4;
					safetyDurationMin=10;
					safetyDurationMax=10;
					safetyLookAngleMin=0.30000001;
					safetyLookAngleMax=0.69999999;
					safetyLookAngleChangeInterval=3;
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=5;
						stopRadius=3;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="WolfOnHunt";
					};
					class CatchUpMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
						slowToTurn="true";
						smoothAcceleration="true";
						pathFilter="WolfOnHunt";
					};
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
					};
				};
			};
			class SlotFireplace
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight=20;
					grazeWalkingWeight=20;
					restWeight=20;
					travelWeight=0;
					grazeOnSpotDurationMin=50;
					grazeOnSpotDurationMax=100;
					grazeWalkingDurationMin=50;
					grazeWalkingDurationMax=100;
					restingDurationMin=50;
					restingDurationMax=150;
					travelingDurationMin=0;
					travelingDurationMax=0;
					grazeWalkingSpeed=0.2;
					travelingWalkingSpeed=1.4;
					safetyIntervalMin=30;
					safetyIntervalMax=40;
					safetyDurationMin=5;
					safetyDurationMax=10;
					safetyLookAngleMin=0.30000001;
					safetyLookAngleMax=0.69999999;
					safetyLookAngleChangeInterval=3;
					class GrazeMovement
					{
						maxSpeed=0.3;
						minSpeed=0.3;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
					};
					class TravelingMovement
					{
						maxSpeed=1.6;
						minSpeed=1.2;
						acceleration=5;
						maxAngleSpeed=90;
						slowRadius=0;
						stopRadius=0.5;
						slowToTurn="true";
						smoothAcceleration="true";
					};
				};
			};
			class SlotScared
			{
				class BehaviourFleeFromTargets
				{
					class SoundsEntering
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Screech_SoundSet"
							};
						};
						probability=0.6;
					};
					class SoundsDuring
					{
						class Sound1
						{
							sounds[]=
							{
								"geb_GiantSpider_Hiss_SoundSet"
							};
						};
						probability=0.15;
						RepeatTimeMin=8;
						RepeatTimeMax=20;
						RepeatEnabled="true";
					};
					class RunMovement
					{
						maxSpeed=8;
						optimalSpeed=6;
						minSpeed=1;
						acceleration=2;
						maxAngleSpeed=360;
						slowRadius=4;
						stopRadius=0;
						maxSpeedRange=15;
						optimalSpeedRange=10;
						pathFilter="DeerOnRun";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier=12;
				noiseToAlertMultiplier=2;
				noiseShotToAlertMultiplier=1;
				damageToAlertMultiplier=200;
				class Calm
				{
					dropSpeed=3;
					dropDelay=1;
					maxAlertValue=30;
				};
				class Alerted
				{
					dropSpeed=8;
					dropDelay=2;
					maxAlertValue=100;
				};
				class AlertedExtra
				{
					dropSpeed=15;
					dropDelay=6;
					maxAlertValue=500;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin=25;
			rangeMax=100;
			rangeShotMin=0;
			rangeShotMax=50;
			class NoiseStrengthTeamMultipliers
			{
				BigGame=1;
				Zombies=0.5;
				Player=2;
			};
		};
		class TargetSystemDZBase
		{
			class VisionTeamMultipliers
			{
				BigGame=0.8;
				Zombies=0.2;
				Player=0.6;
			};
			visionManSizeStand=1;
			visionManSizeCrouch=0.80000001;
			visionManSizeProne=0.60000002;
			visionAngularSpeedMin=0.1;
			visionAngularSpeedMax=0.5;
			visionAngularSpeedMaxMult=1.5;
			visionProximityRange=12;
			visionProximityStrengthMult=6;
			visionRangeMin=40;
			visionRangeMax=90;
			visionFov=1.8;
			visionPeripheralRangeMin=1;
			visionPeripheralRangeMax=16;
			visionPeripheralFov=6.1999998;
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
	class geb_GiantSpiderGroupBeh
	{
		type="Predators";
		alertDistributionSpeed=20;
		catchUpTestDelay=4;
		catchUpStartRadius=35;
		catchUpTargetRadius=5;
		groupRadius=8;
		spawnMinDistanceBetweenAgents=1;
		agentPathLength=100;
		atNeedMinDuration=60;
		atNeedMaxDuration=120;
		singleAgentSafeKeeperDelayMin=100;
		singleAgentSafeKeeperDelayMax=100;
		preyAttractionRange=40;
		innerOuterCircleRatio=0.60000002;
		endAttractionRange=60;
		attractionCooldown=120;
		endAttractionTime=300;
		targetEscapingSpeed=1.5;
		killAddFear=100;
		eatingTime=600;
		huntingCooldown=60;
		maxHuntingTime=60;
		safeKeeperIntervalMin=20;
		safeKeeperIntervalMax=40;
		siegeAttackCountdownMin=2;
		siegeAttackCountdownMax=5;
		huntAttackCountdownMin=2;
		huntAttackCountdownMax=6;
		changeTargetCooldown=5;
		changeTargetAlertRatio=2;
		changeTargetEffectRadius=6;
		subgroupSpacingMax=150;
		class LifeCycleDayTime
		{
			class Activity1
			{
				endTimeMin=7;
				endTimeMax=7.5;
				zoneType="HuntingGround";
				stayInZone="false";
			};
			class Activity2
			{
				endTimeMin=19;
				endTimeMax=19.5;
				zoneType="Rest";
			};
			class Activity3
			{
				endTimeMin=23.9;
				endTimeMax=24;
				zoneType="HuntingGround";
				stayInZone="false";
			};
		};
	};
};
class CfgDamages
{
	class geb_GiantSpiderBiteDamage
	{
		bone="Tongue1";
		ammo="geb_SpiderBite";
		radius=0.55;
		duration=0.25;
	};
	class geb_GiantSpiderLowBiteDamage
	{
		bone="Pelvis";
		ammo="geb_SpiderBite";
		radius=0.9;
		duration=0.4;
	};
};
class CfgVehicles
{
	class RopeLocked;
	class Rag;
	class HouseNoDestruct;
	// the silk round a webbed player's arms: a RopeLocked, so whoever holds it in their hands is restrained and can
	// struggle out (geb_SpiderWeb.c makes it take STRANDS struggles) or be cut free with a blade, as from rope;
	// it never spawns as loot (no types row); rope's tied model in the hands, the cocoon shells round the body
	class geb_SpiderWebLocked: RopeLocked
	{
		scope=1;
		displayName="$STR_SpiderWebLocked";
		descriptionShort="$STR_SpiderWebLockedDesc";
		OnRestrainChange="geb_SpiderSilk";
		StruggleLength=6;
	};
	// what's left of the web when it is torn or cut off: a rag's worth of silk (cobweb was laid on wounds for
	// centuries), on vanilla's rag
	class geb_SpiderSilk: Rag
	{
		scope=2;
		displayName="$STR_SpiderSilk";
		descriptionShort="$STR_SpiderSilkDesc";
		varQuantityInit=2;
	};
	// local props (props.py), drawn only on the machine that makes them (ECE_LOCAL): the cocoon round a webbed
	// player, the shots in flight
	class geb_SpiderProp_Base: HouseNoDestruct
	{
		scope=1;
	};
	class geb_SpiderCocoonTorso: geb_SpiderProp_Base
	{
		model="\gebsanimals\data\fauna\spider\geb_spider_cocoon_torso.p3d";
	};
	class geb_SpiderCocoonLegs: geb_SpiderProp_Base
	{
		model="\gebsanimals\data\fauna\spider\geb_spider_cocoon_legs.p3d";
	};
	class geb_SpiderVenomGlob: geb_SpiderProp_Base
	{
		model="\gebsanimals\data\fauna\spider\geb_spider_venom.p3d";
	};
	class geb_SpiderSilkShot: geb_SpiderProp_Base
	{
		model="\gebsanimals\data\fauna\spider\geb_spider_silkshot.p3d";
	};
	class Inventory_Base;
	// a spider on a wall or a roof (DayZ's animal AI walks only on the navmesh), moved by its script: the
	// networked item that carries what it is doing to the clients and keeps it in their network range, a
	// 2 mm speck nobody sees or picks up; each client draws a local geb_GiantSpiderClimbLook instead. Scope 1:
	// only script makes it (the spider going up a wall), so admin lists and the economy show the spider
	class geb_GiantSpiderClimb: Inventory_Base
	{
		scope=1;
		model="\gebsanimals\data\fauna\spider\geb_giantspider_climb_net.p3d";
		hiddenSelections[]={"camo"};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		// its health is the script's (the spider's, carried over); this only keeps the item whole
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100000;
				};
			};
		};
		displayName="$STR_GiantSpider";
		descriptionShort="$STR_GiantSpiderDesc";
	};
	// what a client sees of a climbing spider: a local object, made, placed and posed every frame by its
	// geb_GiantSpiderClimb; its legs turn on these user sources (data/fauna/spider/model.cfg)
	class geb_GiantSpiderClimbLook: Inventory_Base
	{
		scope=1;
		displayName="$STR_GiantSpider";
		descriptionShort="$STR_GiantSpiderDesc";
		model="\gebsanimals\data\fauna\spider\geb_giantspider_climb.p3d";
		hiddenSelections[]={"camo"};
		hiddenSelectionsTextures[]={"\gebsanimals\data\fauna\spider\spider_co.paa"};
		hiddenSelectionsMaterials[]={"\gebsanimals\data\fauna\spider\spider.rvmat"};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		class AnimationSources
		{
			class L1_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L1_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L1_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L2_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L2_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L2_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L3_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L3_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L3_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L4_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L4_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class L4_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R1_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R1_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R1_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R2_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R2_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R2_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R3_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R3_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R3_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R4_swing
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R4_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class R4_knee
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class abdomen
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
			class fangs
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.5;
			};
		};
	};
};
