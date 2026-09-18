#pragma once

#include "CoreMinimal.h"
#include "CommonStruct.h"
#include "TileManager.generated.h"

/**
 * 材质摄像机，用于传递材质参数。
 * 作用范围：所有带Tess标签的静态网格
 */
UCLASS()
class TA_LEARNING_API ATileManager : public AActor
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
public:
	UPROPERTY(EditAnywhere,Category = "Params")
	FString _TagName = "Tess";			// 作用标签
	UPROPERTY(EditAnywhere,Category = "Params")
	int _MaxLodLevelCount = 5;			// LOD数量
	UPROPERTY(EditAnywhere,Category = "Params")
	float _MinInitializeRadius = 0.1f;	// 最小初始半径(m);
	UPROPERTY(EditAnywhere,Category = "Params")
	float _MaxInitializeRadius = 40000;	// 最大初始半径(m)
private:
	TObjectPtr<APlayerCameraManager> _PlayerCameraManager;
	TArray<TObjectPtr<AActor>> _NeedTessObjects;	// 需要细分的网格体
	
	TArray<FTileData> _TileDatas;					// 瓦片数据
	
	void CalculateTileDatas();	// 计算瓦片数据
};
