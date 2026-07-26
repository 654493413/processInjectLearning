#include <windows.h>
#include <winternl.h>
#include <iostream>
#include <intrin.h>

typedef struct _MY_LDR_DATA_TABLE_ENTRY {
    LIST_ENTRY InMemoryOrderLinks;
    LIST_ENTRY InInitializationOrderLinks;
    PVOID DllBase;
    PVOID EntryPoint;
    ULONG SizeOfImage;
    UNICODE_STRING FullDllName;
    UNICODE_STRING BaseDllName;
} MY_LDR_DATA_TABLE_ENTRY, * PMY_LDR_DATA_TABLE_ENTRY;

PVOID GetNtdllBase() {
    // 第1步：读取 PEB 地址 1
    PEB* pPeb = (PEB*)__readgsqword(0x60);
    if (!pPeb) {
        std::cout << "Failed to read PEB" << std::endl;
        return NULL;
    }

    // 第2步：从 PEB 获取 LDR 数据 wmwm
    PEB_LDR_DATA* pLdr = pPeb->Ldr;
    if (!pLdr) {
        std::cout << "Failed to get Ldr" << std::endl;
        return NULL;
    }

    // 第3步：拿到模块链表的头节点
    LIST_ENTRY* pHead = (LIST_ENTRY*)((BYTE*)pLdr + 0x20);
    LIST_ENTRY* pEntry = pHead->Flink;

    // 第4步：遍历链表，找 ntdll.dll
    while (pEntry != pHead) {
        PMY_LDR_DATA_TABLE_ENTRY pEntryData = (PMY_LDR_DATA_TABLE_ENTRY)pEntry;

        if (pEntryData->BaseDllName.Buffer != NULL) {
            if (_wcsicmp(pEntryData->BaseDllName.Buffer, L"ntdll.dll") == 0) {
                return pEntryData->DllBase;
            }
        }

        pEntry = pEntry->Flink;
    }

    return NULL;
}

int main() {
    PVOID ntdllBase = GetNtdllBase();
    if (ntdllBase) {
        std::cout << "ntdll.dll base: 0x" << std::hex << ntdllBase << std::endl;
    }
    return 0;
}