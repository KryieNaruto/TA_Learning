#pragma once
#include "GlobalShader.h"
#include "RenderTracing.h"
#include "TestShaderVS.h"

class FTestShaderPS : public FGlobalShader
{
	DECLARE_SHADER_TYPE(FTestShaderPS,Global);
public:
	
	FTestShaderPS() {};
	FTestShaderPS(const ShaderMetaType::CompiledShaderInitializerType& initializer) : FGlobalShader(initializer)
	{
		MyColor.Bind(initializer.ParameterMap,TEXT("MyColor"),SPF_Mandatory);
	}
	
	static void ModifyCompilationEnvironment(const FGlobalShaderPermutationParameters& parameters, FShaderCompilerEnvironment& outEnv)
	{
		FGlobalShader::ModifyCompilationEnvironment(parameters,outEnv);
		outEnv.SetDefine(TEXT("MY_DEFINE"),1);
	}
	
	static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& parameters)
	{
		return IsFeatureLevelSupported(parameters.Platform, ERHIFeatureLevel::SM5);
	}
	
	void SetParameters(FRHIBatchedShaderParameters& BatchedParameters,const FLinearColor& Color) const
	{
		SetShaderValue(BatchedParameters,MyColor,Color);
	}

private:
	LAYOUT_FIELD(FShaderParameter,MyColor);
};
