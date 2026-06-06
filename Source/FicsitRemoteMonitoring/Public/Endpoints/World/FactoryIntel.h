#pragma once

#include "CoreMinimal.h"
#include "RemoteMonitoringLibrary.h"
#include "FactoryIntel.generated.h"

struct FRequestData;

UCLASS()
class FICSITREMOTEMONITORING_API UFactoryIntel : public URemoteMonitoringLibrary
{
	GENERATED_BODY()

public:
	static void getFactoryIntel(UObject* WorldContext, FRequestData RequestData, TArray<TSharedPtr<FJsonValue>>& OutJsonArray);
};
