// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaPawn.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"


// Sets default values
ASpartaPawn::ASpartaPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	ConstructorHelpers::FObjectFinder<USkeletalMesh> FoundedMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/Characters/Mannequins/Meshes/SKM_MannY.skm_Manny'"));
	if (FoundedMesh.Succeeded() == true)
	{
		Mesh->SetSkeletalMeshAsset(FoundedMesh.Object);

	}
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SprintArm"));
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));

	SetRootComponent(Body);
	Mesh->SetupAttachment(GetRootComponent());
	SpringArm->SetupAttachment(GetRootComponent());
	Camera->SetupAttachment(SpringArm);
	Body->SetSimulatePhysics(false);
	Body->SetCollisionProfileName(TEXT("OverlapAll"));
}

// Called when the game starts or when spawned
void ASpartaPawn::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* PC = GetController<APlayerController>();
	if (IsValid(PC) == true)
	{
		if(ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
			if (UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (IMC)
				{
					SubSystem->AddMappingContext(IMC, 0);
				}
			}
	}
}

// Called every frame
void ASpartaPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


}

// Called to bind functionality to input
void ASpartaPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Triggered, this, &ThisClass::Move);
		EnhancedInput->BindAction(IALook, ETriggerEvent::Triggered, this, &ThisClass::Look);
	}
}

void ASpartaPawn::Move(const FInputActionValue& InValue)
{
	FVector2D MoveInput = InValue.Get<FVector2D>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	AddActorLocalOffset(FVector(MoveInput.X, MoveInput.Y, 0.f) * MoveSpeed * DeltaTime);
}

void ASpartaPawn::Look(const FInputActionValue& InValue)
{
	FVector2D LookInput = InValue.Get<FVector2D>();
	AddActorLocalRotation(FRotator(0.f, LookInput.X, 0.f));
	FRotator CurrentSpringArmRotation = SpringArm->GetRelativeRotation();
	CurrentSpringArmRotation += FRotator(-LookInput.Y, 0.f, 0.f);
	SpringArm->SetRelativeRotation(CurrentSpringArmRotation);
}
