// Fill out your copyright notice in the Description page of Project Settings.
#include "TileManager.h"

#include "Kismet/GameplayStatics.h"

void ATileManager::BeginPlay()
{
	Super::BeginPlay();
	_PlayerCameraManager = UGameplayStatics::GetPlayerController(GetWorld(), 0)->PlayerCameraManager;

	// 查找所有带tess标签的网格体
	TArray<AActor*> actors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), actors);

	for (AActor* actor : actors)
	{
		if (actor && actor->ActorHasTag(FName(_TagName)))
		{
			_NeedTessObjects.Add(actor);
		}
	}
}

void ATileManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATileManager::CalculateTileDatas()
{
	// 以摄像机为原型，进行XY平面空间划分

	// 计算LOD分级的同心圆半径, 更新瓦片数据
	/**
	 * 约束：
	 * r0 = _MinInitializeRadius;
	 * r(N-1) = _MinInitializeRadius + x * pow(N-1,4) = _MaxInitializeRadius
	 * x = (_MaxInitializeRadius - _MinInitializeRadius / pow(N-1,4)
	 */

	float a0 = _MinInitializeRadius;
	float a1 = (_MaxInitializeRadius - a0) / FMath::Pow(_MaxLodLevelCount - 1, 4.f);

	_TileDatas.Reset();
	for (int i = 0; i < _MaxLodLevelCount; i++)
	{
		float r0 = i - 1 < 0 ? a0 : a0 + a1 * FMath::Pow(i - 1, 4.f);
		float r1 = a0 + a1 * FMath::Pow(i, 4.f);
		_TileDatas.Add({i, i, r0, r1, _PlayerCameraManager->GetCameraLocation()});
	}
}
