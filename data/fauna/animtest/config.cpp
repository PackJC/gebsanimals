// Animation test: a white wolf on the vanilla wolf graph, standing idles swapped for our own clip.
// TEST ONLY: packed with gebsanimals so the wolf can be spawned with COT. Delete this folder before a release.
// geb_AnimTest_Wolf_Direct plays geb_wolf_howl_direct.anm, written straight to ANIMSET5 by
// gebsanimals/tools/animtest/make_wolf_test.py. Its instance file is the vanilla Wolf_AnimInstance.asi with
// stand_tracking_idle_1/2/3, stand_nervous and stand_siege_InPlace_1 pointed at that clip; every other line
// still uses the vanilla wolf clips.
class CfgPatches
{
	class geb_AnimTest
	{
		units[]=
		{
			"geb_AnimTest_Wolf_Direct"
		};
		weapons[]={};
		requiredVersion=0.1;
		requiredAddons[]=
		{
			"DZ_Data",
			"DZ_Animals",
			"DZ_Animals_canis_lupus"
		};
	};
};
class CfgVehicles
{
	class Animal_CanisLupus_White;
	class geb_AnimTest_Wolf_Direct: Animal_CanisLupus_White
	{
		scope=2;
		displayName="Anim test wolf (direct .anm)";
		class enfanimsys
		{
			meshObject="dz\animals\canis_lupus\Data\canis_lupus_skeleton.xob";
			graphname="dz\animals\animations\!graph_files\Wolf\Wolf_Graph.agr";
			defaultinstance="gebsanimals\data\fauna\animtest\anims\geb_wolftest_direct.asi";
			startnode="AlignToTerrain_Rot";
			skeletonName="canis_lupus_skeleton.xob";
		};
	};
};
