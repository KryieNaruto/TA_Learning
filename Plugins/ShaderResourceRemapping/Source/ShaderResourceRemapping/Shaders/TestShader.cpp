#include "TestShader.h"
#include "TestShaderPS.h"
#include "TestShaderVS.h"
#include "Engine/TextureRenderTarget2D.h"
#include "RenderCaptureInterface.h"

static void DrawToRenderTarget_RenderThread(bool enableCapture,
                                            FRHICommandListImmediate& RHICmdList,
                                            FTextureRenderTargetResource* outRenderTarget,
                                            const FLinearColor& InColor,
                                            ERHIFeatureLevel::Type FeatureLevel)
{
	check(IsInRenderingThread());

	// 启用捕获,析构时自动捕获
	if (enableCapture)
		RenderCaptureInterface::FScopedCapture RenderCapture(true, &RHICmdList, TEXT("TestCustomShaderPass"));

	FRHITexture* RenderTargetTexture = outRenderTarget->GetRenderTargetTexture();

	// Shader Resource View -> Render Target View ,只写->只读
	RHICmdList.Transition(FRHITransitionInfo(RenderTargetTexture, ERHIAccess::SRVMask, ERHIAccess::RTV));

	FRHIRenderPassInfo RPInfo(RenderTargetTexture, ERenderTargetActions::DontLoad_Store);
	RHICmdList.BeginRenderPass(RPInfo,TEXT("Test Draw to Render Target Global Shader"));
	{
		FGlobalShaderMap* GlobalShaderMap = GetGlobalShaderMap(FeatureLevel);
		TShaderMapRef<FTestShaderVS> vertexShader(GlobalShaderMap);
		TShaderMapRef<FTestShaderPS> pixelShader(GlobalShaderMap);

		// pipeline设置
		FGraphicsPipelineStateInitializer GraphicsPSOInit;
		RHICmdList.ApplyCachedRenderTargets(GraphicsPSOInit);
		GraphicsPSOInit.DepthStencilState = TStaticDepthStencilState<false, CF_Always>::GetRHI();
		GraphicsPSOInit.BlendState = TStaticBlendState<>::GetRHI();
		GraphicsPSOInit.PrimitiveType = PT_TriangleStrip;
		GraphicsPSOInit.RasterizerState = TStaticRasterizerState<FM_Solid>::GetRHI();
		GraphicsPSOInit.BoundShaderState.VertexDeclarationRHI = GetVertexDeclarationFVector4();
		GraphicsPSOInit.BoundShaderState.VertexShaderRHI = vertexShader.GetVertexShader();
		GraphicsPSOInit.BoundShaderState.PixelShaderRHI = pixelShader.GetPixelShader();
		SetGraphicsPipelineState(RHICmdList, GraphicsPSOInit, 0);

		RHICmdList.SetViewport(0, 0, 0, RenderTargetTexture->GetSizeX(), RenderTargetTexture->GetSizeY(),
		                       RenderTargetTexture->GetSizeZ());

		FRHIBatchedShaderParameters& ShaderParameters = RHICmdList.GetScratchShaderParameters();
		pixelShader->SetParameters(ShaderParameters, InColor);
		RHICmdList.SetBatchedShaderParameters(pixelShader.GetPixelShader(), ShaderParameters);

		// 绘制
		RHICmdList.DrawPrimitive(0, 2, 1);
	}
	RHICmdList.EndRenderPass();
	RHICmdList.Transition(FRHITransitionInfo(RenderTargetTexture, ERHIAccess::RTV, ERHIAccess::SRVMask));
}


void TestShader::DrawToRenderTarget(
	bool enableCapture,
	UTextureRenderTarget2D* target, 
	const FLinearColor& Color,
	const UObject* WorldContextObject)
{
	check(IsInGameThread());
	if (!target)
	{
		UE_LOG(LogTemp, Warning, TEXT("Out Render Target is empty"));
		return;
	}
	ERHIFeatureLevel::Type FeatureLevel = WorldContextObject->GetWorld()->Scene->GetFeatureLevel();

	if (FeatureLevel < ERHIFeatureLevel::SM5)
	{
		UE_LOG(LogTemp, Warning, TEXT("Requirs RHIFeatureLevel::SM5 which is unavailable"))
		return;
	}

	FTextureRenderTargetResource* rt = target->GameThread_GetRenderTargetResource();
	ENQUEUE_RENDER_COMMAND(DrawGlobalShaderTestCommand)(
		[enableCapture, rt,Color,FeatureLevel](FRHICommandListImmediate& rhicmd)
		{
			DrawToRenderTarget_RenderThread(enableCapture, rhicmd, rt, Color, FeatureLevel);
		}
	);
}
