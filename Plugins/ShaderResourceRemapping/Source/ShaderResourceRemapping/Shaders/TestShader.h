#pragma once

namespace TestShader
{
	void DrawToRenderTarget(bool enableCapture, UTextureRenderTarget2D* target, const FLinearColor& Color, const UObject* WorldContextObject);
};
