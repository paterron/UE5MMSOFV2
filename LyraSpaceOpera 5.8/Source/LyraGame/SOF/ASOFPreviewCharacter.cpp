#include "ASOFPreviewCharacter.h"
#include "Cosmetics/LyraPawnComponent_CharacterParts.h"
#include "Cosmetics/LyraCharacterPartTypes.h"
#include "Animation/AnimSequence.h"

ASOFPreviewCharacter::ASOFPreviewCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASOFPreviewCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ASOFPreviewCharacter::SetupPreview(const TArray<TSoftClassPtr<UObject>>& InCharacterParts)
{
	// Parts anwenden
	if (ULyraPawnComponent_CharacterParts* PartsComp = FindComponentByClass<ULyraPawnComponent_CharacterParts>())
	{
		for (const TSoftClassPtr<UObject>& SoftPart : InCharacterParts)
		{
			if (UClass* PartClass = SoftPart.LoadSynchronous())
			{
				FLyraCharacterPart NewPart;
				NewPart.PartClass = PartClass;
				PartsComp->AddCharacterPart(NewPart);
			}
		}
	}

	// Idle-Animation abspielen
	if (USkeletalMeshComponent* Mesh2 = GetMesh())
	{
		if (UAnimSequence* Idle = IdleAnimation.LoadSynchronous())
		{
			Mesh2->PlayAnimation(Idle, true);
		}
	}
}