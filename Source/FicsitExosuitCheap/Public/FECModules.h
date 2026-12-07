#pragma once

#include "CoreMinimal.h"
#include "Module/GameInstanceModule.h"
#include "Module/GameWorldModule.h"
#include "FECModules.generated.h"

/** Root game instance module: rewrites the Exosuit's costs and tiers once the Exosuit has set up its own. */
UCLASS()
class FICSITEXOSUITCHEAP_API UFECGameInstanceModule : public UGameInstanceModule
{
	GENERATED_BODY()
public:
	UFECGameInstanceModule();
	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
};

/** Root game world module: hands out the modules this addon moved to a milestone that the save had already completed. */
UCLASS()
class FICSITEXOSUITCHEAP_API UFECGameWorldModule : public UGameWorldModule
{
	GENERATED_BODY()
public:
	UFECGameWorldModule();
	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;

private:
	void UnlockMissedModules();

	FTimerHandle UnlockTimer;
};
