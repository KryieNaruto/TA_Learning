#pragma once
#include "CoreMinimal.h"
#include "RenderGameInstanceSubsystem.generated.h"

UCLASS()
class URenderGameInstanceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable,Category = "CustomRender", meta=(WorldContext = "WorldContextObject"))
	void DrawToTarget(bool enableCapture, UTextureRenderTarget2D* rt,const FLinearColor& color,const UObject* WorldContextObject);
	
};
