#include "C_CPP_PMCOperator1.h"
#include "HumanoidController.h"
#include "Animation/AnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"

AC_CPP_PMCOperator1::AC_CPP_PMCOperator1() 
{
    PrimaryActorTick.bCanEverTick = true;

    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    Capsule->InitCapsuleSize(34.f, 88.f);
    Capsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Capsule->SetCollisionObjectType(ECC_Pawn);
    Capsule->SetCollisionResponseToAllChannels(ECR_Block);
    Capsule->SetSimulatePhysics(false);
    RootComponent = Capsule;

    Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> SKM(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny"));

    if (SKM.Succeeded())
    {
        Mesh->SetSkeletalMesh(SKM.Object);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load a skeletal mesh : C_CPP_PMC_Operator1"));
    }

    Mesh->SetupAttachment(RootComponent);
    Mesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
    Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    Mesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    Mesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 320.0f;
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 10.f;
    SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 60.f));

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;

    bUseControllerRotationYaw = true;
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
}

AC_CPP_PMCOperator1::AC_CPP_PMCOperator1(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
    PrimaryActorTick.bCanEverTick = true;

    Capsule = ObjectInitializer.CreateDefaultSubobject<UCapsuleComponent>(this, TEXT("Capsule"));
    Capsule->InitCapsuleSize(34.f, 88.f);
    Capsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Capsule->SetCollisionObjectType(ECC_Pawn);
    Capsule->SetCollisionResponseToAllChannels(ECR_Block);
    Capsule->SetSimulatePhysics(false);
    RootComponent = Capsule;

    Mesh = ObjectInitializer.CreateDefaultSubobject<USkeletalMeshComponent>(this, TEXT("Mesh"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> SKM(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny"));

    if (SKM.Succeeded())
    {
        Mesh->SetSkeletalMesh(SKM.Object);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load a skeletal mesh : C_CPP_PMC_Operator1"));
    }

    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimBP(TEXT("/Game/Characters/Mannequins/Animations/ABP_Manny.ABP_Manny_C"));

    if (AnimBP.Succeeded())
    {
        ABP = AnimBP.Class;
        Mesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
        Mesh->AnimClass = ABP;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load a ABP : C_CPP_PMC_Operator1"));
    }

    Mesh->SetupAttachment(RootComponent);
    Mesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
    Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    Mesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    Mesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

    SpringArm = ObjectInitializer.CreateDefaultSubobject<USpringArmComponent>(this, TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 320.0f;
    SpringArm->bUsePawnControlRotation = true;
    SpringArm->bEnableCameraLag = true;
    SpringArm->CameraLagSpeed = 10.f;
    SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 60.f));

    Camera = ObjectInitializer.CreateDefaultSubobject<UCameraComponent>(this, TEXT("Camera"));
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;

    bUseControllerRotationYaw = true;
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
}

void AC_CPP_PMCOperator1::BeginPlay()
{
	Super::BeginPlay();

    if (Mesh->IsSimulatingPhysics())
    {
        Mesh->SetSimulatePhysics(false);
    }
}

void AC_CPP_PMCOperator1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AC_CPP_PMCOperator1::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput
        = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (AHumaniodController* PlayerController
            = Cast<AHumaniodController>(GetController()))
        {
            if (PlayerController->Move)
            {
                EnhancedInput->BindAction(PlayerController->Move
                    , ETriggerEvent::Triggered
                    , this
                    , &AC_CPP_PMCOperator1::Move);
            }

            if (PlayerController->Look)
            {
                EnhancedInput->BindAction(PlayerController->Look
                    , ETriggerEvent::Triggered
                    , this
                    , &AC_CPP_PMCOperator1::Look);
            }
        }
    }
}

void AC_CPP_PMCOperator1::Move(const FInputActionValue& value)
{
    if (!Controller) return;

    const FVector2d MoveInput = value.Get<FVector2d>();

    const float Dt = GetWorld() ? GetWorld()->GetDeltaSeconds() : 0.016f;

    const FVector Forward = GetActorForwardVector();
    const FVector Right = GetActorRightVector();
    FVector Delta = (Forward * MoveInput.Y + Right * MoveInput.X);
    Delta.Z = 0.f;

    AddActorWorldOffset(Delta.GetSafeNormal() * MoveSpeed * Dt, true);
}

void AC_CPP_PMCOperator1::Look(const FInputActionValue& value)
{
    FVector2d LookInput = value.Get<FVector2d>();

    AddControllerYawInput(LookInput.X);
    AddControllerPitchInput(LookInput.Y);
}

