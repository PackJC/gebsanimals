/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

modded class PluginRecipesManager
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();

		// Animals: craft a raccoon-skin cap. (Turkeys are skinned like any animal; the old PrepareTurkey
		// recipe took the live animal's class as an ingredient, so it could never run, and was removed.)
		RegisterRecipe(new craftRacoonSkinCap);
	}

};