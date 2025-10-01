#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "C_CPP_PMCOperator1.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UAnimBlueprintGeneratedClass;
struct FInputActionValue;

UCLASS()
class NBC_UNREALPROJECT_API AC_CPP_PMCOperator1 : public APawn
{
	GENERATED_BODY()

private:

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Components")
	UCapsuleComponent* Capsule;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Components")
	USkeletalMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Animation")
	TSubclassOf<UAnimInstance> ABP;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Components")
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Components")
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float LookYawSpeed = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float LookPitchSpeed = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MinPitch = -80.0f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MaxPitch = 80.0f;

	virtual void BeginPlay() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComonent) override;

	UFUNCTION()
	void Move(const FInputActionValue& value);

	UFUNCTION()
	void Look(const FInputActionValue& value);

public:
	AC_CPP_PMCOperator1();

	AC_CPP_PMCOperator1(const FObjectInitializer&);

	virtual void Tick(float DeltaTime) override;
};
