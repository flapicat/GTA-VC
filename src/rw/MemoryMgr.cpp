#include "common.h"
#include "MemoryHeap.h"
#include "MemoryMgr.h"

uint8_t* pMemoryTop;

extern uint8_t _end[];
extern uint8_t _stack_size[];

void InitMemoryMgr()
{}

RwMemoryFunctions memFuncs = { MemoryMgrMalloc, MemoryMgrFree, MemoryMgrRealloc, MemoryMgrCalloc };

void* MemoryMgrMalloc(size_t size)
{
	void* mem = malloc(size);
	if ((uint8_t*)mem + size > pMemoryTop)
		pMemoryTop = (uint8_t*)mem + size;
	return mem;
}

void* MemoryMgrRealloc(void* ptr, size_t size)
{
	void* mem = realloc(ptr, size);
	if ((uint8_t*)mem + size > pMemoryTop)
		pMemoryTop = (uint8_t*)mem + size;
	return mem;
}

void* MemoryMgrCalloc(size_t num, size_t size)
{
	void* mem = calloc(num, size);
	if ((uint8_t*)mem + size > pMemoryTop)
		pMemoryTop = (uint8_t*)mem + size;
	memset(mem, 0, num * size);
	return mem;
}

void MemoryMgrFree(void* ptr)
{
	free(ptr);
}

void* RwMallocAlign(RwUInt32 size, RwUInt32 align)
{
	uintptr_t ptralign = align - 1;
	void* mem = (void*)MemoryMgrMalloc(size + sizeof(uintptr_t) + ptralign);

	ASSERT(mem != nullptr);

	void* addr = (void*)((((uintptr_t)mem) + sizeof(uintptr_t) + ptralign) & ~ptralign);

	ASSERT(addr != nullptr);

	*(((void**)addr) - 1) = mem;

	return addr;
}

void RwFreeAlign(void* mem)
{
	ASSERT(mem != nullptr);

	void* addr = *(((void**)mem) - 1);

	ASSERT(addr != nullptr);

	MemoryMgrFree(addr);
}
