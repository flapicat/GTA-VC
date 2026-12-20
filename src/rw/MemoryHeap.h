#pragma once

// some windows shit
#ifdef MoveMemory
#undef MoveMemory
#endif

#define PUSH_MEMID(id)
#define POP_MEMID()
#define REGISTER_MEMPTR(ptr)

enum
{
	MEMID_FREE,
	MEMID_GAME = 1, // "Game"
	MEMID_WORLD = 2, // "World"
	MEMID_ANIMATION = 3, // "Animation"
	MEMID_POOLS = 4, // "Pools"
	MEMID_DEF_MODELS = 5, // "Default Models"
	MEMID_STREAM = 6, // "Streaming"
	MEMID_STREAM_MODELS = 7, // "Streamed Models"
	MEMID_STREAM_LODS = 8, // "Streamed LODs"
	MEMID_STREAM_TEXUTRES = 9, // "Streamed Textures"
	MEMID_STREAM_COLLISION = 10, // "Streamed Collision"
	MEMID_STREAM_ANIMATION = 11, // "Streamed Animation"
	MEMID_TEXTURES = 12, // "Textures"
	MEMID_COLLISION = 13, // "Collision"
	MEMID_PRE_ALLOC = 14, // "PreAlloc"
	MEMID_GAME_PROCESS = 15, // "Game Process"
	MEMID_SCRIPT = 16, // "Script"
	MEMID_CARS = 17, // "Cars"
	MEMID_RENDER = 18, // "Render"
	MEMID_PED_ATTR = 19, // "Ped Attr"
	NUM_MEMIDS,

	NUM_FIXED_MEMBLOCKS = 6
};

template <typename T, uint32_t N>
class CStack
{
public:
	T values[N];
	uint32_t sp;

	CStack() : sp(0) {}
	void push(const T& val) { values[sp++] = val; }
	T& pop() { return values[--sp]; }
};

struct HeapBlockDesc
{
	uint32_t m_size;
	int16_t m_memId;
	int16_t m_ptrListIndex;
	HeapBlockDesc* m_next;
	HeapBlockDesc* m_prev;

	HeapBlockDesc* GetNextConsecutive() { return (HeapBlockDesc*)((uintptr_t)this + sizeof(HeapBlockDesc) + m_size); }

	void* GetDataPointer() { return (void*)((uintptr_t)this + sizeof(HeapBlockDesc)); }

	void RemoveHeapFreeBlock()
	{
		m_next->m_prev = m_prev;
		m_prev->m_next = m_next;
	}

	// after node
	void InsertHeapFreeBlock(HeapBlockDesc* node)
	{
		m_next = node->m_next;
		node->m_next->m_prev = this;
		m_prev = node;
		node->m_next = this;
	}

	HeapBlockDesc* FindSmallestFreeBlock(uint32_t size)
	{
		HeapBlockDesc* b;
		for (b = m_next; b->m_size < size; b = b->m_next)
			;
		return b;
	}
};

struct HeapBlockList
{
	HeapBlockDesc m_first;
	HeapBlockDesc m_last;

	void Init()
	{
		m_first.m_next = &m_last;
		m_last.m_prev = &m_first;
	}

	void Insert(HeapBlockDesc* node) { node->InsertHeapFreeBlock(&m_first); }
};

struct CommonSize
{
	HeapBlockList m_freeList;
	uint32_t m_size;
	uint32_t m_failed;
	uint32_t m_remaining;

	void Init(uint32_t size);
	void Free(HeapBlockDesc* node)
	{
		m_freeList.Insert(node);
		m_remaining++;
	}
	HeapBlockDesc* Malloc()
	{
		if (m_freeList.m_first.m_next == &m_freeList.m_last)
		{
			m_failed++;
			return nullptr;
		}
		HeapBlockDesc* block = m_freeList.m_first.m_next;
		m_remaining--;
		block->RemoveHeapFreeBlock();
		block->m_ptrListIndex = -1;
		return block;
	}
};

class CMemoryHeap
{
public:
	HeapBlockDesc* m_start;
	HeapBlockDesc* m_end;
	HeapBlockList m_freeList;
	CommonSize m_fixedSize[NUM_FIXED_MEMBLOCKS];
	uint32_t m_totalMemUsed;
	CStack<int32_t, 16> m_idStack;
	uint32_t m_currentMemID;
	uint32_t* m_memUsed;
	uint32_t m_totalBlocksUsed;
	uint32_t* m_blocksUsed;
	uint32_t m_unkMemId;

	CMemoryHeap() : m_start(nullptr) {}
	void Init(uint32_t total);
	void RegisterMalloc(HeapBlockDesc* block);
	void RegisterFree(HeapBlockDesc* block);
	void* Malloc(uint32_t size);
	void* Realloc(void* ptr, uint32_t size);
	void Free(void* ptr);
	void FillInBlockData(HeapBlockDesc* block, HeapBlockDesc* end, uint32_t size);
	uint32_t CombineFreeBlocks(HeapBlockDesc* block);
	void* MoveMemory(void* ptr);
	HeapBlockDesc* WhereShouldMemoryMove(void* ptr);
	void* MoveHeapBlock(HeapBlockDesc* dst, HeapBlockDesc* src);
	void PopMemId();
	void PushMemId(int32_t id);
	void RegisterMemPointer(void* ptr);
	void TidyHeap();
	uint32_t GetMemoryUsed(int32_t id);
	uint32_t GetBlocksUsed(int32_t id);
	int32_t GetLargestFreeBlock() { return m_freeList.m_last.m_prev->m_size; }

	void ParseHeap();

	HeapBlockDesc* GetDescFromHeapPointer(void* block) { return (HeapBlockDesc*)((uintptr_t)block - sizeof(HeapBlockDesc)); }
	uint32_t GetSizeBetweenBlocks(HeapBlockDesc* first, HeapBlockDesc* second) { return (uintptr_t)second - (uintptr_t)first - sizeof(HeapBlockDesc); }
	void FreeBlock(HeapBlockDesc* block)
	{
		for (int i = 0; i < NUM_FIXED_MEMBLOCKS; i++)
		{
			if (m_fixedSize[i].m_size == block->m_size)
			{
				m_fixedSize[i].Free(block);
				return;
			}
		}
		HeapBlockDesc* b = m_freeList.m_first.FindSmallestFreeBlock(block->m_size);
		block->InsertHeapFreeBlock(b->m_prev);
	}
};

extern CMemoryHeap gMainHeap;
