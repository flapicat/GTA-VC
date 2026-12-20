#pragma once

//file done

class CSpecialFX
{
public:
	static bool bVideoCam;
	static bool bLiftCam;
	static bool bSnapShotActive;
	static int32_t SnapShotFrames;

	static void Render();
	static void Update();
	static void Init();
	static void Shutdown();
	static void AddWeaponStreak(int type);
	static void Render2DFXs();
};

class CRegisteredMotionBlurStreak
{
public:
	uintptr_t m_id;
	uint8_t m_red;
	uint8_t m_green;
	uint8_t m_blue;
	CVector m_pos1[3];
	CVector m_pos2[3];
	bool m_isValid[3];

	void Update();
	void Render();
};

class CMotionBlurStreaks
{
	static CRegisteredMotionBlurStreak aStreaks[NUMMBLURSTREAKS];

public:
	static void Init();
	static void Update();
	static void RegisterStreak(uintptr_t id, uint8_t r, uint8_t g, uint8_t b, CVector p1, CVector p2);
	static void Render();
};

struct CBulletTrace
{
	CVector m_vecStartPos;
	CVector m_vecEndPos;
	bool m_bInUse;
	uint32_t m_nCreationTime;
	uint32_t m_nLifeTime;
	float m_fThickness;
	uint8_t m_fVisibility;

	void Update();
};

class CBulletTraces
{
public:
	static CBulletTrace aTraces[NUMBULLETTRACES];

	static void Init();
	static void Render();
	static void Update();
	static void AddTrace(CVector* start, CVector* end, float thickness, uint32_t lifeTime, uint8_t visibility);
	static void AddTrace(CVector* start, CVector* end, int32_t weaponType, class CEntity* shooter);
};

enum
{
	MARKERTYPE_0 = 0,
	MARKERTYPE_ARROW,
	MARKERTYPE_2,
	MARKERTYPE_3,
	MARKERTYPE_CYLINDER,
	NUMMARKERTYPES,

	MARKERTYPE_INVALID = 0x101
};

class C3dMarker
{
public:
	CMatrix m_Matrix;
	RpAtomic* m_pAtomic;
	RpMaterial* m_pMaterial;
	uint16_t m_nType;
	bool m_bIsUsed;
	bool m_bFindZOnNextPlacement;
	uint32_t m_nIdentifier;
	RwRGBA m_Color;
	uint16_t m_nPulsePeriod;
	int16_t m_nRotateRate;
	uint32_t m_nStartTime;
	float m_fPulseFraction;
	float m_fStdSize;
	float m_fSize;
	float m_fBrightness;
	float m_fCameraRange;

	bool AddMarker(uint32_t identifier, uint16_t type, float fSize, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint16_t pulsePeriod, float pulseFraction,
	               int16_t rotateRate);
	void DeleteMarkerObject();
	void Render();
};

class C3dMarkers
{
public:
	static void Init();
	static void Shutdown();
	static C3dMarker* PlaceMarker(uint32_t id, uint16_t type, CVector& pos, float size, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint16_t pulsePeriod,
	                              float pulseFraction, int16_t rotateRate);
	static void PlaceMarkerSet(uint32_t id, uint16_t type, CVector& pos, float size, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint16_t pulsePeriod,
	                           float pulseFraction, int16_t rotateRate);
	static void Render();
	static void Update();

	static C3dMarker m_aMarkerArray[NUM3DMARKERS];
	static int32_t NumActiveMarkers;
	static RpClump* m_pRpClumpArray[NUMMARKERTYPES];
};

enum
{
	BRIGHTLIGHT_INVALID,
	BRIGHTLIGHT_TRAFFIC_GREEN,
	BRIGHTLIGHT_TRAFFIC_YELLOW,
	BRIGHTLIGHT_TRAFFIC_RED,

	// white
	BRIGHTLIGHT_FRONT_LONG,
	BRIGHTLIGHT_FRONT_SMALL,
	BRIGHTLIGHT_FRONT_BIG,
	BRIGHTLIGHT_FRONT_TALL,

	// red
	BRIGHTLIGHT_REAR_LONG,
	BRIGHTLIGHT_REAR_SMALL,
	BRIGHTLIGHT_REAR_BIG,
	BRIGHTLIGHT_REAR_TALL,

	BRIGHTLIGHT_SIREN, // unused

	BRIGHTLIGHT_FRONT = BRIGHTLIGHT_FRONT_LONG,
	BRIGHTLIGHT_REAR = BRIGHTLIGHT_REAR_LONG,
};

class CBrightLight
{
public:
	CVector m_pos;
	CVector m_up;
	CVector m_side;
	CVector m_front;
	float m_camDist;
	uint8_t m_type;
	uint8_t m_red;
	uint8_t m_green;
	uint8_t m_blue;
};

class CBrightLights
{
	static int NumBrightLights;
	static CBrightLight aBrightLights[NUMBRIGHTLIGHTS];

public:
	static void Init();
	static void RegisterOne(CVector pos, CVector up, CVector side, CVector front, uint8_t type, uint8_t red = 0, uint8_t green = 0, uint8_t blue = 0);
	static void Render();
	static void RenderOutGeometryBuffer();
};

enum
{
	SHINYTEXT_WALK = 1,
	SHINYTEXT_FLAT
};

class CShinyText
{
public:
	CVector m_verts[4];
	CVector2D m_texCoords[4];
	float m_camDist;
	uint8_t m_type;
	uint8_t m_red;
	uint8_t m_green;
	uint8_t m_blue;
};

class CShinyTexts
{
	static int NumShinyTexts;
	static CShinyText aShinyTexts[NUMSHINYTEXTS];

public:
	static void Init();
	static void RegisterOne(CVector p0, CVector p1, CVector p2, CVector p3, float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3,
	                        uint8_t type, uint8_t red, uint8_t green, uint8_t blue, float maxDist); //not used
	static void Render();
	static void RenderOutGeometryBuffer();
};

class CMoneyMessage
{
	friend class CMoneyMessages;

	uint32_t m_nTimeRegistered;
	CVector m_vecPosition;
	wchar m_aText[16];
	CRGBA m_Colour;
	float m_fSize;
	float m_fOpacity;

public:
	void Render();
};

class CMoneyMessages
{
	static CMoneyMessage aMoneyMessages[NUMMONEYMESSAGES];

public:
	static void Init();
	static void Render();
	static void RegisterOne(CVector vecPos, const char* pText, uint8_t bRed, uint8_t bGreen, uint8_t bBlue, float fSize, float fOpacity);
};

class CSpecialParticleStuff
{
	static uint32_t BoatFromStart;

public:
	static void CreateFoamAroundObject(CMatrix*, float, float, float, int32_t); //not used
	static void StartBoatFoamAnimation(); //not used
	static void UpdateBoatFoamAnimation(CMatrix*); //not used
};
