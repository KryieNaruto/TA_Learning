#pragma once
#include "GlobalShader.h"

class FTestShaderVS : public FGlobalShader
{
public:
	DECLARE_SHADER_TYPE(FTestShaderVS, Global);
	
	FTestShaderVS() {}
	FTestShaderVS(const ShaderMetaType::CompiledShaderInitializerType& initializer) : FGlobalShader(initializer)
	{}

	static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& parameters)
	{
		return IsFeatureLevelSupported(parameters.Platform, ERHIFeatureLevel::SM5);
	}
};
