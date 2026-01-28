#include "LumberjackCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/GameplayStatics.h"

ALumberjackCharacter::ALumberjackCharacter() {
    GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
    FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f));
    FirstPersonCameraComponent->bUsePawnControlRotation = true;

    Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
    Mesh1P->SetOnlyOwnerSee(true);
    Mesh1P->SetupAttachment(FirstPersonCameraComponent);
    Mesh1P->bCastDynamicShadow = false;
    Mesh1P->CastShadow = false;

    Reach = 250.0f;
    ChopDamage = 20.0f;
}

void ALumberjackCharacter::BeginPlay() {
    Super::BeginPlay();

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
            if (DefaultMappingContext) {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }
}

void ALumberjackCharacter::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

void ALumberjackCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
        if (JumpAction) {
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }

        if (MoveAction) {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALumberjackCharacter::Move);
        }

        if (LookAction) {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALumberjackCharacter::Look);
        }

        if (ChopAction) {
            EnhancedInputComponent->BindAction(ChopAction, ETriggerEvent::Started, this, &ALumberjackCharacter::Chop);
        }
    }
}

void ALumberjackCharacter::Move(const FInputActionValue& Value) {
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr) {
        AddMovementInput(GetActorForwardVector(), MovementVector.Y);
        AddMovementInput(GetActorRightVector(), MovementVector.X);
    }
}

void ALumberjackCharacter::Look(const FInputActionValue& Value) {
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr) {
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

void ALumberjackCharacter::Chop() {
    FHitResult HitResult;
    FVector Start = FirstPersonCameraComponent->GetComponentLocation();
    FVector End = Start + (FirstPersonCameraComponent->GetForwardVector() * Reach);
    FCollisionQueryParams TraceParams;
    TraceParams.AddIgnoredActor(this);

    // DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 2.0f); // Requires DrawDebugHelpers.h

    if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, TraceParams)) {
        if (AActor* HitActor = HitResult.GetActor()) {
            UE_LOG(LogTemp, Log, TEXT("Chopped: %s"), *HitActor->GetName());
            
            UGameplayStatics::ApplyDamage(HitActor, ChopDamage, Controller, this, UDamageType::StaticClass());
        }
    }
}
