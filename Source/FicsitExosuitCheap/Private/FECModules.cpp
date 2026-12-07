#include "FECModules.h"
#include "FECCosts.h"
#include "FicsitExosuitCheapModule.h"
#include "FGRecipe.h"
#include "FGRecipeManager.h"
#include "FGSchematic.h"
#include "FGSchematicManager.h"
#include "Engine/World.h"
#include "TimerManager.h"

UFECGameInstanceModule::UFECGameInstanceModule()
{
	bRootModule = true;
}

void UFECGameInstanceModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
	// The Exosuit fills in its costs during INITIALIZATION, and this phase starts after every mod is done with that one.
	if (Phase == ELifecyclePhase::POST_INITIALIZATION)
	{
		FFECCosts::Apply();
	}
	Super::DispatchLifecycleEvent(Phase);
}

UFECGameWorldModule::UFECGameWorldModule()
{
	bRootModule = true;
}

void UFECGameWorldModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
	Super::DispatchLifecycleEvent(Phase);
	UWorld* World = GetWorld();
	if (Phase == ELifecyclePhase::POST_INITIALIZATION && World && World->GetNetMode() != NM_Client)
	{
		World->GetTimerManager().SetTimer(UnlockTimer, this, &UFECGameWorldModule::UnlockMissedModules, 5.f, true);
	}
}

void UFECGameWorldModule::UnlockMissedModules()
{
	// A milestone only gives its rewards when it's completed. A save that completed Mk.2 or Mk.3 before this addon was
	// installed would never get the modules the addon added to them, so add those here.
	AFGSchematicManager* Schematics = AFGSchematicManager::Get(GetWorld());
	AFGRecipeManager* Recipes = AFGRecipeManager::Get(GetWorld());
	if (!Schematics || !Recipes || !Recipes->HasAuthority())
	{
		return;
	}
	for (const FFECCosts::FMovedRecipe& Moved : FFECCosts::GetMovedRecipes())
	{
		if (Schematics->IsSchematicPurchased(Moved.Milestone) && !Recipes->IsRecipeAvailable(Moved.Recipe))
		{
			Recipes->AddAvailableRecipe(Moved.Recipe);
			UE_LOG(LogFicsitExosuitCheap, Log, TEXT("%s was already completed: unlocked %s"), *Moved.Milestone->GetName(), *Moved.Recipe->GetName());
		}
	}
}
