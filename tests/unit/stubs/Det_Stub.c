#include "Det.h"
#include "Det_Stub.h"

static uint16 DetStub_LastModuleId = 0u;
static uint8 DetStub_LastApiId = 0u;
static uint8 DetStub_LastErrorId = 0u;
static uint32 DetStub_ErrorCount = 0u;

void Det_Init(void)
{
    DetStub_Reset();
}

Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
    (void)InstanceId;
    DetStub_LastModuleId = ModuleId;
    DetStub_LastApiId = ApiId;
    DetStub_LastErrorId = ErrorId;
    DetStub_ErrorCount++;
    return E_OK;
}

void Det_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = 0u;
        versioninfo->moduleID = 0u;
        versioninfo->sw_major_version = 0u;
        versioninfo->sw_minor_version = 0u;
        versioninfo->sw_patch_version = 0u;
    }
}

void DetStub_Reset(void)
{
    DetStub_LastModuleId = 0u;
    DetStub_LastApiId = 0u;
    DetStub_LastErrorId = 0u;
    DetStub_ErrorCount = 0u;
}

uint32 DetStub_GetErrorCount(void)
{
    return DetStub_ErrorCount;
}

uint16 DetStub_GetLastModuleId(void)
{
    return DetStub_LastModuleId;
}

uint8 DetStub_GetLastApiId(void)
{
    return DetStub_LastApiId;
}

uint8 DetStub_GetLastErrorId(void)
{
    return DetStub_LastErrorId;
}
