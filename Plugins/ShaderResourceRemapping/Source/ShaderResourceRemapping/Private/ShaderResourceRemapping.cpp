// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShaderResourceRemapping.h"

#include "Engine/TextureRenderTarget2D.h"
#include "Interfaces/IPluginManager.h"
#include "ShaderResourceRemapping/Shaders/TestShaderPS.h"

#define LOCTEXT_NAMESPACE "FShaderResourceRemappingModule"

void FShaderResourceRemappingModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	// shader虚拟路径重映射
	FString ProjectShaderDir = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("_Content/_Resources/Shaders"));
	FString ProjectShaderDir2 = FPaths::Combine(
		IPluginManager::Get().FindPlugin(TEXT("ShaderResourceRemapping"))->GetBaseDir(), 
		TEXT("Resources/Shaders"));
	AddShaderSourceDirectoryMapping("/Shaders",ProjectShaderDir);
	AddShaderSourceDirectoryMapping("/PluginGlobalShaders",ProjectShaderDir2);
}

void FShaderResourceRemappingModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FShaderResourceRemappingModule, ShaderResourceRemapping);