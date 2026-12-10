// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MPCoinCollectorComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE_1201_API UMPCoinCollectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UMPCoinCollectorComponent();
};
