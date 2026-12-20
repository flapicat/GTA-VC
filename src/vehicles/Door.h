#pragma once

class CVehicle;

enum eDoorState
{
	DOORST_SWINGING,
	// actually wrong though,
	// OPEN is really MAX_ANGLE and CLOSED is MIN_ANGLE
	DOORST_OPEN,
	DOORST_CLOSED
};

class CDoor
{
public:
	float m_fMaxAngle;
	float m_fMinAngle;
	// direction of rotation for air resistance
	int8_t m_nDirn;
	// axis in which this door rotates
	int8_t m_nAxis;
	int8_t m_nDoorState;
	float m_fAngle;
	float m_fPrevAngle;
	float m_fAngVel;
	CVector m_vecSpeed;

	CDoor();
	void Init(float minAngle, float maxAngle, int8_t dir, int8_t axis)
	{
		m_fMinAngle = minAngle;
		m_fMaxAngle = maxAngle;
		m_nDirn = dir;
		m_nAxis = axis;
	}
	void Open(float ratio);
	void Process(CVehicle* veh);
	float RetAngleWhenClosed(); // dead
	float RetAngleWhenOpen();
	float GetAngleOpenRatio();
	bool IsFullyOpen();
	bool IsClosed(); // dead
};

class CTrainDoor
{
public:
	float m_fClosedPosn;
	float m_fOpenPosn;
	int8_t m_nDirn;
	int8_t m_nDoorState; // same enum as above?
	int8_t m_nAxis;
	float m_fPosn;
	float m_fPrevPosn;
	int field_14; // unused?

	CTrainDoor();
	void Init(float open, float closed, int8_t dir, int8_t axis)
	{
		m_fOpenPosn = open;
		m_fClosedPosn = closed;
		m_nDirn = dir;
		m_nAxis = axis;
	}
	bool IsClosed();
	bool IsFullyOpen();
	float RetTranslationWhenClosed();
	float RetTranslationWhenOpen();
	void Open(float ratio);
};
