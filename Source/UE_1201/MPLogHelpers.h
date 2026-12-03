#pragma once

#include "CoreMinimal.h"
#include "Engine/World.h"

namespace MPLogHelpers
{
	inline FString GetNetModeString(const UObject* worldContext)
	{
		const UWorld* world = worldContext ? worldContext->GetWorld() : nullptr;

		if (!world) return TEXT("NoWorld");

		switch (world->GetNetMode())
		{
			case NM_Standalone     : return TEXT("Standalone");
			case NM_ListenServer   : return TEXT("ListenServer");
			case NM_DedicatedServer: return TEXT("DedicatedServer");
			case NM_Client         :
			{
				const int32 pieId = UE::GetPlayInEditorID();
				return pieId >= 0 ? FString::Printf(TEXT("Client%d"), pieId) : FString(TEXT("Client"));
			}
			default                : return TEXT("UnKnown");
		}
	}
}

#define MP_LOG(Format, ...) \
	UE_LOG(LogTemp, Warning, TEXT("[%s] %s : %s"), *MPLogHelpers::GetNetModeString(this), *GetName(), *FString::Printf(Format, ##__VA_ARGS__))