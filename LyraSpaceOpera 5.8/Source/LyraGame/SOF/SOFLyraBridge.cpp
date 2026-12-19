// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "SOFLyraBridge.h"

#include "SOFModManager.h"
#include "SOFContentRegistry.h"
#include "DATA/SOFWeaponDefinition.h"
#include "DATA/SOFQuestDefinition.h"
#include "DATA/SOFCharacterDefinition.h"
#include "DATA/SOFProfessionDefinition.h"

#include "SOFCharacterSelectionSubsystem.h"
#include "SOFProfessionSelectionSubsystem.h"

#include "SOFQuestSubsystem.h"

#include "Inventory/LyraInventoryManagerComponent.h"
#include "Inventory/LyraInventoryItemDefinition.h"
#include "Inventory/LyraInventoryItemInstance.h"
#include "Equipment/LyraQuickBarComponent.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "TimerManager.h"

#include "AbilitySystem/LyraAbilitySet.h"
#include "Input/LyraInputConfig.h"
#include "Camera/LyraCameraMode.h"
#include "AbilitySystem/LyraAbilityTagRelationshipMapping.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "Cosmetics/LyraPawnComponent_CharacterParts.h"   // oder der korrekte Header für Character Parts
#include "GameFramework/PlayerState.h"

#include "AbilitySystem/LyraAbilitySet.h"
#include "Cosmetics/LyraCharacterPartTypes.h"
#include "Cosmetics/LyraPawnComponent_CharacterParts.h"
#include "AbilitySystemComponent.h"

#include "AbilitySystem/LyraAbilitySystemComponent.h"
#include "AbilitySystem/LyraAbilitySet.h"
#include "Cosmetics/LyraCharacterPartTypes.h"
#include "Cosmetics/LyraPawnComponent_CharacterParts.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"

#include "Player/LyraPlayerState.h"
#include "Character/LyraPawnData.h"
#include "GameFramework/PlayerController.h"

#include "DATA/SOFCharacterDefinition.h"

#include "INTERACTABLES/SOFInteractableActor.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"


void USOFLyraBridge::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	RegisterConsoleCommands();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
		{
			Selection->OnCharacterSelected.AddDynamic(this, &USOFLyraBridge::OnCharacterSelected);
		}

		if (USOFProfessionSelectionSubsystem* ProfSelection = GI->GetSubsystem<USOFProfessionSelectionSubsystem>())
		{
			ProfSelection->OnProfessionSelected.AddDynamic(this, &USOFLyraBridge::OnProfessionSelected);
		}

		// ... bestehende Bindings ...

			if (USOFCharacterSelectionSubsystem* Sel = GI->GetSubsystem<USOFCharacterSelectionSubsystem>())
			{
				Sel->OnPreviewRequested.AddDynamic(this, &USOFLyraBridge::OnPreviewRequested);
			}
	}

	// Button Press Interaction
	// Nach dem Start den Input binden
	if (UWorld* World = GetWorld())
	{
		//World->GetTimerManager().SetTimerForNextTick([this]()
		//	{
		//		BindInteractInput();
		//	});

		//FTimerHandle TimerHandle;
		//World->GetTimerManager().SetTimer(TimerHandle, [this]()
		//	{
		//		BindInteractInput();
		//	}, 1.0f, false);

		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, this, &USOFLyraBridge::TryBindInteractInput, 2.0f, false);
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: LyraBridge initialized"));
}

void USOFLyraBridge::Deinitialize()
{
	UnregisterConsoleCommands();
	Super::Deinitialize();
}

bool USOFLyraBridge::GiveWeaponToLocalPlayer(FName WeaponId)
{
	UGameInstance* GI = GetGameInstance();
	if (!GI)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No GameInstance"));
		return false;
	}

	USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>();
	if (!ModManager)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ModManager subsystem not found"));
		return false;
	}

	USOFContentRegistry* Registry = ModManager->GetContentRegistry();
	if (!Registry)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: ContentRegistry is null"));
		return false;
	}

	USOFWeaponDefinition* WeaponDef = Registry->FindWeapon(WeaponId);
	if (!WeaponDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' not found in registry"), *WeaponId.ToString());
		return false;
	}

	if (WeaponDef->LyraInventoryItemDefinition.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Weapon '%s' has no LyraInventoryItemDefinition assigned"), *WeaponId.ToString());
		return false;
	}

	UClass* ItemClass = WeaponDef->LyraInventoryItemDefinition.LoadSynchronous();
	if (!ItemClass || !ItemClass->IsChildOf(ULyraInventoryItemDefinition::StaticClass()))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load valid LyraInventoryItemDefinition for '%s'"), *WeaponId.ToString());
		return false;
	}

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No local PlayerController"));
		return false;
	}

	ULyraInventoryManagerComponent* Inventory = PC->FindComponentByClass<ULyraInventoryManagerComponent>();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: No InventoryManagerComponent on PlayerController"));
		return false;
	}

	ULyraInventoryItemInstance* ItemInstance = Inventory->AddItemDefinition(ItemClass, 1);
	if (!ItemInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: AddItemDefinition failed for '%s'"), *WeaponId.ToString());
		return false;
	}

	// Put into QuickBar and equip
	if (ULyraQuickBarComponent* QuickBar = PC->FindComponentByClass<ULyraQuickBarComponent>())
	{
		const int32 FreeSlot = QuickBar->GetNextFreeItemSlot();
		if (FreeSlot != INDEX_NONE)
		{
			QuickBar->AddItemToSlot(FreeSlot, ItemInstance);
			QuickBar->SetActiveSlotIndex(FreeSlot);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF: No free QuickBar slot"));
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF: Gave weapon '%s' to local player"), *WeaponId.ToString());
	return true;
}

// Character Selection Handling
void USOFLyraBridge::OnCharacterSelected(USOFCharacterDefinition* SelectedCharacter)
{
	if (!SelectedCharacter) return;

	UE_LOG(LogTemp, Warning, TEXT("SOF: Character selected: %s (waiting for profession)"), *SelectedCharacter->CharacterId.ToString());
	// Hier bewusst nichts weiter – Level-Start kommt erst nach Profession
}

// Profession Selection Handling
void USOFLyraBridge::OnProfessionSelected(USOFProfessionDefinition* Profession)
{
	if (!Profession) return;

	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	// 1. Starter Quest starten
	if (!Profession->StarterQuestId.IsNone())
	{
		if (USOFQuestSubsystem* QuestSys = GI->GetSubsystem<USOFQuestSubsystem>())
		{
			QuestSys->StartQuest(Profession->StarterQuestId);
			UE_LOG(LogTemp, Warning, TEXT("SOF: Started origin quest '%s'"), *Profession->StarterQuestId.ToString());
		}
	}

	// 2. Ersten Planet laden
	FName PlanetToLoad = NAME_None;

	if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
	{
		if (USOFContentRegistry* Registry = ModManager->GetContentRegistry())
		{
			TArray<USOFPlanetDefinition*> Planets = Registry->GetAllPlanets();
			if (Planets.Num() > 0 && Planets[0])
			{
				PlanetToLoad = Planets[0]->PlanetId;
			}
		}
	}

	if (!PlanetToLoad.IsNone())
	{
		if (USOFModManager* ModManager = GI->GetSubsystem<USOFModManager>())
		{
			ModManager->TravelToPlanetById(PlanetToLoad);
			UE_LOG(LogTemp, Warning, TEXT("SOF: Traveling to %s"), *PlanetToLoad.ToString());
		}
	}

	// 3. Charakter nach kurzer Verzögerung anwenden
	FTimerHandle TimerHandle;
	GI->GetTimerManager().SetTimer(TimerHandle, [this]()
		{
			ApplySelectedCharacterToPlayer();

			if (UGameInstance* GI = GetGameInstance())
			{
				if (APlayerController* PC = GI->GetFirstLocalPlayerController())
				{
					FInputModeGameOnly InputMode;
					//InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways); // oder LockOnCapture
					PC->SetInputMode(InputMode);
					PC->bShowMouseCursor = false;

					if (APawn* Pawn = PC->GetPawn())
					{
						Pawn->EnableInput(PC);
					}
				}
			}

		}, 1.5f, false);
}

void USOFLyraBridge::ApplySelectedCharacterToPlayer()
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>();
	if (!Selection || !Selection->GetSelectedCharacter())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No character selected"));
		return;
	}

	USOFCharacterDefinition* CharacterDef = Selection->GetSelectedCharacter();
	if (CharacterDef->LyraPawnData.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No LyraPawnData set on character"));
		return;
	}

	ULyraPawnData* PawnData = Cast<ULyraPawnData>(CharacterDef->LyraPawnData.LoadSynchronous());
	if (!PawnData)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load LyraPawnData"));
		return;
	}

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC) return;

	ALyraPlayerState* LyraPS = PC->GetPlayerState<ALyraPlayerState>();
	if (!LyraPS)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No LyraPlayerState"));
		return;
	}

	// PawnData setzen
	LyraPS->SetPawnData(PawnData);
	UE_LOG(LogTemp, Warning, TEXT("SOF: Set PawnData to %s"), *PawnData->GetName());

	// Player neu starten ? Lyra spawnt den Pawn korrekt
	PC->ServerRestartPlayer();

	/*
	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	USOFCharacterSelectionSubsystem* Selection = GI->GetSubsystem<USOFCharacterSelectionSubsystem>();
	if (!Selection || !Selection->GetSelectedCharacter())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: No character selected"));
		return;
	}

	USOFCharacterDefinition* Character = Selection->GetSelectedCharacter();
	if (Character->CharacterClass.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Selected character has no CharacterClass"));
		return;
	}

	UClass* PawnClass = Character->CharacterClass.LoadSynchronous();
	if (!PawnClass || !PawnClass->IsChildOf(APawn::StaticClass()))
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Invalid CharacterClass for '%s'"), *Character->CharacterId.ToString());
		return;
	}

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC) return;

	UWorld* World = GetWorld();
	if (!World) return;

	// Default Pawn Class setzen (wirkt beim nächsten Restart)
	if (AGameModeBase* GameMode = World->GetAuthGameMode())
	{
		GameMode->DefaultPawnClass = PawnClass;
		UE_LOG(LogTemp, Warning, TEXT("SOF: Set DefaultPawnClass to %s"), *PawnClass->GetName());
	}

	// Bestehenden Pawn zerstören und neu spawnen
	if (APawn* CurrentPawn = PC->GetPawn())
	{
		CurrentPawn->Destroy();
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	APawn* NewPawn = World->SpawnActor<APawn>(PawnClass, PC->GetSpawnLocation(), PC->GetControlRotation(), SpawnParams);
	if (NewPawn)
	{
		PC->Possess(NewPawn);
		UE_LOG(LogTemp, Warning, TEXT("SOF: Spawned and possessed character '%s'"), *Character->CharacterId.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Failed to spawn character '%s'"), *Character->CharacterId.ToString());
	}*/
}

void USOFLyraBridge::RegisterConsoleCommands()
{
	ConsoleCommands.Add(IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("SOF.GiveWeapon"),
		TEXT("Give a registered SOF weapon to the local player"),
		FConsoleCommandWithArgsDelegate::CreateLambda([this](const TArray<FString>& Args)
		{
			if (Args.Num() < 1)
			{
				UE_LOG(LogTemp, Warning, TEXT("Usage: SOF.GiveWeapon <WeaponId>"));
				return;
			}
			GiveWeaponToLocalPlayer(FName(*Args[0]));
		}),
		ECVF_Default
	));
}

void USOFLyraBridge::UnregisterConsoleCommands()
{
	for (IConsoleObject* Cmd : ConsoleCommands)
	{
		IConsoleManager::Get().UnregisterConsoleObject(Cmd);
	}
	ConsoleCommands.Empty();
}


void USOFLyraBridge::ApplyPreviewCharacterParts(AActor* PreviewActor, USOFCharacterDefinition* CharacterDef)
{
	if (!PreviewActor || !CharacterDef) return;

	// Component suchen oder erstellen
	ULyraPawnComponent_CharacterParts* PartsComp = PreviewActor->FindComponentByClass<ULyraPawnComponent_CharacterParts>();

	if (!PartsComp)
	{
		// Component manuell hinzufügen
		PartsComp = NewObject<ULyraPawnComponent_CharacterParts>(PreviewActor);
		if (PartsComp)
		{
			PartsComp->RegisterComponent();
			PreviewActor->AddInstanceComponent(PartsComp);
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Created CharacterParts component"));
		}
	}

	if (!PartsComp)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF Preview: Failed to get or create Parts component"));
		return;
	}

	// Parts hinzufügen
	for (const TSoftClassPtr<UObject>& SoftPart : CharacterDef->CharacterParts)
	{
		if (UClass* PartClass = SoftPart.LoadSynchronous())
		{
			FLyraCharacterPart NewPart;
			NewPart.PartClass = PartClass;
			PartsComp->AddCharacterPart(NewPart);
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Added part %s"), *PartClass->GetName());
		}
	}



	FTimerHandle AnimTimer;
	PreviewActor->GetWorld()->GetTimerManager().SetTimer(AnimTimer, [PreviewActor]()
		{
			// Alle Skeletal Mesh Components durchsuchen
			TArray<USkeletalMeshComponent*> MeshComps;
			PreviewActor->GetComponents<USkeletalMeshComponent>(MeshComps);

			UAnimSequence* IdleAnim = LoadObject<UAnimSequence>(nullptr,
				TEXT("/Game/Characters/Heroes/Mannequin/Animations/Actions/MM_Dash_Forward"));

			if (!IdleAnim)
			{
				UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Idle anim not found"));
				return;
			}

			for (USkeletalMeshComponent* MeshComp : MeshComps)
			{
				if (MeshComp && MeshComp->GetSkeletalMeshAsset())
				{
					MeshComp->PlayAnimation(IdleAnim, true);
					UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Playing anim on %s"), *MeshComp->GetName());
				}
			}
		}, 0.2f, false);


	/*
	// Animation abspielen
	if (USkeletalMeshComponent* MeshComp = PreviewActor->FindComponentByClass<USkeletalMeshComponent>())
	{
		// Idle-Animation laden (Pfad anpassen)
		UAnimSequence* IdleAnim = LoadObject<UAnimSequence>(nullptr,
			//TEXT("/Game/Characters/Heroes/Mannequin/Animations/Actions/AM_MF_Emote_FingerGuns"));
			TEXT("/Game/Characters/Heroes/Mannequin/Animations/Actions/MM_Dash_Forward"));

		if (IdleAnim)
		{
			MeshComp->PlayAnimation(IdleAnim, true); // true = loop
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Playing idle animation"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Idle animation not found"));
		}
	}*/


	/*
	if (!PreviewActor || !CharacterDef)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF Preview: Invalid actor or def"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Actor = %s"), *PreviewActor->GetName());
	UE_LOG(LogTemp, Warning, TEXT("SOF Preview: CharacterParts count = %d"), CharacterDef->CharacterParts.Num());

	ULyraPawnComponent_CharacterParts* PartsComp = PreviewActor->FindComponentByClass<ULyraPawnComponent_CharacterParts>();
	if (!PartsComp)
	{
		UE_LOG(LogTemp, Error, TEXT("SOF Preview: No ULyraPawnComponent_CharacterParts found"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Parts component found"));

	int32 Added = 0;
	for (const TSoftClassPtr<UObject>& SoftPart : CharacterDef->CharacterParts)
	{
		if (SoftPart.IsNull())
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: SoftPart is null"));
			continue;
		}

		UClass* PartClass = SoftPart.LoadSynchronous();
		if (!PartClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Failed to load part class"));
			continue;
		}

		FLyraCharacterPart NewPart;
		NewPart.PartClass = PartClass;
		PartsComp->AddCharacterPart(NewPart);
		Added++;

		UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Added part %s"), *PartClass->GetName());
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Total parts added = %d"), Added);
	*/
	/*
	if (!PreviewActor || !CharacterDef)
	{
		return;
	}

	ULyraPawnComponent_CharacterParts* PartsComp = PreviewActor->FindComponentByClass<ULyraPawnComponent_CharacterParts>();
	if (!PartsComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF Preview: No CharacterParts component on %s"), *PreviewActor->GetName());
		return;
	}

	for (const TSoftClassPtr<UObject>& SoftPart : CharacterDef->CharacterParts)
	{
		if (UClass* PartClass = SoftPart.LoadSynchronous())
		{
			FLyraCharacterPart NewPart;
			NewPart.PartClass = PartClass;
			PartsComp->AddCharacterPart(NewPart);

			UE_LOG(LogTemp, Log, TEXT("SOF Preview: Added part %s"), *PartClass->GetName());
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("SOF Preview: Applied %d parts"), CharacterDef->CharacterParts.Num());
	*/
}

void USOFLyraBridge::OnPreviewRequested(AActor* PreviewActor, USOFCharacterDefinition* CharacterDef)
{
	ApplyPreviewCharacterParts(PreviewActor, CharacterDef);
}

// Button Press Interaction
void USOFLyraBridge::BindInteractInput()
{
	/*if (APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController())
	{
		if (PC->InputComponent)
		{
			//PC->InputComponent->BindKey(EKeys::E, IE_Pressed, this, &USOFLyraBridge::OnInteractPressed);
			PC->InputComponent->BindKey(EKeys::N, IE_Pressed, this, &USOFLyraBridge::OnInteractPressed);
		}
	}*/

	/*if (UGameInstance* GI = GetGameInstance())
	{
		if (APlayerController* PC = GI->GetFirstLocalPlayerController())
		{
			if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PC->InputComponent))
			{
				// Temporäres Input Action erstellen (oder besser: eines aus einem InputConfig laden)
				if (!InteractAction)
				{
					InteractAction = NewObject<UInputAction>(this);
					InteractAction->ValueType = EInputActionValueType::Boolean;
				}

				EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &USOFLyraBridge::OnInteractPressed);

				// Mapping Context hinzufügen
				if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
				{
					// Hier müsstest du einen Mapping Context erstellen und E-Taste darauf mappen
					// Oder einen bestehenden aus Lyra nutzen
				}

				UE_LOG(LogTemp, Log, TEXT("SOF: Enhanced Interact input bound"));
			}
		}
	}*/

	/*
	UE_LOG(LogTemp, Warning, TEXT("SOF: BindInteractInput called"));

	if (UGameInstance* GI = GetGameInstance())
	{
		if (APlayerController* PC = GI->GetFirstLocalPlayerController())
		{
			UE_LOG(LogTemp, Warning, TEXT("SOF: Got PlayerController"));
			if (PC->InputComponent)
			{
				UE_LOG(LogTemp, Warning, TEXT("SOF: InputComponent is valid"));
				PC->InputComponent->BindKey(EKeys::E, IE_Pressed, this, &USOFLyraBridge::OnInteractPressed);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("SOF: InputComponent is NULL"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("SOF: No PlayerController"));
		}
	}*/

	if (UGameInstance* GI = GetGameInstance())
	{
		if (APlayerController* PC = GI->GetFirstLocalPlayerController())
		{
			SetupEnhancedInteract(PC);
		}
	}
}

void USOFLyraBridge::SetupEnhancedInteract(APlayerController* PC)
{
	if (!PC) return;

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PC->InputComponent);
	if (!EnhancedInput) return;

	// Input Action erzeugen (falls noch nicht vorhanden)
	if (!InteractAction)
	{
		InteractAction = NewObject<UInputAction>(this);
		InteractAction->ValueType = EInputActionValueType::Boolean;
	}

	// Action binden
	EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &USOFLyraBridge::OnInteractPressed);

	// Mapping Context erstellen und E-Taste darauf legen
	UInputMappingContext* IMC = NewObject<UInputMappingContext>(this);
	//IMC->MapKey(InteractAction, EKeys::E);
	IMC->MapKey(InteractAction, EKeys::N);

	// Mapping Context dem Local Player hinzufügen
	if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			//Subsystem->AddMappingContext(IMC, 0);
			Subsystem->AddMappingContext(IMC, 10); // Höhere Priorität als Standard-Mappings
			UE_LOG(LogTemp, Warning, TEXT("SOF: Enhanced Interact bound to E"));
		}
	}
}

void USOFLyraBridge::OnInteractPressed()
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) return;

	APlayerController* PC = GI->GetFirstLocalPlayerController();
	if (!PC) return;

	APawn* Pawn = PC->GetPawn();
	if (!Pawn) return;

	FVector Start = Pawn->GetActorLocation();
	FVector End = Start + Pawn->GetActorForwardVector() * 200.f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Pawn);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		if (ASOFInteractableActor* Interactable = Cast<ASOFInteractableActor>(Hit.GetActor()))
		{
			Interactable->Interact(Pawn);
			UE_LOG(LogTemp, Log, TEXT("SOF: Interacted with %s"), *Interactable->GetName());
		}
	}
}

void USOFLyraBridge::OnProfessionLevelStreamed()
{
	// Level ist fertig → Interact binden
	BindInteractInput();
}

void USOFLyraBridge::TryBindInteractInput()
{
	if (APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController())
	{
		if (!PC->bShowMouseCursor)  // Spieler ist im Gameplay
		{
			BindInteractInput();
			//return;
		}
	}

	// Noch nicht im Gameplay → nochmal versuchen
	if (UWorld* World = GetWorld())
	{
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, this, &USOFLyraBridge::TryBindInteractInput, 1.0f, false);
	}
}