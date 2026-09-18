#include "RenderGameInstanceSubsystem.h"

#include "ShaderResourceRemapping/Shaders/TestShader.h"
#include "Tests/AutomationCommon.h"

void URenderGameInstanceSubsystem::DrawToTarget(bool enableCapture, UTextureRenderTarget2D* rt,const FLinearColor& color,const UObject* WorldContextObject)
{
	UWorld* world = WorldContextObject->GetWorld();
	if (world)
	{
		TestShader::DrawToRenderTarget(
			enableCapture, 
			rt,
			color,
			world);
	}
}
