class CfgPatches
{
	class gebsanimals_data
	{
		units[]={};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"gebsanimals",
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Pants",
			"DZ_Characters_Tops",
			"DZ_Characters_Headgear",
			"DZ_Gear_Food",
			"DZ_Animals",
			"DZ_Animals_Bliss",
			"DZ_Animals_ursus_arctos",
			"DZ_Animals_bos_taurus",
			"DZ_Characters_Zombies",
			"DZ_Gear_Consumables"
		};
	};
};

/*


	Fauna


*/
class FoodAnimationSources;
class FruitStageTransitions;
class MushroomsStageTransitions;
class MeatStageTransitions;
class NotCookable;
class cfgVehicles
{
	//Inherited from classes
	class ZombieBase;
	class AnimalBase;
	class Animal_GallusGallusDomesticus;
	class SurvivorBase;
	class Animal_CapraHircus;
	class Animal_UrsusArctos;
	class Animal_OvisAries;
	class BearPelt;
	class CowPelt;
	class Inventory_Base;
	class Edible_Base;
	class Animal_CanisLupus;
	class Animal_BosTaurus;
	class ChickenBreastMeat;
	class CowSteakMeat;
	class MackerelFilletMeat;
	class Headdress_Bear;
	class Lard;


	class geb_Chimp: Animal_UrsusArctos
	{
		// an animal on the bear's class with its own skeleton, clips and AI (tools/chimp); every body face is in
		// camo, the fur cards in camohair keep their own material
		scope=2;
		displayName="$STR_Chimp";
		descriptionShort="$STR_ChimpDesc";
		model="\gebsanimals\data\fauna\chimp\geb_chimp.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\chimp\chimp_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\chimp\chimp.rvmat"
		};
		aiAgentTemplate="geb_Chimp";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=220;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=3000;
				};
				class Shock
				{
					hitpoints=1000;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=70;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=5000;
					};
					class Shock: Health
					{
						hitpoints=5000;
					};
					class ArmorType
					{
						class Melee
						{
							class Health
							{
								damage=0.50999999;
							};
						};
						class Projectile: Melee
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
						class FragGrenade: Melee
						{
						};
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					class Health
					{
						hitpoints=90;
						transferToGlobalCoef=1;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
						class Projectile: Projectile
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=120;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=140;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=70;
						transferToGlobalCoef=0;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_ChimpMeat";
				count=10;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={5,5};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.2,0.5};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.7,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\chimp\geb_chimp_skeleton.xob";
			graphname="DZ\animals_bliss\animations\!graph_files\bear\Bear_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\chimp\geb_chimp.asi";
			startnode="MasterBear_SM";
			skeletonName="geb_chimp_skeleton.xob";
		};
				class AnimEvents
				{
					class Steps
					{
						class Walk1
						{
							soundLookupTable="PawMediumWalk_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=1;
						};
						class Walk2
						{
							soundLookupTable="PawMediumWalk_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=2;
						};
						class Walk3
						{
							soundLookupTable="PawMediumWalk_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=3;
						};
						class Walk4
						{
							soundLookupTable="PawMediumWalk_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=4;
						};
						class Run1
						{
							soundLookupTable="PawMediumRun_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=5;
						};
						class Run2
						{
							soundLookupTable="PawMediumRun_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=6;
						};
						class Run3
						{
							soundLookupTable="PawMediumRun_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=7;
						};
						class Run4
						{
							soundLookupTable="PawMediumRun_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=8;
						};
						class Bodyfall
						{
							soundLookupTable="PawMediumBodyfall_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=11;
						};
						class Settle
						{
							soundLookupTable="PawMediumSettle_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=12;
						};
						class Rest2standA
						{
							soundLookupTable="PawMediumRest2standA_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=13;
						};
						class Rest2standB
						{
							soundLookupTable="PawMediumRest2standB_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=14;
						};
						class Stand2restA
						{
							soundLookupTable="PawMediumStand2restA_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=15;
						};
						class Stand2restB
						{
							soundLookupTable="PawMediumStand2restB_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=16;
						};
						class Stand2restC
						{
							soundLookupTable="PawMediumStand2restC_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=17;
						};
						class Jump
						{
							soundLookupTable="PawMediumJump_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=18;
						};
						class Impact
						{
							soundLookupTable="PawMediumImpact_LookupTable";
							noise="WolfStepNoise";
							effectSet[]=
							{
								"WolfStepEffect1",
								"WolfStepEffect2"
							};
							id=19;
						};
					};
					class Sounds
					{
						class BearAttack
						{
							soundSet="geb_Chimp_Attack_SoundSet";
							noise="WolfRoarNoise";
							id=21;
						};
						class BearBreath
						{
							soundSet="geb_Chimp_Pant_SoundSet";
							noise="WolfRoarNoise";
							id=1;
						};
						class BearGrowl
						{
							soundSet="geb_Chimp_Bark_SoundSet";
							noise="WolfRoarNoise";
							id=2;
						};
						class BearMumble
						{
							soundSet="geb_Chimp_Grunt_SoundSet";
							noise="WolfRoarNoise";
							id=3;
						};
						class BearRoar
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=4;
						};
						class BearRoarShort
						{
							soundSet="geb_Chimp_Attack_SoundSet";
							noise="WolfRoarNoise";
							id=12;
						};
						class BearSigh
						{
							soundSet="geb_Chimp_Death_SoundSet";
							noise="WolfRoarNoise";
							id=5;
						};
						class BearSighLong
						{
							soundSet="geb_Chimp_Grunt_SoundSet";
							noise="WolfRoarNoise";
							id=6;
						};
						class BearSighShort
						{
							soundSet="geb_Chimp_Bark_SoundSet";
							noise="WolfRoarNoise";
							id=7;
						};
						class BearSnarl
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=8;
						};
						class BearSnarlLong
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=9;
						};
						class BearSnort
						{
							soundSet="geb_Chimp_Hoot_SoundSet";
							noise="WolfRoarNoise";
							id=10;
						};
						class BearGrowl_1
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=11;
						};
						class BearGrowl_3
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=13;
						};
						class BearGrowl_4
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=14;
						};
						class BearGrowl_5
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=15;
						};
						class BearGrowl_6
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=16;
						};
						class BearGrowl_7
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=17;
						};
						class BearGrowl_8
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=18;
						};
						class BearGrowl_9
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=19;
						};
						class BearGrowl_10
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=20;
						};
						class BearGrowl_12
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=22;
						};
						class BearGrowl_13
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=23;
						};
						class BearRoar_1
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=24;
						};
						class BearRoar_2
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=25;
						};
						class BearRoar_3
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=26;
						};
						class BearRoar_5
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=27;
						};
						class BearRoar_6
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=28;
						};
						class BearRoar_7
						{
							soundSet="geb_Chimp_Display_SoundSet";
							noise="WolfRoarNoise";
							id=29;
						};
						class BearSighLong_0
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=30;
						};
						class BearSighLong_1
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=31;
						};
						class BearSighLong_2
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=32;
						};
						class BearSnarlLong_0
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=33;
						};
						class BearSnarlLong_1
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=34;
						};
						class BearSnarlLong_2
						{
							soundSet="geb_Chimp_Scream_SoundSet";
							noise="WolfRoarNoise";
							id=35;
						};
						class GebSlap
						{
							soundSet="geb_Chimp_Slap_SoundSet";
							noise="WolfRoarNoise";
							id=36;
						};
		};
					class Damages
					{
						class BearBiteDamage
						{
							damage="geb_ChimpBiteDamage";
							id=1;
						};
						class BearLeftPawDamage
						{
							damage="geb_ChimpLeftHandDamage";
							id=2;
						};
						class BearRightPawDamage
						{
							damage="geb_ChimpRightHandDamage";
							id=3;
						};
						class BearBiteDamageIntimidate
						{
							damage="geb_ChimpBiteDamageIntimidate";
							id=11;
						};
						class BearLeftPawDamageIntimidate
						{
							damage="geb_ChimpLeftHandDamageIntimidate";
							id=12;
						};
						class BearRightPawDamageIntimidate
						{
							damage="geb_ChimpRightHandDamageIntimidate";
							id=13;
						};
					};
				};
	};
	class geb_ChimpMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_ChimpMeat";
		descriptionShort = "$STR_ChimpMeatDesc";
		// the size of a wolf steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
	};

	//Human Skeleton
	class geb_Penguin : AnimalBase
	{
		// its own skeleton and animations on the hen's AI (tools/penguin); every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\penguin\penguin_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\penguin\penguin.rvmat"
		};
		displayName = "$STR_Penguin";
		descriptionShort = "$STR_PenguinDesc";
		simulation = "dayzanimal";
		scope = 2;
		model = "\gebsanimals\data\fauna\penguin\geb_penguin.p3d";
		aiAgentTemplate = "geb_AmbientLife_Penguin";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=120;
					healthLevels[] =
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints = 5000;
				};
				class Shock
				{
					hitpoints = 100;
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_PenguinMeat";
				count=10;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedFeathers
			{
				item="ChickenFeather";
				count=10;
				quantityMinMaxCoef[]={0.5,1};
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.7,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject = "gebsanimals\data\fauna\penguin\geb_penguin_skeleton.xob";
			graphname = "dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance = "gebsanimals\data\fauna\penguin\geb_penguin.asi";
			startnode = "Master_SM";
			skeletonName = "geb_penguin_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 4;
				};
				class Grazing1
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 9;
				};
				class Grazing2
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 10;
				};
				class Bodyfall
				{
					soundLookupTable = "PawMediumBodyfall_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 11;
				};
			};
			class Sounds
			{
				class TurkeyChick
				{
					soundSet = "geb_Penguin_Call_SoundSet";
					noise = "DeerRoarNoise";
					id = 1;
				};
				class TurkeyCluck_A
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 2;
				};
				class TurkeyCluck_A_High
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 3;
				};
				class TurkeyCluck_B
				{
					soundSet = "geb_Penguin_Flap_SoundSet";
					noise = "DeerRoarNoise";
					id = 4;
				};
				class TurkeyCluck_B_High
				{
					soundSet = "geb_Penguin_Bite_SoundSet";
					noise = "DeerRoarNoise";
					id = 5;
				};
				class TurkeyCluck_C
				{
					soundSet = "geb_Penguin_Slide_SoundSet";
					noise = "DeerRoarNoise";
					id = 6;
				};
				class TurkeyCluck_C_High
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 7;
				};
				class TurkeyCluck_D
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 8;
				};
				class TurkeyCluck_D_High
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 9;
				};
				class TurkeyCluck_E
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 10;
				};
				class TurkeyCluck_E_High
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 11;
				};
				class TurkeyCluck_Silky
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 12;
				};
				class TurkeyCluck_Silky_High
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 13;
				};
				class TurkeyCrow_A
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 14;
				};
				class TurkeyCrow_B
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 15;
				};
				class TurkeyCrow_C
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 16;
				};
				class TurkeyCrow_D
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 17;
				};
				class TurkeyCrow_E
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 18;
				};
				class TurkeyCrow_F
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 19;
				};
				class TurkeyCrow_G
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 20;
				};
				class TurkeyScream
				{
					soundSet = "geb_Penguin_Death_SoundSet";
					noise = "DeerRoarNoise";
					id = 21;
				};
				class BirdFlapping
				{
					soundSet = "geb_Penguin_Flap_SoundSet";
					noise = "DeerRoarNoise";
					id = 22;
				};
				class BirdFlapping_short
				{
					soundSet = "geb_Penguin_Flap_SoundSet";
					noise = "DeerRoarNoise";
					id = 23;
				};
				class BirdFlapping_mid
				{
					soundSet = "geb_Penguin_Flap_SoundSet";
					noise = "DeerRoarNoise";
					id = 24;
				};
				class BirdFlapping_long
				{
					soundSet = "geb_Penguin_Flap_SoundSet";
					noise = "DeerRoarNoise";
					id = 25;
				};
				class TurkeyCrowX1
				{
					soundSet = "geb_Penguin_Grunt_SoundSet";
					noise = "DeerRoarNoise";
					id = 26;
				};
			};
			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping = 1;
			movementSpeedMapping[] = { 0,0.25,0.80000001,3 };
		};
	};
	class geb_PenguinMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_PenguinMeat";
		descriptionShort = "$STR_PenguinMeatDesc";
		// the size of a wolf steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};


	//Goat Skeleton
	class geb_Rabbit : AnimalBase
	{
		// rebuilt on its vanilla skeleton (tools); every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\rabbit\rabbit_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\rabbit\rabbit.rvmat"
		};
		displayName = "$STR_Rabbit";
		descriptionShort = "$STR_RabbitDesc";
		model = "\gebsanimals\data\fauna\rabbit\geb_rabbit.p3d";
		aiAgentTemplate = "geb_AmbientLife_Rabbit";
		scope = 2;
		simulation = "dayzanimal";

		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=20;
					healthLevels[] =
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints = 100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[] =
					{
						"Zone_Head"
					};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.15000001;
					canBleed = 0;
					class Health
					{
						hitpoints=10;
						transferToGlobalCoef = 1;
					};
					class Blood : Health
					{
						hitpoints = 0;
					};
					class Shock : Health
					{
						hitpoints = 0;
					};
				};
				class Zone_Neck : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Neck"
					};
					transferToZonesNames[] =
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.2 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=10;
					};
				};
				class Zone_Chest : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Chest"
					};
					transferToZonesNames[] =
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=18;
					};
				};
				class Zone_Belly : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Belly"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=18;
					};
				};
				class Zone_Spine : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Spine"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.1,0.1,0.1 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=15;
					};
				};
				class Zone_Pelvis : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[] =
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=18;
					};
				};
				class Zone_Legs : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Legs"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.1,0.1,0.1 };
					fatalInjuryCoef = 0;
					class Health : Health
					{
						hitpoints=8;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="RabbitLegMeat";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="RabbitPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.1,0.2};
			};
			class ObtainedGuts
			{
				item="SmallGuts";
				count=1;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.2,0.3};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="dz\animals\lepus_europaeus\data\lepus_europaeus_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="dz\animals\animations\!graph_files\AmbientLife\LepusEuropaeus_Skeleton_AnimInstance.asi";
			startnode="Master_SM";
			skeletonName="lepus_europaeus_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawSmallWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawSmallWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawSmallWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawSmallWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawSmallRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawSmallRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawSmallRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawSmallRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="PawSmallGrazing_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="PawSmallGrazing_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="PawSmallBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawSmallSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawSmallRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawSmallRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawSmallStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawSmallStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawSmallStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawSmallJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawSmallImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class HareChirp
				{
					soundSet="rabbit_Calm_soundset";
					noise="WolfRoarNoise";
					id=1;
				};
				class HareScream
				{
					soundSet="rabbit_Calm_soundset";
					noise="WolfRoarNoise";
					id=2;
				};
				class HareSquawk
				{
					soundSet="rabbit_Calm_soundset";
					noise="WolfRoarNoise";
					id=3;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="WolfBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.80000001,3,5};
		};
	};
	class geb_RabbitMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_RabbitMeat";
		descriptionShort = "$STR_RabbitMeatDesc";
		// the size of a hare's leg, the vanilla cut it stands for (tools/yields)
		varQuantityInit=250;
		varQuantityMax=250;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};


	//Cow Skeleton
	class geb_Camel: AnimalBase
	{
		// its own skeleton and clips on the red deer's graph and its own AI (tools/camel), true size; every body
		// face is in camo, the coat's hair cards in camohair keep their own material
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\camel\camel_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\camel\camel.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model = "\gebsanimals\data\fauna\camel\geb_camel.p3d";
		displayName="$STR_Camel";
		descriptionShort="$STR_CamelDesc";
		aiAgentTemplate="geb_Camel";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=500;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=250;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=250;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=100;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_CamelMeat";
				count=20;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={10,10};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_CamelPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=5;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=4;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\camel\geb_camel_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\camel\geb_camel.asi";
			startnode="MasterDeers_SM";
			skeletonName="geb_camel_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="PawBigBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawBigSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawBigRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawBigRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawBigStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawBigStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawBigStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class DeerBleat
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class DoeBleat
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class DeerBreath
				{
					soundSet="geb_Camel_Crop_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class DeerBark
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class DoeBark
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class RoeBark
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class DeerCall
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class DeerCallFear
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class DeerGrunt
				{
					soundSet="geb_Camel_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class DeerRoar
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class DeerRoarLong
				{
					soundSet="geb_Camel_Dying_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class DeerRoarShort
				{
					soundSet="geb_Camel_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class DeerSnort
				{
					soundSet="geb_Camel_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class DeerRoarX1
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class DeerRoarX1_Tail
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class DeerRoarX2
				{
					soundSet="geb_Camel_Spit_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class DeerRoarX2_Tail
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class DeerRoarX3
				{
					soundSet="geb_Camel_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class DeerRoarX3_Tail
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class DeerRoarX4
				{
					soundSet="geb_Camel_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class DeerRoarX4_Tail
				{
					soundSet="geb_Camel_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class DeerRoarX5
				{
					soundSet="geb_Camel_Regurgitate_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class DeerRoarX5_Tail
				{
					soundSet="geb_Camel_Cud_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class GebBodyfall
				{
					soundSet="geb_Camel_Fall_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.80000001,3.2,6,12};	// the red deer's levels; a camel paces at 3.2-6 and sprints at 12 m/s
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_CamelMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_CamelMeat";
		descriptionShort = "$STR_CamelMeatDesc";
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	// camel hide: about a cow's
	class geb_CamelPelt: BearPelt
	{
		scope=2;
		displayName="$STR_CamelPelt";
		descriptionShort="$STR_CamelPeltDesc";
		weight=10000;
		itemSize[]={7,3};
		peltGain=12;
		leatherYield=8;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\camel\camelpelt.paa"
		};
	};


	//Cow Skeleton
	class geb_Elephant: Animal_BosTaurus
	{
		// its own skeleton and animations (tools/elephant) and its own AI, a copy of the cow's (data/fauna/elephant/
		// config.cpp); true size; every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\elephant\elephant_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\elephant\elephant.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model = "\gebsanimals\data\fauna\elephant\geb_elephant.p3d";
		displayName="$STR_Elephant";
		descriptionShort="$STR_ElephantDesc";
		aiAgentTemplate="geb_Elephant";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=1600;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=600;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=450;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=550;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=500;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=550;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=650;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=350;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_ElephantMeat";
				count=30;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={15,15};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_ElephantPelt";
				count=2;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedTusks
			{
				item="geb_ElephantTusk";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=5;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=8;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=6;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_elephant.asi fills every slot of the cow's instance) on the cow's graph,
		// so its own AI (a copy of the cow's) drives it; the skeleton is listed in Anims/cfg/skeletons.anim.xml (mod.cpp)
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\elephant\geb_elephant_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\elephant\geb_elephant.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_elephant_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="geb_ElephantWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="geb_ElephantWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="geb_ElephantWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="geb_ElephantWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="geb_ElephantRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="geb_ElephantRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="geb_ElephantRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="geb_ElephantRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="geb_ElephantGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="geb_ElephantGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="geb_ElephantBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="geb_ElephantSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="geb_ElephantRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="geb_ElephantRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="geb_ElephantStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="geb_ElephantStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="geb_ElephantStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="geb_ElephantRub_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="geb_ElephantRub_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CattleBawl
				{
					soundSet="geb_Elephant_Trumpet_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class CattleBellow
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class CattleBreath
				{
					soundSet="geb_Elephant_Breath_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class CattleGroan
				{
					soundSet="geb_Elephant_Distress_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class CattleHoarse
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class CattleHonk
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class CattleMooA
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class CattleMooALong
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class CattleMooB
				{
					soundSet="geb_Elephant_Alarm_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class CattleMooC
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class CattleRoar
				{
					soundSet="geb_Elephant_Distress_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class CattleSigh
				{
					soundSet="geb_Elephant_Sigh_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class CattleSighLong
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class CattleMooX1
				{
					soundSet="geb_Elephant_Call14_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class CattleMooX1_Tail
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class CattleMooX2
				{
					soundSet="geb_Elephant_Call16_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class CattleMooX2_Tail
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class CattleMooX3
				{
					soundSet="geb_Elephant_Call18_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class CattleMooX3_Tail
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class CattleMooX4
				{
					soundSet="geb_Elephant_Call20_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class CattleMooX4_Tail
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class CattleMooX5
				{
					soundSet="geb_Elephant_Call22_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class CattleMooX5_Tail
				{
					soundSet="geb_Elephant_Rumble_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class CattleSnort
				{
					soundSet="geb_Elephant_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,2.2,5,6.5};	// the cow's, but an elephant sprints at 6.5 m/s (its clip)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	// the elephant cow (tools/elephant/cow.py): the bull's model with a cow's slimmer, shorter tusks, his
	// skeleton, clips, coat and AI; scaled in script to a cow's 2.5 m at the shoulder; less health, meat
	class geb_ElephantCow: geb_Elephant
	{
		scope=2;
		displayName="$STR_ElephantCow";
		descriptionShort="$STR_ElephantCowDesc";
		model="\gebsanimals\data\fauna\elephant\geb_elephant_cow.p3d";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=1100;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=420;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=320;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=390;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=350;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=390;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=450;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=250;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_ElephantMeat";
				count=24;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={12,12};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_ElephantPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedTusks
			{
				item="geb_ElephantTusk";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=6;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=5;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
	};
	class geb_ElephantMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_ElephantMeat";
		descriptionShort = "$STR_ElephantMeatDesc";
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_ElephantPelt: BearPelt
	{
		scope=2;
		displayName="$STR_ElephantPelt";
		descriptionShort="$STR_ElephantPeltDesc";
		weight=20000;
		itemSize[]={8,4};
		peltGain=14;
		leatherYield=16;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\elephant\elephantpelt.paa"
		};
	};
	class geb_ElephantTusk: Inventory_Base
	{
		scope=2;
		displayName="$STR_ElephantTusk";
		descriptionShort="$STR_ElephantTuskDesc";
		// ivory, 1.8 m: not a pelt, so it no longer tans into leather
		weight=12000;
		itemSize[]={8,2};
		model = "\gebsanimals\data\fauna\elephant\geb_elephanttusk.p3d";

	};
	//Cow Skeleton
	class geb_Bison: Animal_BosTaurus
	{
		// its own skeleton, clips and AI on the cow's graph (tools/bison), a bull's true size; the body's faces
		// are in camo, the hair shells and strand cards keep their own materials
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bison\bison_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\bison\bison.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model="\gebsanimals\data\fauna\bison\geb_bison.p3d";
		displayName="$STR_Bison";
		descriptionShort="$STR_BisonDesc";
		aiAgentTemplate="geb_Bison";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=650;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=350;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=260;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=260;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=280;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=320;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=130;
					};
				};
			};
		};
		// its own skeleton and clips (geb_bison.asi fills every slot of the cow's instance) on the cow's
		// graph, so its own AI (data/fauna/bison/config.cpp) drives it; the skeleton is listed in
		// Anims/cfg/skeletons.anim.xml (mod.cpp)
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_BisonMeat";
				count=22;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={11,11};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_BisonPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=5;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=4;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\bison\geb_bison_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\bison\geb_bison.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_bison_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="HoofMediumBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="HoofMediumSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="HoofMediumRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="HoofMediumRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="HoofMediumStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="HoofMediumStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="HoofMediumStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="HoofMediumRub1_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="HoofMediumRub2_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CattleBawl
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class CattleBellow
				{
					soundSet="geb_Bison_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class CattleBreath
				{
					soundSet="geb_Bison_Crop_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class CattleGroan
				{
					soundSet="geb_Bison_Hurt_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class CattleHoarse
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class CattleHonk
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class CattleMooA
				{
					soundSet="geb_Bison_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class CattleMooALong
				{
					soundSet="geb_Bison_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class CattleMooB
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class CattleMooC
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class CattleRoar
				{
					soundSet="geb_Bison_Dying_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class CattleSigh
				{
					soundSet="geb_Bison_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class CattleSighLong
				{
					soundSet="geb_Bison_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class CattleMooX1
				{
					soundSet="geb_Bison_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class CattleMooX1_Tail
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class CattleMooX2
				{
					soundSet="geb_Bison_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class CattleMooX2_Tail
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class CattleMooX3
				{
					soundSet="geb_Bison_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class CattleMooX3_Tail
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class CattleMooX4
				{
					soundSet="geb_Bison_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class CattleMooX4_Tail
				{
					soundSet="geb_Bison_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class CattleMooX5
				{
					soundSet="geb_Bison_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class CattleMooX5_Tail
				{
					soundSet="geb_Bison_Cud_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class CattleSnort
				{
					soundSet="geb_Bison_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,2.2,5,13};	// the cow's levels; a bison gallops at 13 m/s (47 km/h)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_BisonMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_BisonMeat";
		descriptionShort = "$STR_BisonMeatDesc";
		// the size of a cow steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=500;
		varQuantityMax=500;
		itemSize[]={2,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_BisonPelt: BearPelt
	{
		scope=2;
		displayName="$STR_BisonPelt";
		descriptionShort="$STR_BisonPeltDesc";
		weight=14000;
		itemSize[]={8,4};
		peltGain=12;
		leatherYield=10;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bison\bisonpelt.paa"
		};
	};
	//Cow Skeleton
	class geb_WaterBuffalo: Animal_BosTaurus
	{
		// its own skeleton, clips and AI on the cow's graph (tools/waterbuffalo); the grey swamp buffalo's coat,
		// the body's faces in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\waterbuffalo_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\waterbuffalo.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model="\gebsanimals\data\fauna\waterbuffalo\geb_waterbuffalo.p3d";
		displayName="$STR_WaterBuffalo";
		descriptionShort="$STR_WaterBuffaloDesc";
		aiAgentTemplate="geb_WaterBuffalo";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=600;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=320;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=180;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=240;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=240;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=240;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=300;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=120;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_WaterBuffaloMeat";
				count=21;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={11,10};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_WaterBuffaloPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedHorns
			{
				item="geb_WaterBuffaloHorn";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=5;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=4;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_waterbuffalo.asi fills every slot of the cow's instance) on the cow's
		// graph, so its own AI (data/fauna/waterbuffalo/config.cpp) drives it; the skeleton is listed in
		// Anims/cfg/skeletons.anim.xml (mod.cpp)
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\waterbuffalo\geb_waterbuffalo_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\waterbuffalo\geb_waterbuffalo.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_waterbuffalo_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="HoofMediumBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="HoofMediumSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="HoofMediumRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="HoofMediumRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="HoofMediumStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="HoofMediumStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="HoofMediumStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="HoofMediumRub1_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="HoofMediumRub2_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CattleBawl
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class CattleBellow
				{
					soundSet="geb_WaterBuffalo_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class CattleBreath
				{
					soundSet="geb_WaterBuffalo_Crop_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class CattleGroan
				{
					soundSet="geb_WaterBuffalo_Hurt_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class CattleHoarse
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class CattleHonk
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class CattleMooA
				{
					soundSet="geb_WaterBuffalo_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class CattleMooALong
				{
					soundSet="geb_WaterBuffalo_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class CattleMooB
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class CattleMooC
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class CattleRoar
				{
					soundSet="geb_WaterBuffalo_Dying_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class CattleSigh
				{
					soundSet="geb_WaterBuffalo_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class CattleSighLong
				{
					soundSet="geb_WaterBuffalo_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class CattleMooX1
				{
					soundSet="geb_WaterBuffalo_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class CattleMooX1_Tail
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class CattleMooX2
				{
					soundSet="geb_WaterBuffalo_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class CattleMooX2_Tail
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class CattleMooX3
				{
					soundSet="geb_WaterBuffalo_Bellow_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class CattleMooX3_Tail
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class CattleMooX4
				{
					soundSet="geb_WaterBuffalo_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class CattleMooX4_Tail
				{
					soundSet="geb_WaterBuffalo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class CattleMooX5
				{
					soundSet="geb_WaterBuffalo_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class CattleMooX5_Tail
				{
					soundSet="geb_WaterBuffalo_Cud_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class CattleSnort
				{
					soundSet="geb_WaterBuffalo_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,2.2,5,12};	// the cow's levels; a buffalo gallops at 12 m/s (43 km/h)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	// the black river buffalo of Italy, the Balkans and India: its own model (its curled horns), coat and
	// material on the same skeleton, clips and AI; its own black hide and horns when skinned
	class geb_RiverBuffalo: geb_WaterBuffalo
	{
		scope=2;
		displayName="$STR_RiverBuffalo";
		descriptionShort="$STR_RiverBuffaloDesc";
		model="\gebsanimals\data\fauna\waterbuffalo\geb_riverbuffalo.p3d";
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\riverbuffalo_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\riverbuffalo.rvmat"
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_WaterBuffaloMeat";
				count=21;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={11,10};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_RiverBuffaloPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedHorns
			{
				item="geb_RiverBuffaloHorn";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=5;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=4;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
	};
	// the swamp buffalo's cow: her bull's body, coat, clips and AI, her slimmer horns and an udder (cow.py); smaller
	// than he is, so less to her
	class geb_WaterBuffaloCow: geb_WaterBuffalo
	{
		scope=2;
		displayName="$STR_WaterBuffaloCow";
		descriptionShort="$STR_WaterBuffaloCowDesc";
		model="\gebsanimals\data\fauna\waterbuffalo\geb_waterbuffalo_cow.p3d";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=500;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=270;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=250;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=100;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_WaterBuffaloMeat";
				count=18;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={9,9};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_WaterBuffaloPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedHorns
			{
				item="geb_WaterBuffaloHorn";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=4;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=3;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
	};
	// the river buffalo's cow: her bull's body, coat, clips and AI, her slimmer horns and an udder (cow.py); smaller
	// than he is, so less to her
	class geb_RiverBuffaloCow: geb_RiverBuffalo
	{
		scope=2;
		displayName="$STR_RiverBuffaloCow";
		descriptionShort="$STR_RiverBuffaloCowDesc";
		model="\gebsanimals\data\fauna\waterbuffalo\geb_riverbuffalo_cow.p3d";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=500;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=270;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=250;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=100;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_WaterBuffaloMeat";
				count=18;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={9,9};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_RiverBuffaloPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedHorns
			{
				item="geb_RiverBuffaloHorn";
				count=2;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=4;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=3;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
	};
	class geb_WaterBuffaloMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_WaterBuffaloMeat";
		descriptionShort = "$STR_WaterBuffaloMeatDesc";
		// the size of a cow steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=500;
		varQuantityMax=500;
		itemSize[]={2,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_WaterBuffaloPelt: CowPelt
	{
		scope=2;
		displayName="$STR_WaterBuffaloPelt";
		descriptionShort="$STR_WaterBuffaloPeltDesc";
		weight=12000;
		itemSize[]={7,3};
		peltGain=12;
		leatherYield=9;
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\waterbuffalopelt.paa"
		};
	};
	// the river buffalo's hide: the same, near black
	class geb_RiverBuffaloPelt: geb_WaterBuffaloPelt
	{
		scope=2;
		displayName="$STR_RiverBuffaloPelt";
		descriptionShort="$STR_RiverBuffaloPeltDesc";
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\waterbuffalo\riverbuffalopelt.paa"
		};
	};
	// a water buffalo's horn, two to a buffalo (horn_item.py): an item, as the elephant's tusk; the river
	// buffalo's curled and ash grey
	class geb_WaterBuffaloHorn: Inventory_Base
	{
		scope=2;
		displayName="$STR_WaterBuffaloHorn";
		descriptionShort="$STR_WaterBuffaloHornDesc";
		weight=1400;
		itemSize[]={4,3};
		model="\gebsanimals\data\fauna\waterbuffalo\geb_waterbuffalohorn.p3d";
	};
	class geb_RiverBuffaloHorn: geb_WaterBuffaloHorn
	{
		scope=2;
		displayName="$STR_RiverBuffaloHorn";
		descriptionShort="$STR_RiverBuffaloHornDesc";
		weight=1100;
		itemSize[]={3,3};
		model="\gebsanimals\data\fauna\waterbuffalo\geb_riverbuffalohorn.p3d";
	};

	//Cow Skeleton
	class geb_Giraffe: AnimalBase
	{
		// its own skeleton and animations (tools/giraffe) and its own AI, a copy of the red deer's (data/fauna/giraffe/
		// config.cpp); true size; every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\giraffe\giraffe_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\giraffe\giraffe.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model = "\gebsanimals\data\fauna\giraffe\geb_giraffe.p3d";
		displayName="$STR_Giraffe";
		descriptionShort="$STR_GiraffeDesc";
		aiAgentTemplate="geb_Giraffe";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=700;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=250;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=280;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=280;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=280;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=350;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=140;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_GiraffeMeat";
				count=24;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={12,12};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_GiraffePelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=6;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=5;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_giraffe.asi fills every slot of the red deer's instance) on the deer's
		// graph, so its own AI (a copy of the deer's) drives it; the skeleton is listed in Anims/cfg/skeletons.anim.xml (mod.cpp)
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\giraffe\geb_giraffe_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\giraffe\geb_giraffe.asi";
			startnode="MasterDeers_SM";
			skeletonName="geb_giraffe_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="HoofMediumBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="HoofMediumSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="HoofMediumRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="HoofMediumRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="HoofMediumStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="HoofMediumStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="HoofMediumStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="HoofMediumRub1_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="HoofMediumRub2_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class DeerBleat
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class DoeBleat
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class DeerBreath
				{
					soundSet="geb_Giraffe_Browse_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class DeerBark
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class DoeBark
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class RoeBark
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class DeerCall
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class DeerCallFear
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class DeerGrunt
				{
					soundSet="geb_Giraffe_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class DeerRoar
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class DeerRoarLong
				{
					soundSet="geb_Giraffe_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class DeerRoarShort
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class DeerSnort
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class DeerRoarX1
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class DeerRoarX1_Tail
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class DeerRoarX2
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class DeerRoarX2_Tail
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class DeerRoarX3
				{
					soundSet="geb_Giraffe_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class DeerRoarX3_Tail
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class DeerRoarX4
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class DeerRoarX4_Tail
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class DeerRoarX5
				{
					soundSet="geb_Giraffe_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class DeerRoarX5_Tail
				{
					soundSet="geb_Giraffe_Hum_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class GebBodyfall
				{
					soundSet="geb_Giraffe_Fall_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.80000001,3.2,6,10};	// the red deer's, but a giraffe sprints at 10 m/s (its clip)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_GiraffeMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_GiraffeMeat";
		descriptionShort = "$STR_GiraffeMeatDesc";
		model = "\dz\gear\food\meat_steak.p3d";
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_GiraffePelt: BearPelt
	{
		scope=2;
		displayName="$STR_GiraffePelt";
		descriptionShort="$STR_GiraffePeltDesc";
		weight=18000;
		itemSize[]={8,4};
		peltGain=12;
		leatherYield=12;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\giraffe\giraffepelt.paa"
		};
	};

	class geb_Kangaroo: AnimalBase
	{
		// a red kangaroo (Cole's model, tools/kangaroo): its own skeleton and clips on the red deer's
		// graph (hopping, the five-legged walk), its own AI; true size; every face in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\kangaroo\kangaroo_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\kangaroo\kangaroo.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model = "\gebsanimals\data\fauna\kangaroo\geb_kangaroo.p3d";
		displayName="$STR_Kangaroo";
		descriptionShort="$STR_KangarooDesc";
		aiAgentTemplate="geb_Kangaroo";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=280;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=120;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=180;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=180;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=180;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=100;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_KangarooMeat";
				count=13;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={7,6};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="geb_KangarooPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.2,0.5};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=2;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\kangaroo\geb_kangaroo_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\kangaroo\geb_kangaroo.asi";
			startnode="MasterDeers_SM";
			skeletonName="geb_kangaroo_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="PawBigBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawBigSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawBigRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawBigRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawBigStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawBigStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawBigStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class DeerBleat
				{
					soundSet="geb_Kangaroo_Cough_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class DoeBleat
				{
					soundSet="geb_Kangaroo_Cough_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class DeerBreath
				{
					soundSet="geb_Kangaroo_Crop_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class DeerBark
				{
					soundSet="geb_Kangaroo_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class DoeBark
				{
					soundSet="geb_Kangaroo_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class RoeBark
				{
					soundSet="geb_Kangaroo_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class DeerCall
				{
					soundSet="geb_Kangaroo_Cough_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class DeerCallFear
				{
					soundSet="geb_Kangaroo_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class DeerGrunt
				{
					soundSet="geb_Kangaroo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class DeerRoar
				{
					soundSet="geb_Kangaroo_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class DeerRoarLong
				{
					soundSet="geb_Kangaroo_Dying_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class DeerRoarShort
				{
					soundSet="geb_Kangaroo_Hurt_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class DeerSnort
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class DeerRoarX1
				{
					soundSet="geb_Kangaroo_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class DeerRoarX1_Tail
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class DeerRoarX2
				{
					soundSet="geb_Kangaroo_Coughs_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class DeerRoarX2_Tail
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class DeerRoarX3
				{
					soundSet="geb_Kangaroo_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class DeerRoarX3_Tail
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class DeerRoarX4
				{
					soundSet="geb_Kangaroo_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class DeerRoarX4_Tail
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class DeerRoarX5
				{
					soundSet="geb_Kangaroo_Hiss_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class DeerRoarX5_Tail
				{
					soundSet="geb_Kangaroo_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class GebBodyfall
				{
					soundSet="geb_Kangaroo_Fall_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
				class GebHop
				{
					soundSet="geb_Kangaroo_Hop_SoundSet";
					noise="DeerRoarNoise";
					id=25;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.80000001,3.2,6.6900001,14};	// the red deer's levels at a kangaroo's speeds: small hops at 0.8, a slow hop at 1.36, sprints at 14 m/s
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	// red kangaroo meat: lean dark red game meat (the cut's size is tools/yields/make_yields.py's)
	class geb_KangarooMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_KangarooMeat";
		descriptionShort = "$STR_KangarooMeatDesc";
		// the size of a sheep steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	// kangaroo hide: thin, light and very strong (its size is tools/yields/make_yields.py's)
	class geb_KangarooPelt: BearPelt
	{
		scope=2;
		displayName="$STR_KangarooPelt";
		descriptionShort="$STR_KangarooPeltDesc";
		weight=4000;
		itemSize[]={5,3};
		peltGain=4;
		leatherYield=4;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\kangaroo\kangaroopelt.paa"
		};
	};
	class geb_Gazelle: AnimalBase
	{
		// a Thomson's gazelle buck (Cole's model, tools/gazelle): its own skeleton and clips on the red
		// deer's graph (the stot among them), its own AI; true size; every face in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\gazelle\gazelle_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\gazelle\gazelle.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model = "\gebsanimals\data\fauna\gazelle\geb_gazelle.p3d";
		displayName="$STR_Gazelle";
		descriptionShort="$STR_GazelleDesc";
		aiAgentTemplate="geb_Gazelle";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=160;
					healthLevels[]=
					{
						
						{
							1,
							{}
						},
						
						{
							0.69999999,
							{}
						},
						
						{
							0.5,
							{}
						},
						
						{
							0.30000001,
							{}
						},
						
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=100;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=80;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=160;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=90;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=50;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_GazelleMeat";
				count=10;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={5,5};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="geb_GazellePelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.2,0.5};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\gazelle\geb_gazelle_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\gazelle\geb_gazelle.asi";
			startnode="MasterDeers_SM";
			skeletonName="geb_gazelle_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="HoofMediumWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="HoofMediumRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="HoofMediumGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="HoofMediumBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="HoofMediumSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="HoofMediumRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="HoofMediumRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="HoofMediumStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="HoofMediumStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="HoofMediumStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="HoofMediumRub1_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="HoofMediumRub2_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class DeerBleat
				{
					soundSet="geb_Gazelle_Bleat_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class DoeBleat
				{
					soundSet="geb_Gazelle_Bleat_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class DeerBreath
				{
					soundSet="geb_Gazelle_Crop_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class DeerBark
				{
					soundSet="geb_Gazelle_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class DoeBark
				{
					soundSet="geb_Gazelle_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class RoeBark
				{
					soundSet="geb_Gazelle_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class DeerCall
				{
					soundSet="geb_Gazelle_Bleat_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class DeerCallFear
				{
					soundSet="geb_Gazelle_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class DeerGrunt
				{
					soundSet="geb_Gazelle_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class DeerRoar
				{
					soundSet="geb_Gazelle_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class DeerRoarLong
				{
					soundSet="geb_Gazelle_Dying_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class DeerRoarShort
				{
					soundSet="geb_Gazelle_Hurt_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class DeerSnort
				{
					soundSet="geb_Gazelle_Bleat_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class DeerRoarX1
				{
					soundSet="geb_Gazelle_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class DeerRoarX1_Tail
				{
					soundSet="geb_Gazelle_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class DeerRoarX2
				{
					soundSet="geb_Gazelle_Stamp_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class DeerRoarX2_Tail
				{
					soundSet="geb_Gazelle_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class DeerRoarX3
				{
					soundSet="geb_Gazelle_Toss_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class DeerRoarX3_Tail
				{
					soundSet="geb_Gazelle_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class DeerRoarX4
				{
					soundSet="geb_Gazelle_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class DeerRoarX4_Tail
				{
					soundSet="geb_Gazelle_Huff_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class DeerRoarX5
				{
					soundSet="geb_Gazelle_Stare_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class DeerRoarX5_Tail
				{
					soundSet="geb_Gazelle_Cud_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class GebBodyfall
				{
					soundSet="geb_Gazelle_Fall_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
				class GebStot
				{
					soundSet="geb_Gazelle_Alarm_SoundSet";
					noise="DeerRoarNoise";
					id=26;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.5,1.6,3,16};	// the red deer's levels at a gazelle's speeds: walks 0.5-1.6, the stot at 3, sprints at 16 m/s
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	// Thomson's gazelle meat: lean dark venison (the cut's size is tools/yields/make_yields.py's)
	class geb_GazelleMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_GazelleMeat";
		descriptionShort = "$STR_GazelleMeatDesc";
		// the size of a roe deer's steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	// gazelle hide: thin and light, the cinnamon coat with its black flank bands (its size is make_yields.py's)
	class geb_GazellePelt: BearPelt
	{
		scope=2;
		displayName="$STR_GazellePelt";
		descriptionShort="$STR_GazellePeltDesc";
		weight=3000;
		itemSize[]={5,3};
		peltGain=4;
		leatherYield=3;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\gazelle\gazellepelt.paa"
		};
	};
	class geb_Female_Turkey: AnimalBase
	{
		// rebuilt with its own skeleton, clips and sounds on the vanilla hen's graph, and a turkey's AI
		// (tools/turkey, make_config.py); every visual face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\female_turkey\female_turkey_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\female_turkey\female_turkey.rvmat"
		};
		displayName = "$STR_Female_Turkey";
		descriptionShort = "$STR_Female_TurkeyDesc";
		simulation = "dayzanimal";
		scope = 2;
		model="\gebsanimals\data\fauna\female_turkey\geb_female_turkey.p3d";
		aiAgentTemplate="geb_AmbientLife_TurkeyHen";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=20;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=6;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15;
					class Health: Health
					{
						hitpoints=10;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=20;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=20;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=16;
						transferToGlobalCoef=0.6;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_TurkeyMeat";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedFeathers
			{
				item="ChickenFeather";
				count=10;
				quantityMinMaxCoef[]={0.5,1};
				transferToolDamageCoef=1;
			};
			class ObtainedGuts
			{
				item="SmallGuts";
				count=1;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.2,0.3};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\female_turkey\geb_female_turkey_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\female_turkey\geb_female_turkey.asi";
			startnode="Master_SM";
			skeletonName="geb_female_turkey_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Grazing1
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="BirdBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
			};
			class Sounds
			{
				class Call
				{
					soundSet="geb_Turkey_Yelp_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class Putt
				{
					soundSet="geb_Turkey_Putt_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class Cluck
				{
					soundSet="geb_Turkey_Cluck_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class Purr
				{
					soundSet="geb_Turkey_Purr_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class Flap
				{
					soundSet="geb_Turkey_Flap_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class Takeoff
				{
					soundSet="geb_Turkey_Takeoff_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class Scratch
				{
					soundSet="geb_Turkey_Dust_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class Dust
				{
					soundSet="geb_Turkey_Dust_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class Death
				{
					soundSet="geb_Turkey_Takeoff_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class Drum
				{
					soundSet="geb_Turkey_Purr_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.30000001,1,6.5};
		};
	};
	//Chicken Skeleton
	class geb_Turkey: AnimalBase
	{
		// rebuilt with its own skeleton, clips and sounds on the vanilla hen's graph, and a turkey's AI
		// (tools/turkey, make_config.py); every visual face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\turkey\turkey_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\turkey\turkey.rvmat"
		};
		displayName = "$STR_Turkey";
		descriptionShort = "$STR_TurkeyDesc";
		simulation = "dayzanimal";
		scope = 2;
		model="\gebsanimals\data\fauna\turkey\geb_turkey.p3d";
		aiAgentTemplate="geb_AmbientLife_Turkey";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=30;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=9;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15;
					class Health: Health
					{
						hitpoints=15;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=30;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=30;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=24;
						transferToGlobalCoef=0.6;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_TurkeyMeat";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedFeathers
			{
				item="ChickenFeather";
				count=10;
				quantityMinMaxCoef[]={0.5,1};
				transferToolDamageCoef=1;
			};
			class ObtainedGuts
			{
				item="SmallGuts";
				count=1;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.6,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\turkey\geb_turkey_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\turkey\geb_turkey.asi";
			startnode="Master_SM";
			skeletonName="geb_turkey_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Grazing1
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="BirdBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
			};
			class Sounds
			{
				class Call
				{
					soundSet="geb_Turkey_Gobble_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class Putt
				{
					soundSet="geb_Turkey_Putt_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class Cluck
				{
					soundSet="geb_Turkey_Cluck_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class Purr
				{
					soundSet="geb_Turkey_Purr_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class Flap
				{
					soundSet="geb_Turkey_Flap_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class Takeoff
				{
					soundSet="geb_Turkey_Takeoff_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class Scratch
				{
					soundSet="geb_Turkey_Dust_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class Dust
				{
					soundSet="geb_Turkey_Dust_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class Death
				{
					soundSet="geb_Turkey_Takeoff_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class Drum
				{
					soundSet="geb_Turkey_Drum_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.30000001,1,6.5};
		};
	};
	class geb_TurkeyMeat : ChickenBreastMeat
	{
		scope = 2;
		displayName = "$STR_TurkeyMeat";
		descriptionShort = "$STR_TurkeyMeatDesc";
		// the size of a hare's leg, the vanilla cut it stands for (tools/yields)
		varQuantityInit=250;
		varQuantityMax=250;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_breast_raw_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_dried_CO.paa",
			"dz\gear\food\data\meat_breast_burnt_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_breast_raw.rvmat",
			"dz\gear\food\data\meat_breast_baked.rvmat",
			"dz\gear\food\data\meat_breast_boiled.rvmat",
			"dz\gear\food\data\meat_breast_dried.rvmat",
			"dz\gear\food\data\meat_breast_burnt.rvmat",
			"dz\gear\food\data\meat_breast_rotten.rvmat"
		};
	};


	// geb_Mallard: the mallard, land duck and free duck (tools/duck/make_config.py)
	class geb_Mallard : AnimalBase
	{
		// the drake; its own skeleton and animations on the hen's AI (tools/duck). Walking about, grazing,
		// preening; a player too close and it springs into the air: its script swaps it for geb_MallardFree, which
		// flies off and lands on water or ground somewhere else (scripts/4_world/entities/geb_Mallard.c)
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_drake_ca.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_drake.rvmat"
		};
		displayName = "$STR_Mallard";
		descriptionShort = "$STR_MallardDesc";
		simulation = "dayzanimal";
		scope = 2;
		model = "\gebsanimals\data\fauna\mallard\geb_mallard.p3d";
		aiAgentTemplate = "geb_AmbientLife_Mallard";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 10;
					healthLevels[] =
					{
						{1, {}},
						{0.69999999, {}},
						{0.5, {}},
						{0.30000001, {}},
						{0, {}}
					};
				};
				class Blood
				{
					hitpoints = 5000;
				};
				class Shock
				{
					hitpoints = 100;
				};
			};
		};
		// a mallard weighs 1-1.3 kg, about 60 % of vanilla's 2 kg chicken (2 breasts of 125 g, 10 feathers, a bone):
		// two breasts of up to 100 g, 6 feathers, a little of the small guts and a small bone
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "geb_MallardMeat";
				count = 2;
				quantityMinMaxCoef[] = {0.6, 1};
			};
			class ObtainedFeathers
			{
				item = "ChickenFeather";
				count = 6;
				quantityMinMaxCoef[] = {0.5, 1};
				transferToolDamageCoef = 1;
			};
			class ObtainedGuts
			{
				item = "SmallGuts";
				count = 1;
				quantityMinMaxCoef[] = {0.3, 0.5};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 1;
				quantityMinMaxCoef[] = {0.15, 0.25};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.3;
				};
			};
		};
		class enfanimsys
		{
			meshObject = "gebsanimals\data\fauna\mallard\geb_mallard_skeleton.xob";
			graphname = "dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance = "gebsanimals\data\fauna\mallard\geb_mallard.asi";
			startnode = "Master_SM";
			skeletonName = "geb_mallard_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 4;
				};
				class Grazing1
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 9;
				};
				class Grazing2
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 10;
				};
				class Bodyfall
				{
					soundLookupTable = "BirdBodyfall_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] =
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id = 11;
				};
			};
			class Sounds
			{
				class Quack
				{
					soundSet = "geb_Mallard_Quack_SoundSet";
					noise = "DeerRoarNoise";
					id = 1;
				};
				class Alarm
				{
					soundSet = "geb_Mallard_Alarm_SoundSet";
					noise = "DeerRoarNoise";
					id = 2;
				};
				class Flap
				{
					soundSet = "BirdFlapping_short_SoundSet";
					noise = "DeerRoarNoise";
					id = 4;
				};
				class Chatter
				{
					soundSet = "geb_Mallard_Chatter_SoundSet";
					noise = "DeerRoarNoise";
					id = 5;
				};
				class Death
				{
					soundSet = "geb_Mallard_Alarm_SoundSet";
					noise = "DeerRoarNoise";
					id = 21;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping = 1;
			movementSpeedMapping[] = { 0,0.40000001,1.6,2.2 };
		};
	};
	class geb_MallardHen : geb_Mallard
	{
		// the hen: the same duck in the hen's mottled brown
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_hen_ca.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_hen.rvmat"
		};
		displayName = "$STR_MallardHen";
		descriptionShort = "$STR_MallardHenDesc";
	};
	class geb_MallardFree : Inventory_Base
	{
		// the drake off the AI: swimming, flying, falling, moved by its script (geb_Mallard.c); nobody can pick it
		// up. Never seen: a 2 mm speck of its own (build_net.py), as the sea lion's swimmer is; each client draws a
		// local geb_MallardFreeLook instead, placed and posed every frame (a networked item moved on a client did
		// not move, Cole's first test). Until his second retest it wore geb_mallard_free.p3d with no texture and no
		// animation sources, and the look on the same model never moved its wings. This one carries the segment to
		// the clients and keeps the duck in their network range. Shot dead it falls, and once on land (it drifts
		// ashore from the water) it becomes a dead geb_Mallard to skin. Scope 1: only script makes it (a flushed
		// geb_Mallard, the spawner), so admin lists and the economy show the land duck instead
		scope = 1;
		displayName = "$STR_Mallard";
		descriptionShort = "$STR_MallardDesc";
		model = "\gebsanimals\data\fauna\mallard\geb_mallard_net.p3d";
		hiddenSelections[] =
		{
			"camo"
		};
		weight = 1200;
		itemSize[] = {1, 1};
		itemBehaviour = 0;
		canBeDigged = 0;
		carveNavmesh = 0;
		inventorySlot[] = {};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 10;
					healthLevels[] =
					{
						{1, {}},
						{0.69999999, {}},
						{0.5, {}},
						{0.30000001, {}},
						{0, {}}
					};
				};
				class Blood
				{
					hitpoints = 5000;
				};
				class Shock
				{
					hitpoints = 100;
				};
			};
		};
	};
	class geb_MallardHenFree : geb_MallardFree
	{
		displayName = "$STR_MallardHen";
		descriptionShort = "$STR_MallardHenDesc";
	};
	class geb_MallardFreeLook : Inventory_Base
	{
		// what a client sees of a free drake: a local object, made, placed and posed every frame by its
		// geb_MallardFree. Its bones turn on these user sources (model.cfg: phase (value - lo) / (hi - lo),
		// tools/duck/build_model.py FREE_RANGES)
		scope = 1;
		displayName = "$STR_Mallard";
		descriptionShort = "$STR_MallardDesc";
		model = "\gebsanimals\data\fauna\mallard\geb_mallard_free.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_drake_ca.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_drake.rvmat"
		};
		weight = 1200;
		itemSize[] = {5, 5};
		itemBehaviour = 0;
		canBeDigged = 0;
		carveNavmesh = 0;
		inventorySlot[] = {};
		class AnimationSources
		{
			class flap
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
			class hide
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 1.000000;
			};
			class sink
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.000000;
			};
			class neck
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.333333;
			};
			class head
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.666667;
			};
			class legs_l
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
			class legs_r
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
			class toes_l
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
			class toes_r
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
			class tail
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0.500000;
			};
		};
	};
	class geb_MallardHenFreeLook : geb_MallardFreeLook
	{
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_hen_ca.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\mallard\mallard_hen.rvmat"
		};
		displayName = "$STR_MallardHen";
		descriptionShort = "$STR_MallardHenDesc";
	};
	class geb_MallardMeat : ChickenBreastMeat
	{
		scope = 2;
		displayName = "$STR_MallardMeat";
		descriptionShort = "$STR_MallardMeatDesc";
		// a mallard's breast, darker meat: up to 100 g (a chicken breast is 125 g)
		varQuantityInit = 100;
		varQuantityMax = 100;
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_breast_raw_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_dried_CO.paa",
			"dz\gear\food\data\meat_breast_burnt_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_breast_raw.rvmat",
			"dz\gear\food\data\meat_breast_baked.rvmat",
			"dz\gear\food\data\meat_breast_boiled.rvmat",
			"dz\gear\food\data\meat_breast_dried.rvmat",
			"dz\gear\food\data\meat_breast_burnt.rvmat",
			"dz\gear\food\data\meat_breast_rotten.rvmat"
		};
	};
	// end geb_Mallard

	//Chicken Skeleton
	class geb_Peacock : AnimalBase
	{
		// rebuilt with its own skeleton, feathers, clips and sounds on the vanilla hen's graph, and a peacock's AI
		// (tools/peacock, make_config.py); the body is in camo, the feather cards carry their own texture
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\peacock\peacock_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\peacock\peacock.rvmat"
		};
		displayName = "$STR_Peacock";
		descriptionShort = "$STR_PeacockDesc";
		simulation = "dayzanimal";
		scope = 2;
		model="\gebsanimals\data\fauna\peacock\geb_peacock.p3d";
		aiAgentTemplate="geb_AmbientLife_Peacock";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=25;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=7.5;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15;
					class Health: Health
					{
						hitpoints=12.5;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=25;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=25;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=20;
						transferToGlobalCoef=0.6;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_PeacockMeat";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedFeathers
			{
				item="ChickenFeather";
				count=10;
				quantityMinMaxCoef[]={0.5,1};
				transferToolDamageCoef=1;
			};
			class ObtainedGuts
			{
				item="SmallGuts";
				count=1;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.2,0.3};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\peacock\geb_peacock_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\peacock\geb_peacock.asi";
			startnode="Master_SM";
			skeletonName="geb_peacock_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="BirdWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Grazing1
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="BirdGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="BirdBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
			};
			class Sounds
			{
				class Call
				{
					soundSet="geb_Peacock_Call_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class Honk
				{
					soundSet="geb_Peacock_Honk_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class Rattle
				{
					soundSet="geb_Peacock_Rattle_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class Peck
				{
					soundSet="geb_Peacock_Peck_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class Flap
				{
					soundSet="geb_Peacock_Flap_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class Takeoff
				{
					soundSet="geb_Peacock_Takeoff_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class Ruffle
				{
					soundSet="geb_Peacock_Ruffle_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class Death
				{
					soundSet="geb_Peacock_Death_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.34999999,0.80000001,4.4000001};
		};
	};
	class geb_PeacockMeat : ChickenBreastMeat
	{
		scope = 2;
		displayName = "$STR_PeacockMeat";
		descriptionShort = "$STR_PeacockMeatDesc";
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_breast_raw_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_baked_CO.paa",
			"dz\gear\food\data\meat_breast_dried_CO.paa",
			"dz\gear\food\data\meat_breast_burnt_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_breast_raw.rvmat",
			"dz\gear\food\data\meat_breast_baked.rvmat",
			"dz\gear\food\data\meat_breast_boiled.rvmat",
			"dz\gear\food\data\meat_breast_dried.rvmat",
			"dz\gear\food\data\meat_breast_burnt.rvmat",
			"dz\gear\food\data\meat_breast_rotten.rvmat"
		};
	};


	//Bear Skeleton
	class geb_Blackbear: Animal_UrsusArctos
	{
		// an American black bear: vanilla's brown bear at 0.75 (scripts), its own coat, a shy AI and huffs (tools/bears)
		// body_injury = the body, flags = the fur cards (vanilla bear); materials in the same order
		scope=2;
		displayName="$STR_BlackBear";
		descriptionShort="$STR_BlackBearDesc";
		hiddenSelections[]=
		{
			"body_injury",
			"flags"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\blackbear_co.paa",
			"\gebsanimals\data\fauna\bears\ursus_arctos\blackfurry_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"dz\animals_bliss\ursus_arctos\data\ursus_arctor.rvmat",
			"\gebsanimals\data\fauna\bears\ursus_arctos\blackbear_fur.rvmat"
		};
		aiAgentTemplate="geb_BlackBear";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=450;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=3500;
				};
				class Shock
				{
					hitpoints=3500;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=140;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=5000;
					};
					class Shock: Health
					{
						hitpoints=5000;
					};
					class ArmorType
					{
						class Melee
						{
							class Health
							{
								damage=0.50999999;
							};
						};
						class Projectile: Melee
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
						class FragGrenade: Melee
						{
						};
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					class Health
					{
						hitpoints=170;
						transferToGlobalCoef=1;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
						class Projectile: Projectile
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=225;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=280;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=110;
						transferToGlobalCoef=0;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedHead
			{
				item="geb_Headdress_BlackBear";
				count=1;
				itemZones[]={"Zone_Head"};
				countByZone[]={1};
				transferPartDamageCoef=1;
			};
			class ObtainedSteaks
			{
				item="BearSteakMeat";
				count=12;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={6,6};
				quantityMinMaxCoef[]={0.7,1};
			};
			class ObtainedPelt
			{
				item="geb_BlackbearPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=2;
				quantityMinMaxCoef[]={0.2,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=3;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=3;
				quantityMinMaxCoef[]={0.3,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawMediumBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawMediumSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawMediumRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawMediumRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawMediumStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawMediumStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawMediumStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawMediumJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawMediumImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class BearAttack
				{
					soundSet="BearAttack_SoundSet";
					noise="WolfRoarNoise";
					id=21;
				};
				class BearBreath
				{
					soundSet="BearBreath_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class BearGrowl
				{
					soundSet="BearGrowl_SoundSet";
					noise="WolfRoarNoise";
					id=2;
				};
				class BearMumble
				{
					soundSet="BearMumble_SoundSet";
					noise="WolfRoarNoise";
					id=3;
				};
				class BearRoar
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=4;
				};
				class BearRoarShort
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=12;
				};
				class BearSigh
				{
					soundSet="BearSigh_SoundSet";
					noise="WolfRoarNoise";
					id=5;
				};
				class BearSighLong
				{
					soundSet="BearSighLong_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class BearSighShort
				{
					soundSet="BearSighShort_SoundSet";
					noise="WolfRoarNoise";
					id=7;
				};
				class BearSnarl
				{
					soundSet="geb_BlackBear_Pop_SoundSet";
					noise="WolfRoarNoise";
					id=8;
				};
				class BearSnarlLong
				{
					soundSet="geb_BlackBear_Pop_SoundSet";
					noise="WolfRoarNoise";
					id=9;
				};
				class BearSnort
				{
					soundSet="BearSnort_SoundSet";
					noise="WolfRoarNoise";
					id=10;
				};
				class BearGrowl_1
				{
					soundSet="BearGrowl_1_SoundSet";
					noise="WolfRoarNoise";
					id=11;
				};
				class BearGrowl_3
				{
					soundSet="BearGrowl_3_SoundSet";
					noise="WolfRoarNoise";
					id=13;
				};
				class BearGrowl_4
				{
					soundSet="BearGrowl_4_SoundSet";
					noise="WolfRoarNoise";
					id=14;
				};
				class BearGrowl_5
				{
					soundSet="BearGrowl_5_SoundSet";
					noise="WolfRoarNoise";
					id=15;
				};
				class BearGrowl_6
				{
					soundSet="BearGrowl_6_SoundSet";
					noise="WolfRoarNoise";
					id=16;
				};
				class BearGrowl_7
				{
					soundSet="BearGrowl_7_SoundSet";
					noise="WolfRoarNoise";
					id=17;
				};
				class BearGrowl_8
				{
					soundSet="BearGrowl_8_SoundSet";
					noise="WolfRoarNoise";
					id=18;
				};
				class BearGrowl_9
				{
					soundSet="BearGrowl_9_SoundSet";
					noise="WolfRoarNoise";
					id=19;
				};
				class BearGrowl_10
				{
					soundSet="BearGrowl_10_SoundSet";
					noise="WolfRoarNoise";
					id=20;
				};
				class BearGrowl_12
				{
					soundSet="BearGrowl_12_SoundSet";
					noise="WolfRoarNoise";
					id=22;
				};
				class BearGrowl_13
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=23;
				};
				class BearRoar_1
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=24;
				};
				class BearRoar_2
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=25;
				};
				class BearRoar_3
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=26;
				};
				class BearRoar_5
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=27;
				};
				class BearRoar_6
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=28;
				};
				class BearRoar_7
				{
					soundSet="geb_BlackBear_Huff_SoundSet";
					noise="WolfRoarNoise";
					id=29;
				};
				class BearSighLong_0
				{
					soundSet="BearSighLong_0_SoundSet";
					noise="WolfRoarNoise";
					id=30;
				};
				class BearSighLong_1
				{
					soundSet="BearSighLong_1_SoundSet";
					noise="WolfRoarNoise";
					id=31;
				};
				class BearSighLong_2
				{
					soundSet="BearSighLong_2_SoundSet";
					noise="WolfRoarNoise";
					id=32;
				};
				class BearSnarlLong_0
				{
					soundSet="geb_BlackBear_Pop_SoundSet";
					noise="WolfRoarNoise";
					id=33;
				};
				class BearSnarlLong_1
				{
					soundSet="geb_BlackBear_Pop_SoundSet";
					noise="WolfRoarNoise";
					id=34;
				};
				class BearSnarlLong_2
				{
					soundSet="geb_BlackBear_Pop_SoundSet";
					noise="WolfRoarNoise";
					id=35;
				};
			};
			class Damages
			{
				class BearBiteDamage
				{
					damage="geb_BlackBearBiteDamage";
					id=1;
				};
				class BearLeftPawDamage
				{
					damage="geb_BlackBearLeftPawDamage";
					id=2;
				};
				class BearRightPawDamage
				{
					damage="geb_BlackBearRightPawDamage";
					id=3;
				};
				class BearBiteDamageIntimidate
				{
					damage="geb_BlackBearBiteDamageIntimidate";
					id=11;
				};
				class BearLeftPawDamageIntimidate
				{
					damage="geb_BlackBearLeftPawDamageIntimidate";
					id=12;
				};
				class BearRightPawDamageIntimidate
				{
					damage="geb_BlackBearRightPawDamageIntimidate";
					id=13;
				};
			};
		};
	};
	class geb_Polarbear: Animal_UrsusArctos
	{
		// a polar bear: vanilla's brown bear at 1.12 (scripts), its own coat, a bold, stalking AI (tools/bears)
		// body_injury = the body, flags = the fur cards (vanilla bear); materials in the same order
		scope=2;
		displayName="$STR_PolarBear";
		descriptionShort="$STR_PolarBearDesc";
		hiddenSelections[]=
		{
			"body_injury",
			"flags"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\polarbear_co.paa",
			"\gebsanimals\data\fauna\bears\ursus_arctos\polarfurry_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"dz\animals_bliss\ursus_arctos\data\ursus_arctor.rvmat",
			"\gebsanimals\data\fauna\bears\ursus_arctos\polarbear_fur.rvmat"
		};
		aiAgentTemplate="geb_PolarBear";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=950;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=6000;
				};
				class Shock
				{
					hitpoints=6000;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=300;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=5000;
					};
					class Shock: Health
					{
						hitpoints=5000;
					};
					class ArmorType
					{
						class Melee
						{
							class Health
							{
								damage=0.50999999;
							};
						};
						class Projectile: Melee
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
						class FragGrenade: Melee
						{
						};
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					class Health
					{
						hitpoints=360;
						transferToGlobalCoef=1;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
						class Projectile: Projectile
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=480;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=600;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=240;
						transferToGlobalCoef=0;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedHead
			{
				item="geb_Headdress_PolarBear";
				count=1;
				itemZones[]={"Zone_Head"};
				countByZone[]={1};
				transferPartDamageCoef=1;
			};
			class ObtainedSteaks
			{
				item="BearSteakMeat";
				count=24;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={12,12};
				quantityMinMaxCoef[]={0.7,1};
			};
			class ObtainedPelt
			{
				item="geb_PolarbearPelt";
				count=2;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=3;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=5;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=5;
				quantityMinMaxCoef[]={0.3,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawBigBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawBigSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawBigRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawBigRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawBigStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawBigStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawBigStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawBigJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawBigImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class BearAttack
				{
					soundSet="BearAttack_SoundSet";
					noise="WolfRoarNoise";
					id=21;
				};
				class BearBreath
				{
					soundSet="BearBreath_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class BearGrowl
				{
					soundSet="BearGrowl_SoundSet";
					noise="WolfRoarNoise";
					id=2;
				};
				class BearMumble
				{
					soundSet="BearMumble_SoundSet";
					noise="WolfRoarNoise";
					id=3;
				};
				class BearRoar
				{
					soundSet="BearRoar_SoundSet";
					noise="WolfRoarNoise";
					id=4;
				};
				class BearRoarShort
				{
					soundSet="BearRoarShort_SoundSet";
					noise="WolfRoarNoise";
					id=12;
				};
				class BearSigh
				{
					soundSet="BearSigh_SoundSet";
					noise="WolfRoarNoise";
					id=5;
				};
				class BearSighLong
				{
					soundSet="BearSighLong_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class BearSighShort
				{
					soundSet="BearSighShort_SoundSet";
					noise="WolfRoarNoise";
					id=7;
				};
				class BearSnarl
				{
					soundSet="BearSnarl_SoundSet";
					noise="WolfRoarNoise";
					id=8;
				};
				class BearSnarlLong
				{
					soundSet="BearSnarlLong_SoundSet";
					noise="WolfRoarNoise";
					id=9;
				};
				class BearSnort
				{
					soundSet="BearSnort_SoundSet";
					noise="WolfRoarNoise";
					id=10;
				};
				class BearGrowl_1
				{
					soundSet="BearGrowl_1_SoundSet";
					noise="WolfRoarNoise";
					id=11;
				};
				class BearGrowl_3
				{
					soundSet="BearGrowl_3_SoundSet";
					noise="WolfRoarNoise";
					id=13;
				};
				class BearGrowl_4
				{
					soundSet="BearGrowl_4_SoundSet";
					noise="WolfRoarNoise";
					id=14;
				};
				class BearGrowl_5
				{
					soundSet="BearGrowl_5_SoundSet";
					noise="WolfRoarNoise";
					id=15;
				};
				class BearGrowl_6
				{
					soundSet="BearGrowl_6_SoundSet";
					noise="WolfRoarNoise";
					id=16;
				};
				class BearGrowl_7
				{
					soundSet="BearGrowl_7_SoundSet";
					noise="WolfRoarNoise";
					id=17;
				};
				class BearGrowl_8
				{
					soundSet="BearGrowl_8_SoundSet";
					noise="WolfRoarNoise";
					id=18;
				};
				class BearGrowl_9
				{
					soundSet="BearGrowl_9_SoundSet";
					noise="WolfRoarNoise";
					id=19;
				};
				class BearGrowl_10
				{
					soundSet="BearGrowl_10_SoundSet";
					noise="WolfRoarNoise";
					id=20;
				};
				class BearGrowl_12
				{
					soundSet="BearGrowl_12_SoundSet";
					noise="WolfRoarNoise";
					id=22;
				};
				class BearGrowl_13
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=23;
				};
				class BearRoar_1
				{
					soundSet="BearRoar_1_SoundSet";
					noise="WolfRoarNoise";
					id=24;
				};
				class BearRoar_2
				{
					soundSet="BearRoar_2_SoundSet";
					noise="WolfRoarNoise";
					id=25;
				};
				class BearRoar_3
				{
					soundSet="BearRoar_3_SoundSet";
					noise="WolfRoarNoise";
					id=26;
				};
				class BearRoar_5
				{
					soundSet="BearRoar_5_SoundSet";
					noise="WolfRoarNoise";
					id=27;
				};
				class BearRoar_6
				{
					soundSet="BearRoar_6_SoundSet";
					noise="WolfRoarNoise";
					id=28;
				};
				class BearRoar_7
				{
					soundSet="BearRoar_7_SoundSet";
					noise="WolfRoarNoise";
					id=29;
				};
				class BearSighLong_0
				{
					soundSet="BearSighLong_0_SoundSet";
					noise="WolfRoarNoise";
					id=30;
				};
				class BearSighLong_1
				{
					soundSet="BearSighLong_1_SoundSet";
					noise="WolfRoarNoise";
					id=31;
				};
				class BearSighLong_2
				{
					soundSet="BearSighLong_2_SoundSet";
					noise="WolfRoarNoise";
					id=32;
				};
				class BearSnarlLong_0
				{
					soundSet="BearSnarlLong_0_SoundSet";
					noise="WolfRoarNoise";
					id=33;
				};
				class BearSnarlLong_1
				{
					soundSet="BearSnarlLong_1_SoundSet";
					noise="WolfRoarNoise";
					id=34;
				};
				class BearSnarlLong_2
				{
					soundSet="BearSnarlLong_2_SoundSet";
					noise="WolfRoarNoise";
					id=35;
				};
			};
			class Damages
			{
				class BearBiteDamage
				{
					damage="geb_PolarBearBiteDamage";
					id=1;
				};
				class BearLeftPawDamage
				{
					damage="geb_PolarBearLeftPawDamage";
					id=2;
				};
				class BearRightPawDamage
				{
					damage="geb_PolarBearRightPawDamage";
					id=3;
				};
				class BearBiteDamageIntimidate
				{
					damage="geb_PolarBearBiteDamageIntimidate";
					id=11;
				};
				class BearLeftPawDamageIntimidate
				{
					damage="geb_PolarBearLeftPawDamageIntimidate";
					id=12;
				};
				class BearRightPawDamageIntimidate
				{
					damage="geb_PolarBearRightPawDamageIntimidate";
					id=13;
				};
			};
		};
	};
	class geb_Pandabear: Animal_UrsusArctos
	{
		// a giant panda: vanilla's brown bear at 0.70 (scripts), its own coat, a docile AI and bleats (tools/bears)
		// body_injury = the body, flags = the fur cards (vanilla bear); materials in the same order
		scope=2;
		displayName="$STR_PandaBear";
		descriptionShort="$STR_PandaBearDesc";
		hiddenSelections[]=
		{
			"body_injury",
			"flags"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\panda_co.paa",
			"dz\animals_bliss\ursus_arctos\data\furry_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"dz\animals_bliss\ursus_arctos\data\ursus_arctor.rvmat",
			"\gebsanimals\data\fauna\bears\ursus_arctos\panda_fur.rvmat"
		};
		aiAgentTemplate="geb_PandaBear";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=400;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=3000;
				};
				class Shock
				{
					hitpoints=3000;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=125;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=5000;
					};
					class Shock: Health
					{
						hitpoints=5000;
					};
					class ArmorType
					{
						class Melee
						{
							class Health
							{
								damage=0.50999999;
							};
						};
						class Projectile: Melee
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
						class FragGrenade: Melee
						{
						};
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					class Health
					{
						hitpoints=150;
						transferToGlobalCoef=1;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
						class Projectile: Projectile
						{
							class Health: Health
							{
								damage=0.25;
							};
						};
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=200;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=250;
					};
					class ArmorType: ArmorType
					{
						class Melee: Melee
						{
							class Health: Health
							{
								damage=0.15000001;
							};
						};
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.0099999998;
					class Health: Health
					{
						hitpoints=100;
						transferToGlobalCoef=0;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedHead
			{
				item="geb_Headdress_Panda";
				count=1;
				itemZones[]={"Zone_Head"};
				countByZone[]={1};
				transferPartDamageCoef=1;
			};
			class ObtainedSteaks
			{
				item="BearSteakMeat";
				count=10;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={5,5};
				quantityMinMaxCoef[]={0.7,1};
			};
			class ObtainedPelt
			{
				item="geb_PandabearPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.2,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=3;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=3;
				quantityMinMaxCoef[]={0.3,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawMediumBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawMediumSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawMediumRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawMediumRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawMediumStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawMediumStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawMediumStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawMediumJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawMediumImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class BearAttack
				{
					soundSet="BearAttack_SoundSet";
					noise="WolfRoarNoise";
					id=21;
				};
				class BearBreath
				{
					soundSet="BearBreath_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class BearGrowl
				{
					soundSet="BearGrowl_SoundSet";
					noise="WolfRoarNoise";
					id=2;
				};
				class BearMumble
				{
					soundSet="geb_Panda_Bleat_SoundSet";
					noise="WolfRoarNoise";
					id=3;
				};
				class BearRoar
				{
					soundSet="BearGrowl_3_SoundSet";
					noise="WolfRoarNoise";
					id=4;
				};
				class BearRoarShort
				{
					soundSet="BearGrowl_5_SoundSet";
					noise="WolfRoarNoise";
					id=12;
				};
				class BearSigh
				{
					soundSet="BearSigh_SoundSet";
					noise="WolfRoarNoise";
					id=5;
				};
				class BearSighLong
				{
					soundSet="geb_Panda_Bleat_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class BearSighShort
				{
					soundSet="BearSighShort_SoundSet";
					noise="WolfRoarNoise";
					id=7;
				};
				class BearSnarl
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=8;
				};
				class BearSnarlLong
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=9;
				};
				class BearSnort
				{
					soundSet="BearSnort_SoundSet";
					noise="WolfRoarNoise";
					id=10;
				};
				class BearGrowl_1
				{
					soundSet="BearGrowl_1_SoundSet";
					noise="WolfRoarNoise";
					id=11;
				};
				class BearGrowl_3
				{
					soundSet="BearGrowl_3_SoundSet";
					noise="WolfRoarNoise";
					id=13;
				};
				class BearGrowl_4
				{
					soundSet="BearGrowl_4_SoundSet";
					noise="WolfRoarNoise";
					id=14;
				};
				class BearGrowl_5
				{
					soundSet="BearGrowl_5_SoundSet";
					noise="WolfRoarNoise";
					id=15;
				};
				class BearGrowl_6
				{
					soundSet="BearGrowl_6_SoundSet";
					noise="WolfRoarNoise";
					id=16;
				};
				class BearGrowl_7
				{
					soundSet="BearGrowl_7_SoundSet";
					noise="WolfRoarNoise";
					id=17;
				};
				class BearGrowl_8
				{
					soundSet="BearGrowl_8_SoundSet";
					noise="WolfRoarNoise";
					id=18;
				};
				class BearGrowl_9
				{
					soundSet="BearGrowl_9_SoundSet";
					noise="WolfRoarNoise";
					id=19;
				};
				class BearGrowl_10
				{
					soundSet="BearGrowl_10_SoundSet";
					noise="WolfRoarNoise";
					id=20;
				};
				class BearGrowl_12
				{
					soundSet="BearGrowl_12_SoundSet";
					noise="WolfRoarNoise";
					id=22;
				};
				class BearGrowl_13
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=23;
				};
				class BearRoar_1
				{
					soundSet="BearGrowl_6_SoundSet";
					noise="WolfRoarNoise";
					id=24;
				};
				class BearRoar_2
				{
					soundSet="BearGrowl_7_SoundSet";
					noise="WolfRoarNoise";
					id=25;
				};
				class BearRoar_3
				{
					soundSet="BearGrowl_8_SoundSet";
					noise="WolfRoarNoise";
					id=26;
				};
				class BearRoar_5
				{
					soundSet="BearGrowl_9_SoundSet";
					noise="WolfRoarNoise";
					id=27;
				};
				class BearRoar_6
				{
					soundSet="BearGrowl_10_SoundSet";
					noise="WolfRoarNoise";
					id=28;
				};
				class BearRoar_7
				{
					soundSet="BearGrowl_12_SoundSet";
					noise="WolfRoarNoise";
					id=29;
				};
				class BearSighLong_0
				{
					soundSet="geb_Panda_Bleat_SoundSet";
					noise="WolfRoarNoise";
					id=30;
				};
				class BearSighLong_1
				{
					soundSet="geb_Panda_Bleat_SoundSet";
					noise="WolfRoarNoise";
					id=31;
				};
				class BearSighLong_2
				{
					soundSet="geb_Panda_Bleat_SoundSet";
					noise="WolfRoarNoise";
					id=32;
				};
				class BearSnarlLong_0
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=33;
				};
				class BearSnarlLong_1
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=34;
				};
				class BearSnarlLong_2
				{
					soundSet="BearGrowl_13_SoundSet";
					noise="WolfRoarNoise";
					id=35;
				};
			};
			class Damages
			{
				class BearBiteDamage
				{
					damage="geb_PandaBearBiteDamage";
					id=1;
				};
				class BearLeftPawDamage
				{
					damage="geb_PandaBearLeftPawDamage";
					id=2;
				};
				class BearRightPawDamage
				{
					damage="geb_PandaBearRightPawDamage";
					id=3;
				};
				class BearBiteDamageIntimidate
				{
					damage="geb_PandaBearBiteDamageIntimidate";
					id=11;
				};
				class BearLeftPawDamageIntimidate
				{
					damage="geb_PandaBearLeftPawDamageIntimidate";
					id=12;
				};
				class BearRightPawDamageIntimidate
				{
					damage="geb_PandaBearRightPawDamageIntimidate";
					id=13;
				};
			};
		};
	};

	// the raccoon: its own skeleton on the red fox's ambient AI (tools/raccoon)
	class geb_Racoon : AnimalBase
	{
		// rebuilt with its own skeleton, clips and sounds on the red fox's AmbientLife graph (tools/raccoon);
		// every body face is in camo, the fur cards (camohair) keep their own material
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\racoon\racoon_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\racoon\racoon.rvmat"
		};
		displayName = "$STR_Racoon";
		descriptionShort = "$STR_RacoonDesc";
		simulation = "dayzanimal";
		scope = 2;

		model = "\gebsanimals\data\fauna\racoon\geb_racoon.p3d";
		aiAgentTemplate = "geb_Raccoon";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=60;
					healthLevels[] =
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints = 100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[] =
					{
						"Zone_Head"
					};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.15000001;
					canBleed = 0;
					class Health
					{
						hitpoints=35;
						transferToGlobalCoef = 1;
					};
					class Blood : Health
					{
						hitpoints = 0;
					};
					class Shock : Health
					{
						hitpoints = 0;
					};
				};
				class Zone_Neck : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Neck"
					};
					transferToZonesNames[] =
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.2 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=40;
					};
				};
				class Zone_Chest : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Chest"
					};
					transferToZonesNames[] =
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=50;
					};
				};
				class Zone_Belly : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Belly"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=50;
					};
				};
				class Zone_Spine : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Spine"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.1,0.1,0.1 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=45;
					};
				};
				class Zone_Pelvis : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[] =
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[] = { 0.15000001,0.15000001 };
					fatalInjuryCoef = 0.050000001;
					class Health : Health
					{
						hitpoints=55;
					};
				};
				class Zone_Legs : Zone_Head
				{
					componentNames[] =
					{
						"Zone_Legs"
					};
					transferToZonesNames[] =
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[] = { 0.1,0.1,0.1 };
					fatalInjuryCoef = 0;
					class Health : Health
					{
						hitpoints=30;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_RacoonMeat";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="geb_RacoonPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedTail
			{
				item="geb_RacoonTail";
				count=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.4,0.8};
			};
			class ObtainedGuts
			{
				item="SmallGuts";
				count=1;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.6,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\racoon\geb_racoon_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\racoon\geb_racoon.asi";
			startnode="Master_SM";
			skeletonName="geb_racoon_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawMediumBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawMediumSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawMediumRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawMediumRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawMediumStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawMediumStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawMediumStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawMediumJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawMediumImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class Raccoon_Alert
				{
					soundSet="geb_Racoon_Alert_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class Raccoon_Death
				{
					soundSet="geb_Racoon_Death_SoundSet";
					noise="WolfRoarNoise";
					id=2;
				};
				class Raccoon_Eat
				{
					soundSet="geb_Racoon_Eat_SoundSet";
					noise="WolfStepNoise";
					id=3;
				};
				class Raccoon_Chitter
				{
					soundSet="geb_Racoon_Chitter_SoundSet";
					noise="WolfStepNoise";
					id=4;
				};
				class Raccoon_Purr
				{
					soundSet="geb_Racoon_Purr_SoundSet";
					noise="WolfStepNoise";
					id=5;
				};
				class Raccoon_Flee
				{
					soundSet="geb_Racoon_Flee_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class Raccoon_Shake
				{
					soundSet="geb_Racoon_Shake_SoundSet";
					noise="WolfStepNoise";
					id=7;
				};
				class Raccoon_Sniff
				{
					soundSet="geb_Racoon_Sniff_SoundSet";
					noise="WolfStepNoise";
					id=8;
				};
				class Raccoon_Scratch
				{
					soundSet="geb_Racoon_Scratch_SoundSet";
					noise="WolfStepNoise";
					id=9;
				};
				class Raccoon_Rustle
				{
					soundSet="geb_Racoon_Rustle_SoundSet";
					noise="WolfStepNoise";
					id=10;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="WolfBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.80000001,3,6.5};
		};
	};
	class geb_RacoonMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_RacoonMeat";
		descriptionShort = "$STR_RacoonMeatDesc";
		// the size of a fox steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=130;
		varQuantityMax=130;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_RacoonPelt: BearPelt
	{
		scope=2;
		displayName="$STR_RacoonPelt";
		descriptionShort="$STR_RacoonPeltDesc";
		// a fox's size, not a bear's
		weight=1500;
		itemSize[]={4,3};
		peltGain=2;
		leatherYield=2;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\racoon\racoonpelt.paa"
		};
	};
	class geb_RacoonTail: Inventory_Base
	{
		scope=2;
		displayName="$STR_RacoonTail";
		descriptionShort="$STR_RacoonTailDesc";
		// a fur tail: not a pelt, so it no longer tans into leather
		weight=300;
		itemSize[]={4,1};
		model = "\gebsanimals\data\fauna\racoon\geb_racoontail.p3d";
	};

	class Clothing_Base;
	class geb_RacoonSkinCap: Clothing_Base
	{
		descriptionShort="$STR_RacoonSkinCapDesc";
		displayName="$STR_RacoonSkinCap";
		scope=2;
		model = "\gebsanimals\data\fauna\racoon\geb_racoonskincap_g.p3d";
		repairableWithKits[]={2,3,5,8};
		repairCosts[]={25,25,25,25};
		rotationFlags=2;
		inventorySlot="Headgear";
		simulation="clothing";
		vehicleClass="Clothing";
		itemInfo[]=
		{
			"Clothing",
			"Headgear"
		};
		weight=300;
		itemSize[]={3,2};
		absorbency=0;
		heatIsolation=0.44999999;
		noMask=0;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100;
					healthLevels[]=
					{
						{1,{"gebsanimals\data\fauna\racoon\racoonskincap.rvmat"}},
						{0.69999999,{"gebsanimals\data\fauna\racoon\racoonskincap.rvmat"}},
						{0.5,{"gebsanimals\data\fauna\racoon\racoonskincap_damage.rvmat"}},
						{0.30000001,{"gebsanimals\data\fauna\racoon\racoonskincap_damage.rvmat"}},
						{0,{"gebsanimals\data\fauna\racoon\racoonskincap_destruct.rvmat"}}
					};
				};
			};
		};
		class ClothingTypes
		{
			male="\gebsanimals\data\fauna\racoon\geb_racoonskincap_m.p3d";
			female="\gebsanimals\data\fauna\racoon\geb_racoonskincap_f.p3d";
		};
	};

	// geb_Cheetah: its own skeleton, clips and AI (tools/cheetah/make_config.py)
	class geb_Cheetah: AnimalBase
	{
		// its own skeleton and clips on the wolf's graph, its own AI (data/fauna/cheetah/config.cpp); every body
		// face is in camo
		scope=2;
		displayName="$STR_Cheetah";
		descriptionShort="$STR_CheetahDesc";
		model="\gebsanimals\data\fauna\cheetah\geb_cheetah.p3d";
		simulation="dayzanimal";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\cheetah\cheetah_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\cheetah\cheetah.rvmat"
		};
		DamageSphereAmmos[]=
		{
			"MeleeWolf"
		};
		aiAgentTemplate="geb_Cheetah";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=200;
					healthLevels[]=
					{

						{
							1,
							{}
						},

						{
							0.69999999,
							{}
						},

						{
							0.5,
							{}
						},

						{
							0.30000001,
							{}
						},

						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15000001;
					canBleed=0;
					class Health
					{
						hitpoints=120;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=100;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine_Front",
						"Zone_Spine_Back"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.050000001;
					class Health: Health
					{
						hitpoints=180;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs_Front",
						"Zone_Legs_Back"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=100;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_CheetahMeat";
				count=10;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={5,5};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="geb_CheetahPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=1;
				quantityMinMaxCoef[]={0.2,0.5};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=1;
				quantityMinMaxCoef[]={0.7,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\cheetah\geb_cheetah_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Wolf\Wolf_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\cheetah\geb_cheetah.asi";
			startnode="AlignToTerrain_Rot";
			skeletonName="geb_cheetah_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawMediumBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawMediumSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawMediumRest2standA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawMediumRest2standB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawMediumStand2restA_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawMediumStand2restB_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawMediumStand2restC_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=17;
				};
				class Jump
				{
					soundLookupTable="PawMediumJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawMediumImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CheetahChirp
				{
					soundSet="geb_Cheetah_Chirp_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class CheetahChurr
				{
					soundSet="geb_Cheetah_Churr_SoundSet";
					noise="WolfRoarNoise";
					id=2;
				};
				class CheetahPurr
				{
					soundSet="geb_Cheetah_Purr_SoundSet";
					noise="WolfStepNoise";
					id=3;
				};
				class CheetahGrowl
				{
					soundSet="geb_Cheetah_Growl_SoundSet";
					noise="WolfRoarNoise";
					id=4;
				};
				class CheetahHiss
				{
					soundSet="geb_Cheetah_Hiss_SoundSet";
					noise="WolfRoarNoise";
					id=5;
				};
				class CheetahSpit
				{
					soundSet="geb_Cheetah_Spit_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class CheetahMoan
				{
					soundSet="geb_Cheetah_Moan_SoundSet";
					noise="WolfRoarNoise";
					id=7;
				};
				class CheetahMeow
				{
					soundSet="geb_Cheetah_Meow_SoundSet";
					noise="WolfRoarNoise";
					id=8;
				};
				class CheetahPant
				{
					soundSet="geb_Cheetah_Pant_SoundSet";
					noise="WolfStepNoise";
					id=9;
				};
				class CheetahYawn
				{
					soundSet="geb_Cheetah_Yawn_SoundSet";
					noise="WolfStepNoise";
					id=10;
				};
				class CheetahSnarl
				{
					soundSet="geb_Cheetah_Snarl_SoundSet";
					noise="WolfRoarNoise";
					id=11;
				};
				class CheetahHurt
				{
					soundSet="geb_Cheetah_Hurt_SoundSet";
					noise="WolfRoarNoise";
					id=12;
				};
				class CheetahDeath
				{
					soundSet="geb_Cheetah_Death_SoundSet";
					noise="WolfRoarNoise";
					id=13;
				};
				class CheetahEat
				{
					soundSet="geb_Cheetah_Eat_SoundSet";
					noise="WolfStepNoise";
					id=14;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="geb_CheetahBiteDamage";
					id=1;
				};
				class BiteLow
				{
					damage="geb_CheetahLowBiteDamage";
					id=2;
				};
			};
		};
		class CommandMoveSettings
		{
			// graph speed levels 0-5 in m/s: walk 0.6 / 1.0 / 1.4, trot 4.5, gallop 4.5 / 12.25 / 20 (the clips'
			// own speeds; tools/cheetah/export_anms.SPEED)
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.6,1.4,4.5,20};
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_CheetahMeat : CowSteakMeat
	{
		scope = 2;
		displayName = "$STR_CheetahMeat";
		descriptionShort = "$STR_CheetahMeatDesc";
		// the size of a wolf steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		hiddenSelections[] =
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[] =
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_CheetahPelt: BearPelt
	{
		scope=2;
		displayName="$STR_CheetahPelt";
		descriptionShort="$STR_CheetahPeltDesc";
		// a wolf's size, not a bear's
		weight=5000;
		itemSize[]={5,3};
		peltGain=6;
		leatherYield=4;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\cheetah\cheetahpelt.paa"
		};
	};

	//Bears
	class geb_BlackbearPelt: BearPelt
	{
		scope=2;
		displayName="$STR_BlackbearPelt";
		descriptionShort="$STR_BlackbearPeltDesc";
		weight=9000;
		itemSize[]={7,4};
		peltGain=8;
		leatherYield=7;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\blackbear_pelt_co.paa"
		};
	};
	class geb_PolarbearPelt: BearPelt
	{
		scope=2;
		displayName="$STR_PolarbearPelt";
		descriptionShort="$STR_PolarbearPeltDesc";
		weight=18000;
		itemSize[]={8,4};
		peltGain=12;
		leatherYield=14;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\polarbear_pelt_co.paa"
		};
	};
	class geb_Headdress_BlackBear: Headdress_Bear
	{
		// vanilla's bear headdress in this bear's coat (tools/bears/headdress.py); its head when skinned
		scope=2;
		displayName="$STR_geb_Headdress_BlackBear";
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\headdress\blackbear_headdress_co.paa",
			"\gebsanimals\data\fauna\bears\headdress\blackbear_headdress_fur_ca.paa",
			"\gebsanimals\data\fauna\bears\headdress\blackbear_headdress_fur_ca.paa"
		};
	};
	class geb_Headdress_PolarBear: Headdress_Bear
	{
		// vanilla's bear headdress in this bear's coat (tools/bears/headdress.py); its head when skinned
		scope=2;
		displayName="$STR_geb_Headdress_PolarBear";
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\headdress\polarbear_headdress_co.paa",
			"\gebsanimals\data\fauna\bears\headdress\polarbear_headdress_fur_ca.paa",
			"\gebsanimals\data\fauna\bears\headdress\polarbear_headdress_fur_ca.paa"
		};
	};
	class geb_Headdress_Panda: Headdress_Bear
	{
		// vanilla's bear headdress in this bear's coat (tools/bears/headdress.py); its head when skinned
		scope=2;
		displayName="$STR_geb_Headdress_Panda";
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\headdress\panda_headdress_co.paa",
			"\gebsanimals\data\fauna\bears\headdress\panda_headdress_fur_ca.paa",
			"\gebsanimals\data\fauna\bears\headdress\panda_headdress_fur_ca.paa"
		};
	};
	class geb_PandabearPelt: BearPelt
	{
		scope=2;
		displayName="$STR_PandabearPelt";
		descriptionShort="$STR_PandabearPeltDesc";
		weight=8000;
		itemSize[]={6,4};
		peltGain=7;
		leatherYield=6;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\bears\ursus_arctos\panda_pelt_co.paa"
		};
	};
	// --- the California sea lions: written by tools/sealion/make_config.py ---
	class geb_SeaLion: AnimalBase
	{
		// California sea lion (Zalophus californianus), the bull (male): its own skeleton, clips and AI on the cow's
		// graph (tools/sealion), true size; every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model="\gebsanimals\data\fauna\sealion\geb_sealion.p3d";
		displayName="$STR_SeaLion";
		descriptionShort="$STR_SeaLionDesc";
		aiAgentTemplate="geb_SeaLion";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=450;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15;
					canBleed=0;
					class Health
					{
						hitpoints=220;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=200;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=240;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=220;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=220;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=240;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=110;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_SeaLionMeat";
				count=18;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={9,9};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedPelt
			{
				item="geb_SeaLionPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=6;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=4;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=4;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_sealion.asi fills every slot of the cow's instance) on the cow's graph,
		// so the AI drives it as it drives the cow; the skeleton is listed in Anims/cfg/skeletons.anim.xml
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\sealion\geb_sealion_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\sealion\geb_sealion.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_sealion_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="PawBigBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawBigSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawBigRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawBigRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawBigStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawBigStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawBigStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CattleBawl
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class CattleBellow
				{
					soundSet="geb_SeaLion_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class CattleBreath
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class CattleGroan
				{
					soundSet="geb_SeaLion_Pain_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class CattleHoarse
				{
					soundSet="geb_SeaLion_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class CattleHonk
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class CattleMooA
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class CattleMooALong
				{
					soundSet="geb_SeaLion_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class CattleMooB
				{
					soundSet="geb_SeaLion_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class CattleMooC
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class CattleRoar
				{
					soundSet="geb_SeaLion_Pain_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class CattleSigh
				{
					soundSet="geb_SeaLion_Sigh_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class CattleSighLong
				{
					soundSet="geb_SeaLion_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class CattleMooX1
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class CattleMooX1_Tail
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class CattleMooX2
				{
					soundSet="geb_SeaLion_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class CattleMooX2_Tail
				{
					soundSet="geb_SeaLion_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class CattleMooX3
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class CattleMooX3_Tail
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class CattleMooX4
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class CattleMooX4_Tail
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class CattleMooX5
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class CattleMooX5_Tail
				{
					soundSet="geb_SeaLion_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class CattleSnort
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,1.6,3,4.5};	// the cow's levels at a sea lion's speeds: walk 0.6, fast walk and
			// slow gallop 1.6, gallop 3, flat out 4.5 m/s (its clips)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_SeaLionCow: AnimalBase
	{
		// California sea lion (Zalophus californianus), the cow (female), the bull's skeleton and clips at 0.8 (script): its own skeleton, clips and AI on the cow's
		// graph (tools/sealion), true size; every body face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_cow_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_cow.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model="\gebsanimals\data\fauna\sealion\geb_sealion_cow.p3d";
		displayName="$STR_SeaLionCow";
		descriptionShort="$STR_SeaLionCowDesc";
		aiAgentTemplate="geb_SeaLionCow";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=280;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.15;
					canBleed=0;
					class Health
					{
						hitpoints=130;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Neck"
					};
					transferToZonesNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=110;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Neck",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=140;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=150;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=70;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_SeaLionMeat";
				count=13;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={7,6};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedPelt
			{
				item="geb_SeaLionCowPelt";
				count=1;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				quantityCoef=1;
				transferToolDamageCoef=1;
			};
			class ObtainedLard
			{
				item="Lard";
				count=3;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=2;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_sealion.asi fills every slot of the cow's instance) on the cow's graph,
		// so the AI drives it as it drives the cow; the skeleton is listed in Anims/cfg/skeletons.anim.xml
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\sealion\geb_sealion_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\sealion\geb_sealion.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_sealion_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawBigWalk_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawBigRun_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=8;
				};
				class Grazing1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=9;
				};
				class Grazing2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=10;
				};
				class Bodyfall
				{
					soundLookupTable="PawBigBodyfall_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawBigSettle_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=12;
				};
				class Rest2standA
				{
					soundLookupTable="PawBigRest2standA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=13;
				};
				class Rest2standB
				{
					soundLookupTable="PawBigRest2standB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=14;
				};
				class Stand2restA
				{
					soundLookupTable="PawBigStand2restA_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=15;
				};
				class Stand2restB
				{
					soundLookupTable="PawBigStand2restB_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=16;
				};
				class Stand2restC
				{
					soundLookupTable="PawBigStand2restC_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=17;
				};
				class Rub1
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=18;
				};
				class Rub2
				{
					soundLookupTable="PawBigGrazing_LookupTable";
					noise="DeerStepNoise";
					effectSet[]=
					{
						"DeerStepEffect1",
						"DeerStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class CattleBawl
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class CattleBellow
				{
					soundSet="geb_SeaLionCow_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class CattleBreath
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class CattleGroan
				{
					soundSet="geb_SeaLionCow_Pain_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class CattleHoarse
				{
					soundSet="geb_SeaLionCow_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
				class CattleHonk
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=6;
				};
				class CattleMooA
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=7;
				};
				class CattleMooALong
				{
					soundSet="geb_SeaLionCow_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=8;
				};
				class CattleMooB
				{
					soundSet="geb_SeaLionCow_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=9;
				};
				class CattleMooC
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=10;
				};
				class CattleRoar
				{
					soundSet="geb_SeaLionCow_Pain_SoundSet";
					noise="DeerRoarNoise";
					id=11;
				};
				class CattleSigh
				{
					soundSet="geb_SeaLion_Sigh_SoundSet";
					noise="DeerRoarNoise";
					id=12;
				};
				class CattleSighLong
				{
					soundSet="geb_SeaLionCow_Grunt_SoundSet";
					noise="DeerRoarNoise";
					id=13;
				};
				class CattleMooX1
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=14;
				};
				class CattleMooX1_Tail
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=15;
				};
				class CattleMooX2
				{
					soundSet="geb_SeaLionCow_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=16;
				};
				class CattleMooX2_Tail
				{
					soundSet="geb_SeaLionCow_Growl_SoundSet";
					noise="DeerRoarNoise";
					id=17;
				};
				class CattleMooX3
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=18;
				};
				class CattleMooX3_Tail
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=19;
				};
				class CattleMooX4
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=20;
				};
				class CattleMooX4_Tail
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=21;
				};
				class CattleMooX5
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=22;
				};
				class CattleMooX5_Tail
				{
					soundSet="geb_SeaLionCow_Bark_SoundSet";
					noise="DeerRoarNoise";
					id=23;
				};
				class CattleSnort
				{
					soundSet="geb_SeaLion_Snort_SoundSet";
					noise="DeerRoarNoise";
					id=24;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,1.6,3,4.5};	// the cow's levels at a sea lion's speeds: walk 0.6, fast walk and
			// slow gallop 1.6, gallop 3, flat out 4.5 m/s (its clips)
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_SeaLionMeat: CowSteakMeat
	{
		scope=2;
		displayName="$STR_SeaLionMeat";
		descriptionShort="$STR_SeaLionMeatDesc";
		// the size of a cow steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=500;
		varQuantityMax=500;
		itemSize[]={2,2};
		hiddenSelections[]=
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[]=
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_SeaLionPelt: BearPelt
	{
		scope=2;
		displayName="$STR_SeaLionPelt";
		descriptionShort="$STR_SeaLionPeltDesc";
		weight=12000;
		itemSize[]={7,4};
		peltGain=10;
		leatherYield=9;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealionpelt.paa"
		};
	};
	class geb_SeaLionCowPelt: BearPelt
	{
		scope=2;
		displayName="$STR_SeaLionCowPelt";
		descriptionShort="$STR_SeaLionCowPeltDesc";
		weight=5000;
		itemSize[]={6,3};
		peltGain=6;
		leatherYield=4;
		hiddenSelections[]=
		{
			"Camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_cowpelt.paa"
		};
	};
	// --- end of the California sea lions ---
	// --- the swimming California sea lions: written by tools/sealion/make_config.py ---
	class geb_SeaLionSwim: Inventory_Base
	{
		// a sea lion in the water (DayZ's animal AI never enters it), moved by its script
		// (scripts/4_world/entities/geb_SeaLion.c): the networked item that carries its segment to the
		// clients and keeps it in their network range, a 2 mm speck nobody sees or picks up; each client
		// draws a local geb_SeaLionSwimLook instead. Scope 1: only script makes it (a land sea lion going
		// into the water), so admin lists and the economy show the land sea lion
		scope=1;
		model="\gebsanimals\data\fauna\sealion\geb_sealion_swim_net.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		// its health is the script's (the land sea lion's, carried over); this only keeps the item whole
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100000;
					healthLevels[]=
					{
						{1,{}},
						{0.69999999,{}},
						{0.5,{}},
						{0.30000001,{}},
						{0,{}}
					};
				};
			};
		};
		displayName="$STR_SeaLion";
		descriptionShort="$STR_SeaLionDesc";
	};
	class geb_SeaLionCowSwim: geb_SeaLionSwim
	{
		displayName="$STR_SeaLionCow";
		descriptionShort="$STR_SeaLionCowDesc";
	};
	class geb_SeaLionSwimLook: Inventory_Base
	{
		// what a client sees of a swimming sea lion: a local object, made, placed and posed every frame by
		// its geb_SeaLionSwim; its bones turn on these user sources (data/fauna/sealion/model.cfg)
		scope=1;
		displayName="$STR_SeaLion";
		descriptionShort="$STR_SeaLionDesc";
		model="\gebsanimals\data\fauna\sealion\geb_sealion_swim.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion.rvmat"
		};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		class AnimationSources
		{
			class flex
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class bend
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class neck_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.333333;
			};
			class neck_turn
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class head
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class jaw
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.000000;
			};
			class scap
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class raise_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class sweep_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class twist_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class raise_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class sweep_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class twist_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class curl
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class hind_lift
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.333333;
			};
			class hind_spread
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class hind_curl
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
		};
	};
	class geb_SeaLionCowSwimLook: geb_SeaLionSwimLook
	{
		displayName="$STR_SeaLionCow";
		descriptionShort="$STR_SeaLionCowDesc";
		model="\gebsanimals\data\fauna\sealion\geb_sealion_cow_swim.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_cow_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\sealion\sealion_cow.rvmat"
		};
	};
	// --- end of the swimming California sea lions ---
	// --- the humpback whale: written by tools/whale/make_config.py ---
	class geb_Whale: AnimalBase
	{
		// Humpback whale (Megaptera novaeangliae), an adult of 14 m and 30 t, beached: its own skeleton, clips
		// and AI on the cow's graph (tools/whale); it can't move itself (no clip travels, its script holds it
		// where it lies, scripts/4_world/entities/geb_Whale.c). In the sea it is geb_WhaleSwim. Every face in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\whale\whale_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\whale\whale.rvmat"
		};
		simulation="dayzanimal";
		scope=2;
		model="\gebsanimals\data\fauna\whale\geb_whale.p3d";
		displayName="$STR_Whale";
		descriptionShort="$STR_WhaleDesc";
		aiAgentTemplate="geb_Whale";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=4000;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Zone_Head"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=1800;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Chest"
					};
					transferToZonesNames[]=
					{
						"Zone_Belly",
						"Zone_Spine"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=1500;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Belly"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5};
					class Health: Health
					{
						hitpoints=1400;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Spine"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.5,0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=1500;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Pelvis"
					};
					transferToZonesNames[]=
					{
						"Zone_Spine",
						"Zone_Belly"
					};
					transferToZonesCoefs[]={0.5,0.5};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=1600;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]=
					{
						"Zone_Pelvis",
						"Zone_Belly",
						"Zone_Chest"
					};
					transferToZonesCoefs[]={0.3,0.3,0.3};
					class Health: Health
					{
						hitpoints=700;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_WhaleMeat";
				count=30;
				itemZones[]={"Zone_Belly","Zone_Pelvis"};
				countByZone[]={15,15};
				quantityMinMaxCoef[]={0.75,1};
			};
			class ObtainedLard
			{
				item="geb_WhaleBlubber";
				count=12;
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=6;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedBones
			{
				item="Bone";
				count=6;
				quantityMinMaxCoef[]={0.8,1};
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		// its own skeleton and clips (geb_whale.asi fills every slot of the cow's instance) on the cow's graph;
		// the skeleton is listed in Anims/cfg/skeletons.anim.xml
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\whale\geb_whale_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\whale\geb_whale.asi";
			startnode="Master_CowAndBull_SM";
			skeletonName="geb_whale_skeleton.xob";
		};
		// no feet, no steps: only the clips' own sounds (tools/whale/export_anms.py SOUND)
		class AnimEvents
		{
			class Sounds
			{
				class WhaleBlow
				{
					soundSet="geb_Whale_BlowLand_SoundSet";
					noise="DeerRoarNoise";
					id=1;
				};
				class WhaleMoan
				{
					soundSet="geb_Whale_Moan_SoundSet";
					noise="DeerRoarNoise";
					id=2;
				};
				class WhaleThump
				{
					soundSet="geb_Whale_Thump_SoundSet";
					noise="DeerRoarNoise";
					id=3;
				};
				class WhaleGroan
				{
					soundSet="geb_Whale_Groan_SoundSet";
					noise="DeerRoarNoise";
					id=4;
				};
				class WhaleExhale
				{
					soundSet="geb_Whale_Exhale_SoundSet";
					noise="DeerRoarNoise";
					id=5;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="DeerBiteDamage";
					id=1;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.25,0.60000002,1.6,3,4.5};	// the cow's levels; none of its clips moves it
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_WhaleMeat: CowSteakMeat
	{
		scope=2;
		displayName="$STR_WhaleMeat";
		descriptionShort="$STR_WhaleMeatDesc";
		// the size of a cow steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=500;
		varQuantityMax=500;
		itemSize[]={2,2};
		hiddenSelections[]=
		{
			"cs_raw"
		};
		hiddenSelectionsTextures[]=
		{
			"dz\gear\food\data\meat_steak_raw_CO.paa",
			"dz\gear\food\data\meat_steak_baked_CO.paa",
			"dz\gear\food\data\meat_steak_boiled_co.paa",
			"dz\gear\food\data\meat_steak_dried_CO.paa",
			"dz\gear\food\data\meat_steak_burned_CO.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"dz\gear\food\data\meat_steak_raw.rvmat",
			"dz\gear\food\data\meat_steak_baked.rvmat",
			"dz\gear\food\data\meat_steak_boiled.rvmat",
			"dz\gear\food\data\meat_steak_dried.rvmat",
			"dz\gear\food\data\meat_steak_burnt.rvmat",
			"dz\gear\food\data\meat_steak_rotten.rvmat"
		};
	};
	class geb_WhaleBlubber: Lard
	{
		// a slab of whale blubber: vanilla's lard, twice the size
		scope=2;
		displayName="$STR_WhaleBlubber";
		descriptionShort="$STR_WhaleBlubberDesc";
		varQuantityInit=400;
		varQuantityMax=400;
	};
	// --- end of the humpback whale ---
	// --- the swimming humpback whale: written by tools/whale/make_config.py ---
	class geb_WhaleSwim: Inventory_Base
	{
		// a humpback in the sea (DayZ's animal AI never enters it), moved by its script
		// (scripts/4_world/entities/geb_Whale.c): the networked item that carries its segment to the clients,
		// a 2 mm speck nobody sees or picks up; each client draws a local geb_WhaleSwimLook instead. On the far
		// network bubble (networkRangeFar, a kilometre by default) so it is seen from the shore. Scope 1: only
		// script makes it (geb_WhaleSpawner), so admin lists and the economy show the beached whale
		scope=1;
		model="\gebsanimals\data\fauna\whale\geb_whale_swim_net.p3d";
		forceFarBubble="true";
		hiddenSelections[]=
		{
			"camo"
		};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		// its health is the script's (the beached whale's numbers); this only keeps the item whole
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=100000;
					healthLevels[]=
					{
						{1,{}},
						{0.69999999,{}},
						{0.5,{}},
						{0.30000001,{}},
						{0,{}}
					};
				};
			};
		};
		displayName="$STR_Whale";
		descriptionShort="$STR_WhaleDesc";
	};
	class geb_WhaleSwimLook: Inventory_Base
	{
		// what a client sees of a swimming humpback: a local object, made, placed and posed every frame by its
		// geb_WhaleSwim; its bones turn on these user sources (data/fauna/whale/model.cfg)
		scope=1;
		displayName="$STR_Whale";
		descriptionShort="$STR_WhaleDesc";
		model="\gebsanimals\data\fauna\whale\geb_whale_swim.p3d";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\whale\whale_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\whale\whale.rvmat"
		};
		weight=1000;
		itemSize[]={1,1};
		itemBehaviour=0;
		canBeDigged=0;
		carveNavmesh=0;
		inventorySlot[]={};
		class AnimationSources
		{
			class chest
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class skull
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class jaw
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.125000;
			};
			class spine1
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class spine2
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class tail1
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class tail2
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class tail3
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class tail4
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class fluke
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class sweep_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class raise_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class twist_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class bend_l
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class sweep_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class raise_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class twist_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
			class bend_r
			{
				source="user";
				animPeriod=0.0099999998;
				initPhase=0.500000;
			};
		};
	};
	// --- end of the swimming humpback whale ---
	// ---- crabs: BEGIN (tools/crab/make_config.py writes this block whole) ----
	class geb_KingCrabLive: AnimalBase
	{
		// Gebsfish's kingcrab on its own skeleton, clips and sounds on the vanilla chickens' graph, a crab's AI;
		// the pinch is its script's (geb_Crab.c); tools/crab. Every visual face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\crabs\king\kingcrab_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat"
		};
		displayName = "$STR_RedKingCrab";
		descriptionShort = "$STR_RedKingCrabDesc";
		simulation = "dayzanimal";
		scope = 2;
		model="\gebsanimals\data\fauna\crabs\king\geb_kingcrab.p3d";
		aiAgentTemplate="geb_AmbientLife_Crab";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=30;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Body
				{
					componentNames[]=
					{
						"Zone_Body"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=30;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Claws: Zone_Body
				{
					componentNames[]=
					{
						"Zone_Claws"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=18;
						transferToGlobalCoef=0.4;
					};
				};
				class Zone_Legs: Zone_Body
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=15;
						transferToGlobalCoef=0.3;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_KingCrabLegMeat";
				count=4;
				quantityMinMaxCoef[]={0.5,1};
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\crabs\king\geb_kingcrab_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\crabs\king\geb_kingcrab.asi";
			startnode="Master_SM";
			skeletonName="geb_kingcrab_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
			};
			class Sounds
			{
				class Scuttle
				{
					soundSet="geb_Crab_Scuttle_SoundSet";
					noise="DeerStepNoise";
					id=1;
				};
				class Snap
				{
					soundSet="geb_Crab_Snap_SoundSet";
					noise="DeerStepNoise";
					id=2;
				};
				class Bubble
				{
					soundSet="geb_Crab_Bubble_SoundSet";
					noise="DeerStepNoise";
					id=3;
				};
				class Hiss
				{
					soundSet="geb_Crab_Hiss_SoundSet";
					noise="DeerStepNoise";
					id=4;
				};
				class Pinch
				{
					soundSet="geb_Crab_Pinch_SoundSet";
					noise="DeerStepNoise";
					id=5;
				};
				class Death
				{
					soundSet="geb_Crab_Death_SoundSet";
					noise="DeerStepNoise";
					id=6;
				};
				class Settle
				{
					soundSet="geb_Crab_Settle_SoundSet";
					noise="DeerStepNoise";
					id=7;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.1,0.25,0.89999998};
		};
	};
	class geb_SnowCrabLive: geb_KingCrabLive
	{
		// Gebsfish's snowcrab on its own skeleton, clips and sounds on the vanilla chickens' graph, a crab's AI;
		// the pinch is its script's (geb_Crab.c); tools/crab. Every visual face is in camo
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\crabs\snow\snowcrab_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat"
		};
		displayName = "$STR_SnowCrab";
		descriptionShort = "$STR_SnowCrabDesc";
		simulation = "dayzanimal";
		scope = 2;
		model="\gebsanimals\data\fauna\crabs\snow\geb_snowcrab.p3d";
		aiAgentTemplate="geb_AmbientLife_Crab";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=12;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.69999999,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.30000001,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Body
				{
					componentNames[]=
					{
						"Zone_Body"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.1;
					canBleed=0;
					class Health
					{
						hitpoints=12;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Claws: Zone_Body
				{
					componentNames[]=
					{
						"Zone_Claws"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=7;
						transferToGlobalCoef=0.4;
					};
				};
				class Zone_Legs: Zone_Body
				{
					componentNames[]=
					{
						"Zone_Legs"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=6;
						transferToGlobalCoef=0.3;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_SnowCrabLegMeat";
				count=2;
				quantityMinMaxCoef[]={0.5,1};
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.40000001;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\crabs\snow\geb_snowcrab_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\crabs\snow\geb_snowcrab.asi";
			startnode="Master_SM";
			skeletonName="geb_snowcrab_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
			};
			class Sounds
			{
				class Scuttle
				{
					soundSet="geb_Crab_Scuttle_SoundSet";
					noise="DeerStepNoise";
					id=1;
				};
				class Snap
				{
					soundSet="geb_Crab_Snap_SoundSet";
					noise="DeerStepNoise";
					id=2;
				};
				class Bubble
				{
					soundSet="geb_Crab_Bubble_SoundSet";
					noise="DeerStepNoise";
					id=3;
				};
				class Hiss
				{
					soundSet="geb_Crab_Hiss_SoundSet";
					noise="DeerStepNoise";
					id=4;
				};
				class Pinch
				{
					soundSet="geb_Crab_Pinch_SoundSet";
					noise="DeerStepNoise";
					id=5;
				};
				class Death
				{
					soundSet="geb_Crab_Death_SoundSet";
					noise="DeerStepNoise";
					id=6;
				};
				class Settle
				{
					soundSet="geb_Crab_Settle_SoundSet";
					noise="DeerStepNoise";
					id=7;
				};
			};
		};
		class CommandMoveSettings
		{
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.1,0.25,0.89999998};
		};
	};
	class geb_KingCrabLegMeat: MackerelFilletMeat
	{
		// the crab's legs, as Gebsfish's are: on vanilla's mackerel fillet (cooked, dried and burned with the
		// crab's own cooked looks); the model's only selection is Camo
		scope = 2;
		displayName = "$STR_KingCrabLegs";
		descriptionShort = "$STR_KingCrabLegsDesc";
		// the size of a hare's leg, the vanilla cut it stands for (tools/yields)
		varQuantityInit=250;
		varQuantityMax=250;
		itemSize[]={1,2};
		model = "\gebsanimals\data\fauna\crabs\king\kingcrablegs.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsanimals\data\fauna\crabs\king\kingcrab_co.paa","\gebsanimals\data\fauna\crabs\king\kingcrablegs_cooked_co.paa","\gebsanimals\data\fauna\crabs\king\kingcrablegs_cooked_co.paa","\gebsanimals\data\fauna\crabs\king\kingcrablegs_dried_co.paa","\gebsanimals\data\fauna\crabs\king\kingcrablegs_burned_co.paa"};
		hiddenSelectionsMaterials[] = {"\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat","\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat","\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat","\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat","\gebsanimals\data\fauna\crabs\king\kingcrab.rvmat","\gebsanimals\data\fauna\crabs\king\kingcrab_rotten.rvmat"};
	};
	class geb_SnowCrabLegMeat: MackerelFilletMeat
	{
		// the crab's legs, as Gebsfish's are: on vanilla's mackerel fillet (cooked, dried and burned with the
		// crab's own cooked looks); the model's only selection is Camo
		scope = 2;
		displayName = "$STR_SnowCrabLegs";
		descriptionShort = "$STR_SnowCrabLegsDesc";
		// the size of a wolf steak, the vanilla cut it stands for (tools/yields)
		varQuantityInit=150;
		varQuantityMax=150;
		itemSize[]={1,2};
		model = "\gebsanimals\data\fauna\crabs\snow\snowcrablegs.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsanimals\data\fauna\crabs\snow\snowcrab_co.paa","\gebsanimals\data\fauna\crabs\snow\snowcrablegs_cooked_co.paa","\gebsanimals\data\fauna\crabs\snow\snowcrablegs_cooked_co.paa","\gebsanimals\data\fauna\crabs\snow\snowcrablegs_dried_co.paa","\gebsanimals\data\fauna\crabs\snow\snowcrablegs_burned_co.paa"};
		hiddenSelectionsMaterials[] = {"\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat","\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat","\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat","\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat","\gebsanimals\data\fauna\crabs\snow\snowcrab.rvmat","\gebsanimals\data\fauna\crabs\snow\snowcrab_rotten.rvmat"};
	};
	// ---- crabs: END ----
	// ---- giant spider: BEGIN (tools/spider/make_config.py writes this block whole) ----
	class geb_GiantSpider: AnimalBase
	{
		// Cole's spider (tools/spider): its own skeleton and clips on the wolf's graph, its own AI
		// (data/fauna/spider/config.cpp); the venom, the silk and the feeding are its script
		// (scripts/4_world/entities/geb_GiantSpider.c); every body face is in camo, the eyes and hair keep theirs
		scope=2;
		displayName="$STR_GiantSpider";
		descriptionShort="$STR_GiantSpiderDesc";
		model="\gebsanimals\data\fauna\spider\geb_giantspider.p3d";
		simulation="dayzanimal";
		hiddenSelections[]=
		{
			"camo"
		};
		hiddenSelectionsTextures[]=
		{
			"\gebsanimals\data\fauna\spider\spider_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"\gebsanimals\data\fauna\spider\spider.rvmat"
		};
		DamageSphereAmmos[]=
		{
			"geb_SpiderBite"
		};
		aiAgentTemplate="geb_GiantSpider";
		injuryLevels[]={1,0.5,0.2,0};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=320;
					healthLevels[]=
					{
						{
							1,
							{}
						},
						{
							0.7,
							{}
						},
						{
							0.5,
							{}
						},
						{
							0.3,
							{}
						},
						{
							0,
							{}
						}
					};
				};
				class Blood
				{
					hitpoints=5000;
				};
				class Shock
				{
					hitpoints=100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[]=
					{
						"Component01"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.2;
					class Health
					{
						hitpoints=120;
						transferToGlobalCoef=1;
					};
					class Blood: Health
					{
						hitpoints=0;
					};
					class Shock: Health
					{
						hitpoints=0;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[]=
					{
						"Component02"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.08;
					class Health: Health
					{
						hitpoints=180;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[]=
					{
						"Component03",
						"Component04"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0.05;
					class Health: Health
					{
						hitpoints=200;
						transferToGlobalCoef=1;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[]=
					{
						"Component05",
						"Component06",
						"Component07",
						"Component08",
						"Component09",
						"Component10",
						"Component11",
						"Component12",
						"Component13",
						"Component14",
						"Component15",
						"Component16",
						"Component17",
						"Component18",
						"Component19",
						"Component20",
						"Component21",
						"Component22",
						"Component23",
						"Component24",
						"Component25",
						"Component26",
						"Component27",
						"Component28"
					};
					transferToZonesNames[]={};
					transferToZonesCoefs[]={};
					fatalInjuryCoef=0;
					class Health: Health
					{
						hitpoints=90;
						transferToGlobalCoef=0.5;
					};
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item="geb_GiantSpiderMeat";
				count=8;
				itemZones[]={"Zone_Chest","Zone_Belly"};
				countByZone[]={4,4};
				quantityMinMaxCoef[]={0.5,1};
			};
			class ObtainedGuts
			{
				item="Guts";
				count=2;
				quantityMinMaxCoef[]={0.5,0.80000001};
			};
			class ObtainedSilk
			{
				item="geb_SpiderSilk";
				count=2;
				transferToolDamageCoef=1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance=0.2;
				};
			};
		};
		class enfanimsys
		{
			meshObject="gebsanimals\data\fauna\spider\geb_giantspider_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Wolf\Wolf_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\spider\geb_giantspider.asi";
			startnode="AlignToTerrain_Rot";
			skeletonName="geb_giantspider_skeleton.xob";
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=1;
				};
				class Walk2
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=2;
				};
				class Walk3
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=3;
				};
				class Walk4
				{
					soundLookupTable="PawMediumWalk_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=4;
				};
				class Run1
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=5;
				};
				class Run2
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=6;
				};
				class Run3
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=7;
				};
				class Run4
				{
					soundLookupTable="PawMediumRun_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=8;
				};
				class Bodyfall
				{
					soundLookupTable="PawMediumBodyfall_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=11;
				};
				class Settle
				{
					soundLookupTable="PawMediumSettle_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=12;
				};
				class Jump
				{
					soundLookupTable="PawMediumJump_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=18;
				};
				class Impact
				{
					soundLookupTable="PawMediumImpact_LookupTable";
					noise="WolfStepNoise";
					effectSet[]=
					{
						"WolfStepEffect1",
						"WolfStepEffect2"
					};
					id=19;
				};
			};
			class Sounds
			{
				class SpiderHiss
				{
					soundSet="geb_GiantSpider_Hiss_SoundSet";
					noise="WolfRoarNoise";
					id=1;
				};
				class SpiderClick
				{
					soundSet="geb_GiantSpider_Click_SoundSet";
					noise="WolfStepNoise";
					id=2;
				};
				class SpiderChitter
				{
					soundSet="geb_GiantSpider_Chitter_SoundSet";
					noise="WolfStepNoise";
					id=3;
				};
				class SpiderScreech
				{
					soundSet="geb_GiantSpider_Screech_SoundSet";
					noise="WolfRoarNoise";
					id=4;
				};
				class SpiderHurt
				{
					soundSet="geb_GiantSpider_Hurt_SoundSet";
					noise="WolfRoarNoise";
					id=5;
				};
				class SpiderDeath
				{
					soundSet="geb_GiantSpider_Death_SoundSet";
					noise="WolfRoarNoise";
					id=6;
				};
				class SpiderSpit
				{
					soundSet="geb_GiantSpider_Spit_SoundSet";
					noise="WolfRoarNoise";
					id=7;
				};
				class SpiderWeb
				{
					soundSet="geb_GiantSpider_Web_SoundSet";
					noise="WolfRoarNoise";
					id=8;
				};
				class SpiderEat
				{
					soundSet="geb_GiantSpider_Eat_SoundSet";
					noise="WolfStepNoise";
					id=9;
				};
				class SpiderRattle
				{
					soundSet="geb_GiantSpider_Rattle_SoundSet";
					noise="WolfRoarNoise";
					id=10;
				};
			};
			class Damages
			{
				class Bite
				{
					damage="geb_GiantSpiderBiteDamage";
					id=1;
				};
				class BiteLow
				{
					damage="geb_GiantSpiderLowBiteDamage";
					id=2;
				};
			};
		};
		class CommandMoveSettings
		{
			// graph speed levels 0-5 in m/s: wander 0.3, stalk 0.8, walk 1.6, scuttle 4, rush 8 (the clips' own
			// speeds; tools/spider/export_anms.SPEED)
			useSpeedMapping=1;
			movementSpeedMapping[]={0,0.3,0.8,1.6,4,8};
		};
		class CommandLookAtSettings
		{
			lookAtFilterTimeout=0.5;
			lookAtFilterSpeed=1.5700001;
		};
	};
	class geb_GiantSpiderMeat: MackerelFilletMeat
	{
		// the giant spider's leg meat: pale and stringy, like crab; on vanilla's mackerel fillet (white flesh)
		scope=2;
		displayName="$STR_GiantSpiderMeat";
		descriptionShort="$STR_GiantSpiderMeatDesc";
		// the size of a hare's leg (crab-like leg meat), the vanilla cut it stands for (tools/yields)
		varQuantityInit=250;
		varQuantityMax=250;
		itemSize[]={1,2};
	};
	// ---- giant spider: END ----
};
