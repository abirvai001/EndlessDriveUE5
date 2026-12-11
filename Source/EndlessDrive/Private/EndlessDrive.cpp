// Copyright 2024 Endless Drive Team. All Rights Reserved.

#include "EndlessDrive.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogEndlessDrive);

void FEndlessDriveModule::StartupModule()
{
    UE_LOG(LogEndlessDrive, Log, TEXT("Endless Drive module started"));
}

void FEndlessDriveModule::ShutdownModule()
{
    UE_LOG(LogEndlessDrive, Log, TEXT("Endless Drive module shutdown"));
}

IMPLEMENT_MODULE(FEndlessDriveModule, EndlessDrive)