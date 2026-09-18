#pragma once
#include "CoreMinimal.h"
#include "CommonStruct.generated.h"

USTRUCT()
// Lod瓦片数据，同心圆
struct FTileData
{
	GENERATED_BODY()
	int _Id = -1;
	int _LodLevel = 0;
	float _TileRadiusMin = 0;	// 内半径
	float _TileRadiusMax = 0;	// 外半径
	FVector _Origin = FVector::ZeroVector;
};
