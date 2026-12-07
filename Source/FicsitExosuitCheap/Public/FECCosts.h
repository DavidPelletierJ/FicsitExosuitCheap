#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"

/**
 * The addon's costs. It finds the Exosuit's classes by name and changes them through reflection instead of linking to
 * the Exosuit's code, so an Exosuit update doesn't need a new build of this addon.
 */
struct FFECCosts
{
	/** A module this addon gives with a milestone, where the Exosuit has it wait for other game content. */
	struct FMovedRecipe
	{
		TSubclassOf<class UFGSchematic> Milestone;
		TSubclassOf<class UFGRecipe> Recipe;
	};

	/** Rewrites the Exosuit's milestones, recipes and research. Call once, after the Exosuit has set up its own costs. */
	static void Apply();

	static const TArray<FMovedRecipe>& GetMovedRecipes();
};
