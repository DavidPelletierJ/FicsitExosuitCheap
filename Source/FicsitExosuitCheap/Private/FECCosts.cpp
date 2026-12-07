#include "FECCosts.h"
#include "FicsitExosuitCheapModule.h"
#include "FGRecipe.h"
#include "FGResearchTree.h"
#include "FGSchematic.h"
#include "ItemAmount.h"
#include "Resources/FGItemDescriptor.h"
#include "UObject/UObjectHash.h"
#include "Unlocks/FGUnlockRecipe.h"

#define LOCTEXT_NAMESPACE "FicsitExosuitCheap"

namespace
{
	/** Everything the tables below don't name is divided by this: costs, crafting time and research time. */
	constexpr int32 Discount = 4;

	namespace Items
	{
		// Tier 0
		const TCHAR* IronPlate = TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C");
		const TCHAR* IronRod = TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C");
		const TCHAR* Screw = TEXT("/Game/FactoryGame/Resource/Parts/IronScrew/Desc_IronScrew.Desc_IronScrew_C");
		const TCHAR* Wire = TEXT("/Game/FactoryGame/Resource/Parts/Wire/Desc_Wire.Desc_Wire_C");
		const TCHAR* Cable = TEXT("/Game/FactoryGame/Resource/Parts/Cable/Desc_Cable.Desc_Cable_C");
		const TCHAR* ReinforcedPlate = TEXT("/Game/FactoryGame/Resource/Parts/IronPlateReinforced/Desc_IronPlateReinforced.Desc_IronPlateReinforced_C");
		// Tier 2
		const TCHAR* Rotor = TEXT("/Game/FactoryGame/Resource/Parts/Rotor/Desc_Rotor.Desc_Rotor_C");
		const TCHAR* ModularFrame = TEXT("/Game/FactoryGame/Resource/Parts/ModularFrame/Desc_ModularFrame.Desc_ModularFrame_C");
		const TCHAR* CopperSheet = TEXT("/Game/FactoryGame/Resource/Parts/CopperSheet/Desc_CopperSheet.Desc_CopperSheet_C");
		// Tier 3
		const TCHAR* SteelBeam = TEXT("/Game/FactoryGame/Resource/Parts/SteelPlate/Desc_SteelPlate.Desc_SteelPlate_C");
		const TCHAR* SteelPipe = TEXT("/Game/FactoryGame/Resource/Parts/SteelPipe/Desc_SteelPipe.Desc_SteelPipe_C");
		// Tier 4
		const TCHAR* EncasedBeam = TEXT("/Game/FactoryGame/Resource/Parts/SteelPlateReinforced/Desc_SteelPlateReinforced.Desc_SteelPlateReinforced_C");
		const TCHAR* Stator = TEXT("/Game/FactoryGame/Resource/Parts/Stator/Desc_Stator.Desc_Stator_C");
		const TCHAR* Motor = TEXT("/Game/FactoryGame/Resource/Parts/Motor/Desc_Motor.Desc_Motor_C");
		// Tier 5
		const TCHAR* Plastic = TEXT("/Game/FactoryGame/Resource/Parts/Plastic/Desc_Plastic.Desc_Plastic_C");
		const TCHAR* Rubber = TEXT("/Game/FactoryGame/Resource/Parts/Rubber/Desc_Rubber.Desc_Rubber_C");
		const TCHAR* CircuitBoard = TEXT("/Game/FactoryGame/Resource/Parts/CircuitBoard/Desc_CircuitBoard.Desc_CircuitBoard_C");
		const TCHAR* Computer = TEXT("/Game/FactoryGame/Resource/Parts/Computer/Desc_Computer.Desc_Computer_C");
		const TCHAR* HeavyFrame = TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameHeavy/Desc_ModularFrameHeavy.Desc_ModularFrameHeavy_C");
	}

	struct FCost
	{
		const TCHAR* Item;
		int32 Amount;
	};

	struct FMilestone
	{
		const TCHAR* ClassName;
		int32 Tier;
		TArray<FCost> Cost;
		FText Description;
		/** Modules added to its rewards. */
		TArray<const TCHAR*> ExtraRecipes;
	};

	struct FRecipeCost
	{
		const TCHAR* ClassName;
		TArray<FCost> Cost;
	};

	TArray<FMilestone> GetMilestones()
	{
		using namespace Items;
		return {
			{ TEXT("FPASchematic_PowerArmor"), 1, { {ReinforcedPlate, 25}, {IronRod, 100}, {Cable, 100} },
				LOCTEXT("Mk1Desc", "Unlocks the FICSIT Exosuit (4 module slots) and eight of its modules at the Equipment Workshop. The Gas Filter and Auto-Repair Modules come with the Mk.2 milestone, Radiation Shielding with Mk.3, and Jetpack Thrusters once you have the Jetpack."),
				{} },
			{ TEXT("FPASchematic_PowerArmorMk2"), 3, { {SteelBeam, 50}, {SteelPipe, 50}, {ModularFrame, 15}, {Rotor, 25} },
				LOCTEXT("Mk2Desc", "Opens up the rest of the Exosuit's frame: +8 module slots. Upgrades the suit you already have. Also unlocks the Gas Filter and Auto-Repair Modules at the Equipment Workshop."),
				{ TEXT("FPARecipe_Module_GasFilter"), TEXT("FPARecipe_Module_AutoRepair") } },
			{ TEXT("FPASchematic_PowerArmorMk3"), 5, { {Motor, 30}, {EncasedBeam, 40}, {Plastic, 100}, {Rubber, 100} },
				LOCTEXT("Mk3Desc", "Flight for the Exosuit: unlocks the Hover Thrusters and Boost Jets Modules at the Equipment Workshop and the FICSIT Flight research tree in the MAM, and adds 8 module slots. Upgrades the suit you already have, and turns it gold. Also unlocks the Radiation Shielding Module."),
				{ TEXT("FPARecipe_Module_RadiationShielding") } },
		};
	}

	/** Each one only uses parts from before its milestone, or from the same tier. */
	TArray<FRecipeCost> GetRecipeCosts()
	{
		using namespace Items;
		return {
			// Tier 1 milestone: Tier 0 parts
			{ TEXT("FPARecipe_PowerArmor"), { {ReinforcedPlate, 5}, {IronRod, 20}, {Cable, 20} } },
			{ TEXT("FPARecipe_Module_BatteryCell"), { {IronPlate, 8}, {Wire, 30} } },
			{ TEXT("FPARecipe_Module_Capacitor"), { {IronPlate, 10}, {Cable, 15} } },
			{ TEXT("FPARecipe_Module_FuelGenerator"), { {ReinforcedPlate, 2}, {IronRod, 15}, {Cable, 10} } },
			{ TEXT("FPARecipe_Module_SprintServos"), { {ReinforcedPlate, 2}, {IronRod, 15}, {Screw, 40} } },
			{ TEXT("FPARecipe_Module_JumpBoosters"), { {ReinforcedPlate, 2}, {IronRod, 10}, {Cable, 10} } },
			{ TEXT("FPARecipe_Module_FallDampeners"), { {ReinforcedPlate, 2}, {Screw, 50} } },
			{ TEXT("FPARecipe_Module_ArmorPlating"), { {ReinforcedPlate, 5}, {Screw, 60} } },
			{ TEXT("FPARecipe_Module_EnergyShield"), { {ReinforcedPlate, 4}, {Wire, 50}, {Cable, 25} } },
			// Tier 3 milestone
			{ TEXT("FPARecipe_Module_GasFilter"), { {CopperSheet, 10}, {SteelPipe, 5}, {Wire, 30} } },
			{ TEXT("FPARecipe_Module_AutoRepair"), { {ModularFrame, 1}, {Rotor, 2}, {Wire, 20} } },
			// With the Jetpack
			{ TEXT("FPARecipe_Module_JetpackThrusters"), { {Motor, 1}, {SteelPipe, 10}, {Wire, 25} } },
			// Tier 5 milestone
			{ TEXT("FPARecipe_Module_RadiationShielding"), { {EncasedBeam, 3}, {Plastic, 10}, {Rubber, 10} } },
			{ TEXT("FPARecipe_Module_HoverThrusters"), { {Motor, 3}, {EncasedBeam, 5}, {Plastic, 15}, {Rubber, 15} } },
			{ TEXT("FPARecipe_Module_BoostJets"), { {Motor, 2}, {SteelPipe, 15}, {Rubber, 10} } },
		};
	}

	/** Research part mixes for the Exosuit's five cost tiers, one or more game tiers earlier than its own. */
	TArray<TArray<TArray<FCost>>> GetResearchCosts()
	{
		using namespace Items;
		return {
			// 1: Tier 0
			{ { {ReinforcedPlate, 12}, {IronRod, 40} }, { {IronPlate, 40}, {Cable, 50} }, { {IronRod, 40}, {Wire, 100} } },
			// 2: Tier 2
			{ { {ReinforcedPlate, 15}, {Rotor, 8} }, { {ModularFrame, 5}, {Cable, 60} }, { {Rotor, 10}, {CopperSheet, 25} } },
			// 3: Tier 3-4 (steel)
			{ { {SteelBeam, 30}, {SteelPipe, 30} }, { {ModularFrame, 10}, {SteelPipe, 40} }, { {EncasedBeam, 8}, {Stator, 10} } },
			// 4: Tier 4-5
			{ { {Motor, 8}, {EncasedBeam, 10} }, { {Plastic, 40}, {Rubber, 40} }, { {Motor, 8}, {Rubber, 40} } },
			// 5: Tier 5, every Mk.5
			{ { {CircuitBoard, 20}, {Motor, 10} }, { {Computer, 5}, {HeavyFrame, 4} }, { {Plastic, 60}, {HeavyFrame, 4} } },
		};
	}

	/** The Exosuit's research takes 60, 120, 180, 270 or 360 s by cost tier: its time tells which tier it is in (0-based). */
	int32 GetResearchTier(float Seconds)
	{
		return Seconds < 90.f ? 0 : Seconds < 150.f ? 1 : Seconds < 225.f ? 2 : Seconds < 315.f ? 3 : 4;
	}

	TArray<FFECCosts::FMovedRecipe> MovedRecipes;

	/** Objects hung off class defaults aren't seen by the garbage collector: root them so they stay. */
	void KeepAlive(UObject* Object)
	{
		if (Object && !Object->IsRooted())
		{
			Object->AddToRoot();
		}
	}

	UClass* FindExosuitClass(const TCHAR* Name)
	{
		UClass* Class = FindObject<UClass>(nullptr, *FString::Printf(TEXT("/Script/FicsitPowerArmor.%s"), Name));
		if (!Class)
		{
			UE_LOG(LogFicsitExosuitCheap, Error, TEXT("The Exosuit has no class %s"), Name);
		}
		return Class;
	}

	/** A field of a game object by name (they are protected), or null if it isn't there or isn't the size we expect. */
	template<typename T>
	T* GetField(UObject* Object, const TCHAR* Name)
	{
		FProperty* Property = Object->GetClass()->FindPropertyByName(Name);
		if (!Property || Property->GetSize() != sizeof(T))
		{
			UE_LOG(LogFicsitExosuitCheap, Error, TEXT("%s has no usable field %s"), *Object->GetClass()->GetName(), Name);
			return nullptr;
		}
		return Property->ContainerPtrToValuePtr<T>(Object);
	}

	/** Replaces a cost, but only if every part was found: a missing one must never make something free. */
	bool SetCost(UObject* Object, const TCHAR* Field, const TArray<FCost>& Cost)
	{
		TArray<FItemAmount> Amounts;
		for (const FCost& Part : Cost)
		{
			UClass* Item = LoadClass<UFGItemDescriptor>(nullptr, Part.Item);
			if (!Item)
			{
				UE_LOG(LogFicsitExosuitCheap, Error, TEXT("Missing item %s: %s keeps its cost"), Part.Item, *Object->GetClass()->GetName());
				return false;
			}
			KeepAlive(Item);
			Amounts.Add(FItemAmount(Item, Part.Amount));
		}
		TArray<FItemAmount>* Target = GetField<TArray<FItemAmount>>(Object, Field);
		if (!Target)
		{
			return false;
		}
		*Target = Amounts;
		return true;
	}

	/** For things added in a later Exosuit version: the same parts, a quarter as many. */
	bool DiscountCost(UObject* Object, const TCHAR* Field)
	{
		TArray<FItemAmount>* Target = GetField<TArray<FItemAmount>>(Object, Field);
		if (!Target)
		{
			return false;
		}
		for (FItemAmount& Part : *Target)
		{
			Part.Amount = FMath::DivideAndRoundUp(Part.Amount, Discount);
		}
		return true;
	}

	void DiscountTime(UObject* Object, const TCHAR* Field)
	{
		if (float* Seconds = GetField<float>(Object, Field))
		{
			*Seconds /= Discount;
		}
	}

	/** Every concrete class under an Exosuit class, the class itself included, in name order. */
	TArray<UClass*> GetExosuitClasses(const TCHAR* BaseName)
	{
		TArray<UClass*> Classes;
		if (UClass* Base = FindExosuitClass(BaseName))
		{
			GetDerivedClasses(Base, Classes, true);
			Classes.Add(Base);
			Classes.RemoveAll([](const UClass* Class) { return Class->HasAnyClassFlags(CLASS_Abstract); });
			Classes.Sort([](const UClass& A, const UClass& B) { return A.GetName() < B.GetName(); });
		}
		return Classes;
	}

	/** Adds modules to a milestone's rewards: to its recipe reward if it has one, else in a new one. */
	void AddRecipeRewards(UObject* Milestone, const TArray<const TCHAR*>& RecipeNames)
	{
		TArray<TSubclassOf<UFGRecipe>> Recipes;
		for (const TCHAR* Name : RecipeNames)
		{
			if (UClass* Recipe = FindExosuitClass(Name))
			{
				Recipes.Add(Recipe);
				MovedRecipes.Add({ Milestone->GetClass(), Recipe });
			}
		}
		TArray<TObjectPtr<UFGUnlock>>* Unlocks = Recipes.Num() > 0 ? GetField<TArray<TObjectPtr<UFGUnlock>>>(Milestone, TEXT("mUnlocks")) : nullptr;
		if (!Unlocks)
		{
			return;
		}
		UFGUnlockRecipe* Reward = nullptr;
		for (const TObjectPtr<UFGUnlock>& Unlock : *Unlocks)
		{
			Reward = Reward ? Reward : Cast<UFGUnlockRecipe>(Unlock.Get());
		}
		if (!Reward)
		{
			// The game's own Blueprint, which carries how the HUB shows the reward.
			UClass* RewardClass = LoadClass<UFGUnlockRecipe>(nullptr, TEXT("/Game/FactoryGame/Unlocks/BP_UnlockRecipe.BP_UnlockRecipe_C"));
			if (!RewardClass)
			{
				UE_LOG(LogFicsitExosuitCheap, Error, TEXT("Recipe reward class not found"));
				return;  // UFECGameWorldModule still hands the modules out
			}
			KeepAlive(RewardClass);
			Reward = NewObject<UFGUnlockRecipe>(Milestone, RewardClass, TEXT("UnlockExosuitCheapRecipes"));
			KeepAlive(Reward);
			Unlocks->Insert(Reward, 0);
		}
		if (TArray<TSubclassOf<UFGRecipe>>* Given = GetField<TArray<TSubclassOf<UFGRecipe>>>(Reward, TEXT("mRecipes")))
		{
			for (const TSubclassOf<UFGRecipe>& Recipe : Recipes)
			{
				Given->AddUnique(Recipe);
			}
		}
	}
}

const TArray<FFECCosts::FMovedRecipe>& FFECCosts::GetMovedRecipes()
{
	return MovedRecipes;
}

void FFECCosts::Apply()
{
	// The changes are made to class defaults, which outlive the game instance: never divide twice.
	static bool bDone = false;
	if (bDone)
	{
		return;
	}
	bDone = true;

	int32 NumMilestones = 0;
	const TArray<FMilestone> Milestones = GetMilestones();
	for (UClass* Class : GetExosuitClasses(TEXT("FPASchematic_PowerArmor")))
	{
		UObject* Defaults = Class->GetDefaultObject();
		const FMilestone* Row = Milestones.FindByPredicate([Class](const FMilestone& M) { return Class->GetName() == M.ClassName; });
		DiscountTime(Defaults, TEXT("mTimeToComplete"));
		if (!Row)
		{
			NumMilestones += DiscountCost(Defaults, TEXT("mCost"));
			continue;
		}
		NumMilestones += SetCost(Defaults, TEXT("mCost"), Row->Cost);
		if (int32* Tier = GetField<int32>(Defaults, TEXT("mTechTier")))
		{
			*Tier = Row->Tier;
		}
		if (FText* Description = GetField<FText>(Defaults, TEXT("mDescription")))
		{
			*Description = Row->Description;
		}
		AddRecipeRewards(Defaults, Row->ExtraRecipes);
	}

	int32 NumRecipes = 0;
	const TArray<FRecipeCost> RecipeCosts = GetRecipeCosts();
	for (UClass* Class : GetExosuitClasses(TEXT("FPARecipeBase")))
	{
		UObject* Defaults = Class->GetDefaultObject();
		if (GetDefault<UFGRecipe>(Class)->GetProducts().Num() == 0)
		{
			continue;  // the shared base class
		}
		const FRecipeCost* Row = RecipeCosts.FindByPredicate([Class](const FRecipeCost& R) { return Class->GetName() == R.ClassName; });
		NumRecipes += Row ? SetCost(Defaults, TEXT("mIngredients"), Row->Cost) : DiscountCost(Defaults, TEXT("mIngredients"));
		DiscountTime(Defaults, TEXT("mManufactoringDuration"));
	}

	int32 NumResearch = 0;
	int32 PerTier[5] = {};
	const TArray<TArray<TArray<FCost>>> ResearchCosts = GetResearchCosts();
	for (UClass* Class : GetExosuitClasses(TEXT("FPAResearchSchematic")))
	{
		UObject* Defaults = Class->GetDefaultObject();
		const TArray<FItemAmount>* OldCost = GetField<TArray<FItemAmount>>(Defaults, TEXT("mCost"));
		const float* Seconds = GetField<float>(Defaults, TEXT("mTimeToComplete"));
		if (!OldCost || OldCost->Num() == 0 || !Seconds)
		{
			continue;  // the shared base class
		}
		// Each tier's mixes in turn, so neighbouring research doesn't all ask for the same parts.
		const int32 Tier = GetResearchTier(*Seconds);
		const TArray<TArray<FCost>>& Mixes = ResearchCosts[Tier];
		NumResearch += SetCost(Defaults, TEXT("mCost"), Mixes[PerTier[Tier]++ % Mixes.Num()]);
		DiscountTime(Defaults, TEXT("mTimeToComplete"));
	}

	if (UClass* FlightTree = FindExosuitClass(TEXT("FPAResearchTree_Flight")))
	{
		if (FText* Description = GetField<FText>(FlightTree->GetDefaultObject(), TEXT("mPreUnlockDescription")))
		{
			*Description = LOCTEXT("FlightTreePreDesc", "Complete the FICSIT Exosuit Mk.3 milestone (HUB, Tier 5) to research upgrades for the suit's flight modules.");
		}
	}

	UE_LOG(LogFicsitExosuitCheap, Log, TEXT("Exosuit costs lowered: %d milestones, %d recipes, %d research (by cost tier %d/%d/%d/%d/%d); %d modules moved to a milestone"),
		NumMilestones, NumRecipes, NumResearch, PerTier[0], PerTier[1], PerTier[2], PerTier[3], PerTier[4], MovedRecipes.Num());
}

#undef LOCTEXT_NAMESPACE
