#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TreeActor.generated.h"

UCLASS()
class LUMBERJACKGAME_API ATreeActor : public AActor {
    GENERATED_BODY()
    
public:    
    ATreeActor();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void Tick(float DeltaTime) override;
    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree", meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* TreeMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tree", meta = (AllowPrivateAccess = "true"))
    float Health;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree", meta = (AllowPrivateAccess = "true"))
    float MaxHealth;
};
