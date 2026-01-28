#include "TreeActor.h"
#include "Components/StaticMeshComponent.h"

ATreeActor::ATreeActor() {
    PrimaryActorTick.bCanEverTick = true;

    TreeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TreeMesh"));
    RootComponent = TreeMesh;

    MaxHealth = 100.0f;
    Health = MaxHealth;
}

void ATreeActor::BeginPlay() {
    Super::BeginPlay();
    Health = MaxHealth;
}

void ATreeActor::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

float ATreeActor::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) {
    const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    
    if (ActualDamage > 0.f) {
        Health -= ActualDamage;
        UE_LOG(LogTemp, Warning, TEXT("Tree took %f damage. Current Health: %f"), ActualDamage, Health);

        if (Health <= 0.f) {
            UE_LOG(LogTemp, Warning, TEXT("Tree Destroyed!"));
            Destroy();
        }
    }

    return ActualDamage;
}
