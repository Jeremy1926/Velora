#include "pch.h"
#include "Math/Rotator.h"
#include "Math/Quat.h"
#include "Math/TransformVectorized.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Scanner.h"

FVector FRotator::Vector() const
{
    static auto bInlined = Anchor::Exists()
        .Exec(TEXT("/Script/Engine.KismetMathLibrary:Conv_RotatorToVector"))
        .Find("sbb rax, 0xffffffffffffffff; mov [*+0x20], rax")
        .Get();

    if (bInlined)
    {
        auto CP = cos(Pitch * 0.017453292519943295);

        return FVector((float)(CP * cos(Yaw * 0.017453292519943295)), (float)(CP * sin(Yaw * 0.017453292519943295)), (float)sin(Pitch * 0.017453292519943295));
    }

    static auto Vector = Anchor::Function<TGameValue<FVector>* (*)(const TGameValue<FRotator>&, TGameValue<FVector>*)>(TEXT("FRotator::Vector"))
        .Exec(TEXT("/Script/Engine.KismetMathLibrary:Conv_RotatorToVector"))
        .Find("setnz *; add r*, r*; mov [*+0x20], *; call 0x*; movaps xmm2, xmm0")
        .Pattern("48 89 5C 24 08 57 48 83 EC 40 F2 0F 10 0D ? ? ? ? 48 8B FA F2 0F 10 01 48 8B D9 44 0F 29 44 24 30 44 0F 29 4C 24 20 E8 ? ? ? ? 0F 28 D0 0F 57 C0 F2 0F 59 15 ? ? ? ? F2 0F 10 C2 E8")
        .Or()
        .Native(TEXT("/Script/Engine.KismetMathLibrary:Conv_RotatorToVector"))
        .Get();

    TGameValue<FVector> Result;

    return Vector(*this, &Result)->Get();
}

FRotator FVector::ToOrientationRotator() const
{
    static auto ToOrientationRotator = Anchor::Function<TGameValue<FRotator>* (*)(const TGameValue<FVector>&, TGameValue<FRotator>*)>(TEXT("FVector::ToOrientationRotator"))
        .Pattern("48 89 5C 24 08 57 48 83 EC 50 0F 29 74 24 40 48 8B DA 0F 29 7C 24 30 0F 57 F6 F2 0F 10 79 08 48 8B F9 44 0F 29 44 24 20 F2 44 0F 10 01 66 44 0F 2E C6 75 ? 66 0F 2E FE 75 ? 0F 57 C0 EB ? 41 0F 28 C8 0F 28 C7 E8")
        .Or()
        .Exec(TEXT("/Script/Engine.KismetMathLibrary:Conv_VectorToRotator"))
        .Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *")
        .Native(TEXT("/Script/Engine.KismetMathLibrary:Conv_Vector4ToRotator"))
        .Or()
        .Pattern("48 8B C4 48 89 58 08 57 48 83 EC 50 0F 29 70 E8 48 8B DA 0F 29 78 D8 0F 57 F6 F2 0F 10 79 08 48 8B F9 44 0F 29 40 C8 F2 44 0F 10 01 66 44 0F 2E C6 74 ? 41 0F 28 C8 0F 28 C7 E8")
        .Or()
        .Native(TEXT("/Script/Engine.KismetMathLibrary:Conv_VectorToRotator"))
        .Get();

    TGameValue<FRotator> Result;

    return ToOrientationRotator(*this, &Result)->Get();
}

FQuat FRotator::Quaternion() const
{
    float SP = sinf(Pitch * 0.008726646f);
    float CP = cosf(Pitch * 0.008726646f);
    float SY = sinf(Yaw * 0.008726646f);
    float CY = cosf(Yaw * 0.008726646f);
    float SR = sinf(Roll * 0.008726646f);
    float CR = cosf(Roll * 0.008726646f);

    FQuat RotationQuat;
    RotationQuat.X = CR * SP * SY - SR * CP * CY;
    RotationQuat.Y = -CR * SP * CY - SR * CP * SY;
    RotationQuat.Z = CR * CP * SY - SR * SP * CY;
    RotationQuat.W = CR * CP * CY + SR * SP * SY;

    return RotationQuat;
}

FRotator FQuat::Rotator() const
{
    static auto ComponentToWorld = Anchor::Offset(TEXT("USceneComponent::ComponentToWorld.Translation"))
        .Exec(TEXT("/Script/Engine.Actor:K2_GetActorLocation"))
        .Has("lea rdx, [rsp+0x*]; call 0x*; mov?ps xmm*, [rsp+0x*]")
        .Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentLocation"))
        .Find("mov?ps xmm*, [rcx+0x*]")
        .Or()
        .Exec(TEXT("/Script/Engine.Actor:K2_GetActorLocation"))
        .Find("mov?ps xmm*, [*+0x*]")
        .Disp();
    static auto ComponentRotation = std::format("movups xmm*, [rcx+{:#x}]", (int32)ComponentToWorld - (UE::LWC::IsEnabled() ? (int32)sizeof(FQuat4d) : (int32)sizeof(VectorRegister)));

    static auto Rotator = Anchor::Function<TGameValue<FRotator>* (*)(const TGameValue<FQuat>&, TGameValue<FRotator>*)>(TEXT("FQuat::Rotator"))
        .If(::Anchor::Exists().Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation")).Find("setnz *").Find("add [*+0x20], *").Find("call 0x*").Target().Has("movups xmm*, [rcx+0x1c0]").Or().Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation")).Find("setnz *").Find("add [*+0x20], *").Find("call 0x*").Target().Has("movups xmm*, [rcx+0x1d0]").Or().Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation")).Find("setnz *").Find("add [*+0x20], *").Find("call 0x*").Target().Has(ComponentRotation).Get())
        .Native(TEXT("/Script/Engine.KismetMathLibrary:Quat_Rotator"))
        .Or()
        .If(!::Anchor::Exists().Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation")).Find("cmp *, 0x1; sbb *, 0xffffffffffffffff; mov [*+0x20], *").Get())
        .Exec(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation"))
        .Find("setnz *")
        .Find("add [*+0x20], *")
        .Find("call 0x*")
        .Target()
        .Or()
        .Native(TEXT("/Script/Engine.SceneComponent:K2_GetComponentRotation"))
        .Call()
        .Or()
        .Native(TEXT("/Script/Engine.KismetMathLibrary:Quat_Rotator"))
        .Get();

    TGameValue<FRotator> Result;

    return Rotator(*this, &Result)->Get();
}

FQuat FQuat::Slerp(const FQuat& Quat1, const FQuat& Quat2, float Slerp)
{
    const float RawCosom = Quat1.X * Quat2.X + Quat1.Y * Quat2.Y + Quat1.Z * Quat2.Z + Quat1.W * Quat2.W;
    const float Cosom = FMath::Abs(RawCosom);
    float Scale0 = 1.f - Slerp;
    float Scale1 = Slerp;

    if (Cosom < 0.9999f)
    {
        const float Omega = acosf(Cosom);
        const float InvSin = 1.f / sinf(Omega);

        Scale0 = sinf(Scale0 * Omega) * InvSin;
        Scale1 = sinf(Scale1 * Omega) * InvSin;
    }

    if (RawCosom < 0.f)
        Scale1 = -Scale1;

    const FQuat Result(Scale0 * Quat1.X + Scale1 * Quat2.X, Scale0 * Quat1.Y + Scale1 * Quat2.Y, Scale0 * Quat1.Z + Scale1 * Quat2.Z, Scale0 * Quat1.W + Scale1 * Quat2.W);
    const float SquareSum = Result.X * Result.X + Result.Y * Result.Y + Result.Z * Result.Z + Result.W * Result.W;

    if (SquareSum < 1.e-8f)
        return FQuat::Identity;

    const float Scale = FMath::InvSqrt(SquareSum);

    return FQuat(Result.X * Scale, Result.Y * Scale, Result.Z * Scale, Result.W * Scale);
}

const FTransform FTransform::Identity;

const FQuat FQuat::Identity(0, 0, 0, 1);

FVector FMath::VRand()
{
    static auto VRand = Anchor::Function<TGameValue<FVector>* (*)(TGameValue<FVector>*)>(TEXT("UKismetMathLibrary::RandomUnitVector"))
        .Native(TEXT("/Script/Engine.KismetMathLibrary:RandomUnitVector"))
        .Optional()
        .Get();

    if (VRand)
    {
        TGameValue<FVector> Result;

        return VRand(&Result)->Get();
    }

    FVector Direction(0.0f, 0.0f, 0.0f);

    do
    {
        Direction = FVector(FRand() * 2.0f - 1.0f, FRand() * 2.0f - 1.0f, FRand() * 2.0f - 1.0f);
    }
    while (Direction.SizeSquared() > 1.0f || Direction.SizeSquared() < 0.0001f);

    return Direction * (1.0f / Sqrt(Direction.SizeSquared()));
}

FVector FMath::VRandCone(FVector const& Dir, float ConeHalfAngleRad)
{
    static auto VRandCone = Anchor::Function<TGameValue<FVector>* (*)(TGameValue<FVector>*, const TGameValue<FVector>&, float)>(TEXT("FMath::VRandCone"))
        .Native(TEXT("/Script/Engine.KismetMathLibrary:RandomUnitVectorInCone"))
        .Or()
        .Native(TEXT("/Script/Engine.KismetMathLibrary:RandomUnitVectorInConeInRadians"))
        .Get();

    TGameValue<FVector> Result;

    return VRandCone(&Result, Dir, ConeHalfAngleRad)->Get();
}

bool UE::LWC::IsEnabled()
{
    static auto bEnabled = []
    {
        auto Vector = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/CoreUObject.Vector"));

        return Vector && Vector->GetPropertiesSize() == (int32)sizeof(FVector3d);
    }();

    return bEnabled;
}

bool UE::CompactSet::IsEnabled()
{
    static auto bEnabled = []
    {
        auto Set_Clear = (UStruct*)StaticFindObject(nullptr, nullptr, TEXT("/Script/Engine.BlueprintSetLibrary:Set_Clear"));

        return Set_Clear && Set_Clear->GetPropertiesSize() == (int32)sizeof(TCompactSet<int32>);
    }();

    return bEnabled;
}

bool UsesPointerHash64()
{
    static auto bMurmurFinalize64 = Anchor::Exists()
        .Exec(TEXT("/Script/EnhancedInput.EnhancedInputUserSettings:IsMappingContextRegistered"))
        .Find("mov *, 0xff51afd7ed558ccd")
        .Get();

    return bMurmurFinalize64 || UE::CompactSet::IsEnabled();
}
