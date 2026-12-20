#include "common.h"

struct rpGeometryList
{
	RpGeometry** geometries;
	int32_t numGeoms;
};

struct rpAtomicBinary
{
	RwInt32 frameIndex;
	RwInt32 geomIndex;
	RwInt32 flags;
	RwInt32 unused;
};

static int32_t numberGeometrys;
static int32_t streamPosition;
static rpGeometryList gGeomList;
static rwFrameList gFrameList;
static RpClumpChunkInfo gClumpInfo;

rpGeometryList* GeometryListStreamRead1(RwStream* stream, rpGeometryList* geomlist)
{
	int i;
	RwUInt32 size, version;
	RwInt32 numGeoms;

	numberGeometrys = 0;
	if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
		return nullptr;
	assert(size == 4);
	if (RwStreamRead(stream, &numGeoms, 4) != 4)
		return nullptr;

	numberGeometrys = numGeoms / 2;
	geomlist->numGeoms = numGeoms;
	if (geomlist->numGeoms > 0)
	{
		geomlist->geometries = (RpGeometry**)RwMalloc(geomlist->numGeoms * sizeof(RpGeometry*));
		if (geomlist->geometries == nullptr)
			return nullptr;
		memset(geomlist->geometries, 0, geomlist->numGeoms * sizeof(RpGeometry*));
	}
	else
		geomlist->geometries = nullptr;

	for (i = 0; i < numberGeometrys; i++)
	{
		if (!RwStreamFindChunk(stream, rwID_GEOMETRY, nullptr, &version))
			return nullptr;
		geomlist->geometries[i] = RpGeometryStreamRead(stream);
		if (geomlist->geometries[i] == nullptr)
			return nullptr;
	}

	return geomlist;
}

rpGeometryList* GeometryListStreamRead2(RwStream* stream, rpGeometryList* geomlist)
{
	int i;
	RwUInt32 version;

	for (i = numberGeometrys; i < geomlist->numGeoms; i++)
	{
		if (!RwStreamFindChunk(stream, rwID_GEOMETRY, nullptr, &version))
			return nullptr;
		geomlist->geometries[i] = RpGeometryStreamRead(stream);
		if (geomlist->geometries[i] == nullptr)
			return nullptr;
	}

	return geomlist;
}

void GeometryListDeinitialize(rpGeometryList* geomlist)
{
	int i;

	for (i = 0; i < geomlist->numGeoms; i++)
		if (geomlist->geometries[i])
			RpGeometryDestroy(geomlist->geometries[i]);

	if (geomlist->numGeoms)
	{
		RwFree(geomlist->geometries);
		geomlist->numGeoms = 0;
	}
}

RpAtomic* ClumpAtomicStreamRead(RwStream* stream, rwFrameList* frmList, rpGeometryList* geomList)
{
	RwUInt32 size, version;
	rpAtomicBinary a;
	RpAtomic* atomic;

	numberGeometrys = 0;
	if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
		return nullptr;
	assert(size <= sizeof(rpAtomicBinary));
	if (RwStreamRead(stream, &a, size) != size)
		return nullptr;

	atomic = RpAtomicCreate();
	if (atomic == nullptr)
		return nullptr;

	RpAtomicSetFlags(atomic, a.flags);

	if (frmList->numFrames)
	{
		assert(a.frameIndex < frmList->numFrames);
		RpAtomicSetFrame(atomic, frmList->frames[a.frameIndex]);
	}

	if (geomList->numGeoms)
	{
		assert(a.geomIndex < geomList->numGeoms);
		RpAtomicSetGeometry(atomic, geomList->geometries[a.geomIndex], 0);
	}
	else
	{
		RpGeometry* geom;
		if (!RwStreamFindChunk(stream, rwID_GEOMETRY, nullptr, &version))
		{
			RpAtomicDestroy(atomic);
			return nullptr;
		}
		geom = RpGeometryStreamRead(stream);
		if (geom == nullptr)
		{
			RpAtomicDestroy(atomic);
			return nullptr;
		}
		RpAtomicSetGeometry(atomic, geom, 0);
		RpGeometryDestroy(geom);
	}

	return atomic;
}

bool RpClumpGtaStreamRead1(RwStream* stream)
{
	RwUInt32 size, version;

	if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
		return false;
	if (version >= 0x33000)
	{
		assert(size == 12);
		if (RwStreamRead(stream, &gClumpInfo, 12) != 12)
			return false;
	}
	else
	{
		assert(size == 4);
		if (RwStreamRead(stream, &gClumpInfo, 4) != 4)
			return false;
	}

	if (!RwStreamFindChunk(stream, rwID_FRAMELIST, nullptr, &version))
		return false;
	if (rwFrameListStreamRead(stream, &gFrameList) == nullptr)
		return false;

	if (!RwStreamFindChunk(stream, rwID_GEOMETRYLIST, nullptr, &version))
	{
		rwFrameListDeinitialize(&gFrameList);
		return false;
	}
	if (GeometryListStreamRead1(stream, &gGeomList) == nullptr)
	{
		rwFrameListDeinitialize(&gFrameList);
		return false;
	}
	streamPosition = STREAMPOS(stream);
	return true;
}

RpClump* RpClumpGtaStreamRead2(RwStream* stream)
{
	int i;
	RwUInt32 version;
	RpAtomic* atomic;
	RpClump* clump;

	clump = RpClumpCreate();
	if (clump == nullptr)
		return nullptr;

	RwStreamSkip(stream, streamPosition - STREAMPOS(stream));

	if (GeometryListStreamRead2(stream, &gGeomList) == nullptr)
	{
		GeometryListDeinitialize(&gGeomList);
		rwFrameListDeinitialize(&gFrameList);
		RpClumpDestroy(clump);
		return nullptr;
	}

	RpClumpSetFrame(clump, gFrameList.frames[0]);

	for (i = 0; i < gClumpInfo.numAtomics; i++)
	{
		if (!RwStreamFindChunk(stream, rwID_ATOMIC, nullptr, &version))
		{
			GeometryListDeinitialize(&gGeomList);
			rwFrameListDeinitialize(&gFrameList);
			RpClumpDestroy(clump);
			return nullptr;
		}

		atomic = ClumpAtomicStreamRead(stream, &gFrameList, &gGeomList);
		if (atomic == nullptr)
		{
			GeometryListDeinitialize(&gGeomList);
			rwFrameListDeinitialize(&gFrameList);
			RpClumpDestroy(clump);
			return nullptr;
		}

		RpClumpAddAtomic(clump, atomic);
	}

	GeometryListDeinitialize(&gGeomList);
	rwFrameListDeinitialize(&gFrameList);
	return clump;
}

void RpClumpGtaCancelStream()
{
	GeometryListDeinitialize(&gGeomList);
	rwFrameListDeinitialize(&gFrameList);
	gFrameList.numFrames = 0;
}
