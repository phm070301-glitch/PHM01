// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "PHM01/Public/SpartaEnemy.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeSpartaEnemy() {}

// Begin Cross Module References
ENGINE_API UClass* Z_Construct_UClass_ACharacter();
PHM01_API UClass* Z_Construct_UClass_ASpartaEnemy();
PHM01_API UClass* Z_Construct_UClass_ASpartaEnemy_NoRegister();
UPackage* Z_Construct_UPackage__Script_PHM01();
// End Cross Module References

// Begin Class ASpartaEnemy
void ASpartaEnemy::StaticRegisterNativesASpartaEnemy()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(ASpartaEnemy);
UClass* Z_Construct_UClass_ASpartaEnemy_NoRegister()
{
	return ASpartaEnemy::StaticClass();
}
struct Z_Construct_UClass_ASpartaEnemy_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "SpartaEnemy.h" },
		{ "ModuleRelativePath", "Public/SpartaEnemy.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxHealth_MetaData[] = {
		{ "Category", "Status" },
		{ "ModuleRelativePath", "Public/SpartaEnemy.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentHealth_MetaData[] = {
		{ "Category", "Status" },
		{ "ModuleRelativePath", "Public/SpartaEnemy.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentHealth;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASpartaEnemy>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASpartaEnemy_Statics::NewProp_MaxHealth = { "MaxHealth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASpartaEnemy, MaxHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxHealth_MetaData), NewProp_MaxHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASpartaEnemy_Statics::NewProp_CurrentHealth = { "CurrentHealth", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASpartaEnemy, CurrentHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentHealth_MetaData), NewProp_CurrentHealth_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ASpartaEnemy_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASpartaEnemy_Statics::NewProp_MaxHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASpartaEnemy_Statics::NewProp_CurrentHealth,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ASpartaEnemy_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_ASpartaEnemy_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_ACharacter,
	(UObject* (*)())Z_Construct_UPackage__Script_PHM01,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ASpartaEnemy_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ASpartaEnemy_Statics::ClassParams = {
	&ASpartaEnemy::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_ASpartaEnemy_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_ASpartaEnemy_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ASpartaEnemy_Statics::Class_MetaDataParams), Z_Construct_UClass_ASpartaEnemy_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_ASpartaEnemy()
{
	if (!Z_Registration_Info_UClass_ASpartaEnemy.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASpartaEnemy.OuterSingleton, Z_Construct_UClass_ASpartaEnemy_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ASpartaEnemy.OuterSingleton;
}
template<> PHM01_API UClass* StaticClass<ASpartaEnemy>()
{
	return ASpartaEnemy::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(ASpartaEnemy);
ASpartaEnemy::~ASpartaEnemy() {}
// End Class ASpartaEnemy

// Begin Registration
struct Z_CompiledInDeferFile_FID_UE5_Projects_PHM01_Source_PHM01_Public_SpartaEnemy_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ASpartaEnemy, ASpartaEnemy::StaticClass, TEXT("ASpartaEnemy"), &Z_Registration_Info_UClass_ASpartaEnemy, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASpartaEnemy), 731331367U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_UE5_Projects_PHM01_Source_PHM01_Public_SpartaEnemy_h_290969359(TEXT("/Script/PHM01"),
	Z_CompiledInDeferFile_FID_UE5_Projects_PHM01_Source_PHM01_Public_SpartaEnemy_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_UE5_Projects_PHM01_Source_PHM01_Public_SpartaEnemy_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
