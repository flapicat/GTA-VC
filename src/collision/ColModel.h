#pragma once

#include "templates.h"
#include "ColBox.h"
#include "ColSphere.h"
#include "ColLine.h"
#include "ColPoint.h"
#include "ColTriangle.h"

struct CColModel
{
	CSphere boundingSphere;
	CBox boundingBox;
	int16_t numSpheres;
	int16_t numBoxes;
	int16_t numTriangles;
	int8_t numLines;
	uint8_t level; // colstore slot but probably still named level
	bool ownsCollisionVolumes;
	CColSphere* spheres;
	CColLine* lines;
	CColBox* boxes;
	CompressedVector* vertices;
	CColTriangle* triangles;
	CColTrianglePlane* trianglePlanes;

	CColModel();
	~CColModel();
	void RemoveCollisionVolumes();
	void CalculateTrianglePlanes();
	void RemoveTrianglePlanes();
	CLink<CColModel*>* GetLinkPtr();
	void SetLinkPtr(CLink<CColModel*>*);
	void GetTrianglePoint(CVector& v, int i) const;

	void* operator new(size_t) throw();
	void operator delete(void* p, size_t) throw();
	CColModel& operator=(const CColModel& other);
};
