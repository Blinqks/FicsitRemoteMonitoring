#include "Endpoints/World/FactoryIntel.h"

#include "Dom/JsonObject.h"
#include "Endpoints/Factory/FactoryLibrary.h"
#include "Endpoints/Factory/Logistics.h"
#include "Endpoints/Factory/Power.h"
#include "Endpoints/Travel/Drones.h"
#include "Endpoints/Travel/Trains.h"
#include "Endpoints/Travel/Vehicles.h"
#include "Endpoints/World/Inventory.h"
#include "Endpoints/World/PlayerLibrary.h"
#include "Endpoints/World/Research.h"
#include "Endpoints/World/Resources.h"
#include "Endpoints/World/Session.h"
#include "FRM_RequestData.h"

namespace
{
	using FFactoryIntelCollector = void (*)(UObject* WorldContext, FRequestData RequestData, TArray<TSharedPtr<FJsonValue>>& OutJsonArray);

	void AddEndpointArray(
		TSharedPtr<FJsonObject> Root,
		const TCHAR* FieldName,
		UObject* WorldContext,
		FRequestData RequestData,
		FFactoryIntelCollector Collector
	)
	{
		TArray<TSharedPtr<FJsonValue>> EndpointData;
		Collector(WorldContext, RequestData, EndpointData);
		Root->Values.Add(FieldName, MakeShared<FJsonValueArray>(EndpointData));
	}
}

void UFactoryIntel::getFactoryIntel(UObject* WorldContext, FRequestData RequestData, TArray<TSharedPtr<FJsonValue>>& OutJsonArray)
{
	TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();

	Root->Values.Add(TEXT("SchemaVersion"), MakeShared<FJsonValueNumber>(1));
	Root->Values.Add(TEXT("Source"), MakeShared<FJsonValueString>(TEXT("FicsitRemoteMonitoring.FactoryIntel")));

	AddEndpointArray(Root, TEXT("getSessionInfo"), WorldContext, RequestData, &USession::getSessionInfo);
	AddEndpointArray(Root, TEXT("getFactory"), WorldContext, RequestData, &UFactoryLibrary::getFactory);
	AddEndpointArray(Root, TEXT("getProdStats"), WorldContext, RequestData, &USession::getProdStats);
	AddEndpointArray(Root, TEXT("getPower"), WorldContext, RequestData, &UPower::getPower);
	AddEndpointArray(Root, TEXT("getPowerUsage"), WorldContext, RequestData, &UPower::getPowerUsage);
	AddEndpointArray(Root, TEXT("getGenerators"), WorldContext, RequestData, &UPower::getGenerators);
	AddEndpointArray(Root, TEXT("getStorageInv"), WorldContext, RequestData, &UInventory::getStorageInv);
	AddEndpointArray(Root, TEXT("getCrateInv"), WorldContext, RequestData, &UInventory::getCrateInv);

	AddEndpointArray(Root, TEXT("getPlayer"), WorldContext, RequestData, &UPlayerLibrary::getPlayer);
	AddEndpointArray(Root, TEXT("getVehicles"), WorldContext, RequestData, &UVehicles::getVehicles);
	AddEndpointArray(Root, TEXT("getVehiclePaths"), WorldContext, RequestData, &UVehicles::getVehiclePaths);
	AddEndpointArray(Root, TEXT("getTrains"), WorldContext, RequestData, &UTrains::getTrains);
	AddEndpointArray(Root, TEXT("getDrone"), WorldContext, RequestData, &UDrones::getDrone);
	AddEndpointArray(Root, TEXT("getTrainStation"), WorldContext, RequestData, &UTrains::getTrainStation);
	AddEndpointArray(Root, TEXT("getTruckStation"), WorldContext, RequestData, &UVehicles::getTruckStation);
	AddEndpointArray(Root, TEXT("getDroneStation"), WorldContext, RequestData, &UDrones::getDroneStation);

	AddEndpointArray(Root, TEXT("getMapMarkers"), WorldContext, RequestData, &USession::getMapMarkers);
	AddEndpointArray(Root, TEXT("getResourceNode"), WorldContext, RequestData, &UResources::getResourceNode);
	AddEndpointArray(Root, TEXT("getResourceWell"), WorldContext, RequestData, &UResources::getResourceWell);
	AddEndpointArray(Root, TEXT("getResourceGeyser"), WorldContext, RequestData, &UResources::getResourceGeyser);
	AddEndpointArray(Root, TEXT("getResourceDeposit"), WorldContext, RequestData, &UResources::getResourceDeposit);
	AddEndpointArray(Root, TEXT("getExtractor"), WorldContext, RequestData, &UResources::getExtractor);

	AddEndpointArray(Root, TEXT("getArtifacts"), WorldContext, RequestData, &UResearch::getArtifacts);
	AddEndpointArray(Root, TEXT("getPowerSlug"), WorldContext, RequestData, &UResources::getPowerSlug);
	AddEndpointArray(Root, TEXT("getDropPod"), WorldContext, RequestData, &UResources::getDropPod);
	AddEndpointArray(Root, TEXT("getItemPickups"), WorldContext, RequestData, &UResources::getItemPickups);
	AddEndpointArray(Root, TEXT("getUnlockItems"), WorldContext, RequestData, &UResources::getUnlockItems);

	OutJsonArray.Add(MakeShared<FJsonValueObject>(Root));
}
