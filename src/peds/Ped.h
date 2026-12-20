#pragma once

#include "RwHelper.h"
#include "AnimManager.h"
#include "Crime.h"
#include "EventList.h"
#include "PedIK.h"
#include "PedType.h"
#include "Physical.h"
#include "Weapon.h"
#include "WeaponInfo.h"
#include "PathFind.h"
#include "Collision.h"

#define FEET_OFFSET 1.04f
#define CHECK_NEARBY_THINGS_MAX_DIST 15.0f
#define ENTER_CAR_MAX_DIST 30.0f
#define CAN_SEE_ENTITY_ANGLE_THRESHOLD DEGTORAD(60.0f)

class CAccident;
class CObject;
class CFire;
struct AnimBlendFrameData;
class CAnimBlendAssociation;
class CPedAttractor;

struct PedAudioData
{
	int m_nFixedDelayTime;
	int m_nOverrideFixedDelayTime;
	int m_nOverrideMaxRandomDelayTime;
	int m_nMaxRandomDelayTime;
};

enum
{
	ATTACK_IN_PROGRESS,
	CANT_ATTACK,
	WATCH_UNTIL_HE_DISAPPEARS,
};

enum eFormation
{
	FORMATION_UNDEFINED,
	FORMATION_REAR,
	FORMATION_REAR_LEFT,
	FORMATION_REAR_RIGHT,
	FORMATION_FRONT_LEFT,
	FORMATION_FRONT_RIGHT,
	FORMATION_LEFT,
	FORMATION_RIGHT,
	FORMATION_FRONT
};

enum FightState
{
	FIGHTSTATE_MOVE_FINISHED = -2,
	FIGHTSTATE_JUST_ATTACKED,
	FIGHTSTATE_NO_MOVE,
	FIGHTSTATE_1
};

enum
{
	ENDFIGHT_NORMAL,
	ENDFIGHT_WITH_A_STEP,
	ENDFIGHT_FAST
};

enum PedRouteType
{
	PEDROUTE_STOP_WHEN_DONE = 1,
	PEDROUTE_GO_BACKWARD_WHEN_DONE,
	PEDROUTE_GO_TO_START_WHEN_DONE
};

enum FightMoveHitLevel
{
	HITLEVEL_NULL,
	HITLEVEL_GROUND,
	HITLEVEL_LOW,
	HITLEVEL_MEDIUM,
	HITLEVEL_HIGH
};

struct FightMove
{
	AnimationId animId;
	float startFireTime;
	float endFireTime;
	float comboFollowOnTime;
	float strikeRadius;
	float extendReachMultiplier;
	uint8_t hitLevel; // FightMoveHitLevel
	uint8_t damage;
	uint8_t flags;
};

// TODO: This is eFightState on mobile.
enum PedFightMoves
{
	FIGHTMOVE_NULL,
	// Attacker
	FIGHTMOVE_STDPUNCH,
	FIGHTMOVE_IDLE,
	FIGHTMOVE_SHUFFLE_F,
	FIGHTMOVE_KNEE,
	FIGHTMOVE_PUNCHHOOK,
	FIGHTMOVE_PUNCHJAB,
	FIGHTMOVE_PUNCH,
	FIGHTMOVE_LONGKICK,
	FIGHTMOVE_ROUNDHOUSE,
	// Directionals
	FIGHTMOVE_FWDLEFT,
	FIGHTMOVE_FWDRIGHT,
	FIGHTMOVE_BACKKICK,
	FIGHTMOVE_BACKFLIP,
	FIGHTMOVE_BACKLEFT,
	FIGHTMOVE_BACKRIGHT,
	FIGHTMOVE_RIGHTSWEEP,
	// Special
	FIGHTMOVE_GROUNDKICK,
	// Opponent
	FIGHTMOVE_HITFRONT,
	FIGHTMOVE_HITBACK,
	FIGHTMOVE_HITRIGHT,
	FIGHTMOVE_HITLEFT,
	FIGHTMOVE_HITBODY,
	FIGHTMOVE_HITCHEST,
	FIGHTMOVE_HITHEAD,
	FIGHTMOVE_HITBIGSTEP,
	FIGHTMOVE_HITONFLOOR,
	FIGHTMOVE_HITBEHIND,
	FIGHTMOVE_MELEE1,
	FIGHTMOVE_MELEE2,
	FIGHTMOVE_MELEE3,
	FIGHTMOVE_IDLE2NORM,
	NUM_FIGHTMOVES
};

enum ePedPieceTypes
{
	PEDPIECE_TORSO,
	PEDPIECE_MID,
	PEDPIECE_LEFTARM,
	PEDPIECE_RIGHTARM,
	PEDPIECE_LEFTLEG,
	PEDPIECE_RIGHTLEG,
	PEDPIECE_HEAD,
};

enum eWaitState
{
	WAITSTATE_FALSE,
	WAITSTATE_TRAFFIC_LIGHTS,
	WAITSTATE_CROSS_ROAD,
	WAITSTATE_CROSS_ROAD_LOOK,
	WAITSTATE_LOOK_PED,
	WAITSTATE_LOOK_SHOP,
	WAITSTATE_LOOK_ACCIDENT,
	WAITSTATE_FACEOFF_GANG,
	WAITSTATE_DOUBLEBACK,
	WAITSTATE_HITWALL,
	WAITSTATE_TURN180,
	WAITSTATE_SURPRISE,
	WAITSTATE_STUCK,
	WAITSTATE_LOOK_ABOUT,
	WAITSTATE_PLAYANIM_DUCK,
	WAITSTATE_PLAYANIM_COWER,
	WAITSTATE_PLAYANIM_TAXI,
	WAITSTATE_PLAYANIM_HANDSUP,
	WAITSTATE_PLAYANIM_HANDSCOWER,
	WAITSTATE_PLAYANIM_CHAT,
	WAITSTATE_FINISH_FLEE,
	WAITSTATE_SIT_DOWN,
	WAITSTATE_SIT_DOWN_RVRS,
	WAITSTATE_SIT_UP,
	WAITSTATE_SIT_IDLE,
	WAITSTATE_USE_ATM,
	WAITSTATE_SUN_BATHE_PRE,
	WAITSTATE_SUN_BATHE_DOWN,
	WAITSTATE_SUN_BATHE_IDLE,
	WAITSTATE_RIOT,
	WAITSTATE_FAST_FALL,
	WAITSTATE_BOMBER,
	WAITSTATE_STRIPPER,
	WAITSTATE_GROUND_ATTACK,
	WAITSTATE_LANCESITTING,
	WAITSTATE_PLAYANIM_HANDSUP_SIMPLE,
};

enum eObjective
{
	OBJECTIVE_NONE,
	OBJECTIVE_WAIT_ON_FOOT,
	OBJECTIVE_WAIT_ON_FOOT_FOR_COP,
	OBJECTIVE_FLEE_ON_FOOT_TILL_SAFE,
	OBJECTIVE_GUARD_SPOT,
	OBJECTIVE_GUARD_AREA,
	OBJECTIVE_WAIT_IN_CAR,
	OBJECTIVE_WAIT_IN_CAR_THEN_GET_OUT,
	OBJECTIVE_KILL_CHAR_ON_FOOT,
	OBJECTIVE_KILL_CHAR_ANY_MEANS,
	OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE,
	OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS,
	OBJECTIVE_GOTO_CHAR_ON_FOOT,
	OBJECTIVE_GOTO_CHAR_ON_FOOT_WALKING,
	OBJECTIVE_HASSLE_CHAR,
	OBJECTIVE_FOLLOW_CHAR_IN_FORMATION,
	OBJECTIVE_LEAVE_CAR,
	OBJECTIVE_ENTER_CAR_AS_PASSENGER,
	OBJECTIVE_ENTER_CAR_AS_DRIVER,
	OBJECTIVE_FOLLOW_CAR_IN_CAR,
	OBJECTIVE_FIRE_AT_OBJECT_FROM_VEHICLE,
	OBJECTIVE_DESTROY_OBJECT,
	OBJECTIVE_DESTROY_CAR,
	OBJECTIVE_GOTO_AREA_ANY_MEANS,
	OBJECTIVE_GOTO_AREA_ON_FOOT,
	OBJECTIVE_RUN_TO_AREA,
	OBJECTIVE_GOTO_AREA_IN_CAR,
	OBJECTIVE_FOLLOW_CAR_ON_FOOT_WITH_OFFSET,
	OBJECTIVE_GUARD_ATTACK,
	OBJECTIVE_SET_LEADER,
	OBJECTIVE_FOLLOW_ROUTE,
	OBJECTIVE_SOLICIT_VEHICLE,
	OBJECTIVE_HAIL_TAXI,
	OBJECTIVE_CATCH_TRAIN,
	OBJECTIVE_BUY_ICE_CREAM,
	OBJECTIVE_STEAL_ANY_CAR,
	OBJECTIVE_STEAL_ANY_MISSION_CAR,
	OBJECTIVE_MUG_CHAR,
	OBJECTIVE_LEAVE_CAR_AND_DIE,
	OBJECTIVE_GOTO_SEAT_ON_FOOT,
	OBJECTIVE_GOTO_ATM_ON_FOOT,
	OBJECTIVE_FLEE_CAR,
	OBJECTIVE_SUN_BATHE,
	OBJECTIVE_GOTO_BUS_STOP_ON_FOOT,
	OBJECTIVE_GOTO_PIZZA_ON_FOOT,
	OBJECTIVE_GOTO_SHELTER_ON_FOOT,
	OBJECTIVE_AIM_GUN_AT,
	OBJECTIVE_WANDER,
	OBJECTIVE_WAIT_ON_FOOT_AT_SHELTER,
	OBJECTIVE_SPRINT_TO_AREA,
	OBJECTIVE_KILL_CHAR_ON_BOAT,
	OBJECTIVE_SOLICIT_FOOT,
	OBJECTIVE_WAIT_ON_FOOT_AT_BUS_STOP,
	OBJECTIVE_GOTO_ICE_CREAM_VAN_ON_FOOT,
	OBJECTIVE_WAIT_ON_FOOT_AT_ICE_CREAM_VAN,
	OBJ_55,
	OBJ_56,
	OBJ_57,
	OBJ_58,
	OBJ_59
};

enum
{
	RANDOM_CHAR = 1,
	MISSION_CHAR,
	UNK_CHAR,
};

enum PedLineUpPhase
{
	LINE_UP_TO_CAR_START,
	LINE_UP_TO_CAR_END,
	LINE_UP_TO_CAR_2, // Buggy. Used for cops arresting you from passenger door
	LINE_UP_TO_CAR_FALL
};

enum PedOnGroundState
{
	NO_PED,
	PED_IN_FRONT_OF_ATTACKER,
	PED_ON_THE_FLOOR,
	PED_DEAD_ON_THE_FLOOR
};

enum PointBlankNecessity
{
	NO_POINT_BLANK_PED,
	POINT_BLANK_FOR_WANTED_PED,
	POINT_BLANK_FOR_SOMEONE_ELSE
};

enum PedState
{
	PED_NONE,
	PED_IDLE,
	PED_LOOK_ENTITY,
	PED_LOOK_HEADING,
	PED_WANDER_RANGE,
	PED_WANDER_PATH,
	PED_SEEK_POS,
	PED_SEEK_ENTITY,
	PED_FLEE_POS,
	PED_FLEE_ENTITY,
	PED_PURSUE,
	PED_FOLLOW_PATH,
	PED_SNIPER_MODE,
	PED_ROCKET_MODE,
	PED_DUMMY,
	PED_PAUSE,
	PED_ATTACK,
	PED_FIGHT,
	PED_FACE_PHONE,
	PED_MAKE_CALL,
	PED_CHAT,
	PED_MUG,
	PED_AIM_GUN,
	PED_AI_CONTROL,
	PED_SEEK_CAR,
	PED_SEEK_IN_BOAT,
	PED_FOLLOW_ROUTE,
	PED_CPR,
	PED_SOLICIT,
	PED_BUY_ICECREAM,
	PED_INVESTIGATE,
	PED_STEP_AWAY,
	PED_ON_FIRE,
	PED_SUN_BATHE,
	PED_FLASH,
	PED_JOG,
	PED_ANSWER_MOBILE,

	PED_UNKNOWN, // Same with IDLE, but also infects up to 5 peds with same pedType and WANDER_PATH, so they become stone too. HANG_OUT in Fire_Head's idb

	PED_STATES_NO_AI,

	PED_ABSEIL,
	PED_SIT,
	PED_JUMP,
	PED_FALL,
	PED_GETUP,
	PED_STAGGER,
	PED_DIVE_AWAY,

	PED_STATES_NO_ST,
	PED_ENTER_TRAIN,
	PED_EXIT_TRAIN,
	PED_ARREST_PLAYER,

	PED_DRIVING,
	PED_PASSENGER,
	PED_TAXI_PASSENGER,
	PED_OPEN_DOOR,
	PED_DIE,
	PED_DEAD,
	PED_CARJACK,
	PED_DRAG_FROM_CAR,
	PED_ENTER_CAR,
	PED_STEAL_CAR,
	PED_EXIT_CAR,
	PED_HANDS_UP,
	PED_ARRESTED,
	PED_DEPLOY_STINGER
};

enum eMoveState
{
	PEDMOVE_NONE,
	PEDMOVE_STILL,
	PEDMOVE_WALK,
	PEDMOVE_JOG,
	PEDMOVE_RUN,
	PEDMOVE_SPRINT,
	PEDMOVE_THROWN
};

extern float gfTommyFatness;

class CVehicle;

class CPed : public CPhysical
{
public:
	// 0x128
	CStoredCollPoly m_collPoly;
	float m_fCollisionSpeed;

	// cf. https://github.com/DK22Pac/plugin-sdk/blob/master/plugin_sa/game_sa/CPed.h from R*
	uint32_t bIsStanding : 1;
	uint32_t bWasStanding : 1;
	uint32_t bIsAttacking : 1; // doesn't reset after fist fight
	uint32_t bIsPointingGunAt : 1;
	uint32_t bIsLooking : 1;
	uint32_t bKeepTryingToLook : 1; // if we can't look somewhere due to unreachable angles
	uint32_t bIsRestoringLook : 1;
	uint32_t bIsAimingGun : 1;

	uint32_t bIsRestoringGun : 1;
	uint32_t bCanPointGunAtTarget : 1;
	uint32_t bIsTalking : 1;
	uint32_t bIsInTheAir : 1;
	uint32_t bIsLanding : 1;
	uint32_t bIsRunning : 1; // on some conditions
	uint32_t bHitSomethingLastFrame : 1;
	uint32_t bVehEnterDoorIsBlocked : 1; // because someone else enters/exits from there

	uint32_t bCanPedEnterSeekedCar : 1;
	uint32_t bRespondsToThreats : 1;
	uint32_t bRenderPedInCar : 1;
	uint32_t bChangedSeat : 1;
	uint32_t bUpdateAnimHeading : 1;
	uint32_t bBodyPartJustCameOff : 1;
	uint32_t bIsShooting : 1;
	uint32_t bFindNewNodeAfterStateRestore : 1;

	uint32_t bHasACamera : 1; // does ped possess a camera to document accidents involves fire/explosion
	uint32_t bGonnaInvestigateEvent : 1;
	uint32_t bPedIsBleeding : 1;
	uint32_t bStopAndShoot : 1; // Ped cannot reach target to attack with fist, need to use gun
	uint32_t bIsPedDieAnimPlaying : 1;
	uint32_t bUsePedNodeSeek : 1;
	uint32_t bObjectiveCompleted : 1;
	uint32_t bScriptObjectiveCompleted : 1;

	uint32_t bKindaStayInSamePlace : 1;
	uint32_t bBeingChasedByPolice : 1;
	uint32_t bNotAllowedToDuck : 1;
	uint32_t bCrouchWhenShooting : 1;
	uint32_t bIsDucking : 1;
	uint32_t bGetUpAnimStarted : 1;
	uint32_t bDoBloodyFootprints : 1;
	uint32_t bFleeAfterExitingCar : 1;

	uint32_t bWanderPathAfterExitingCar : 1;
	uint32_t bIsLeader : 1;
	uint32_t bDontDragMeOutCar : 1; // unfinished feature
	uint32_t m_ped_flagF8 : 1;
	uint32_t bWillBeQuickJacked : 1;
	uint32_t bCancelEnteringCar : 1; // after door is opened or couldn't be opened due to it's locked
	uint32_t bObstacleShowedUpDuringKillObjective : 1;
	uint32_t bDuckAndCover : 1;

	uint32_t bStillOnValidPoly : 1; // set if the polygon the ped is on is still valid for collision
	uint32_t bAllowMedicsToReviveMe : 1;
	uint32_t bResetWalkAnims : 1;
	uint32_t bStartWanderPathOnFoot : 1; // exits the car if he's in it, reset after path found
	uint32_t bOnBoat : 1; // not just driver, may be just standing
	uint32_t bBusJacked : 1;
	uint32_t bGonnaKillTheCarJacker : 1; // only set when car is jacked from right door and when arrested by police
	uint32_t bFadeOut : 1;

	uint32_t bKnockedUpIntoAir : 1; // has ped been knocked up into the air by a car collision
	uint32_t bHitSteepSlope : 1; // has ped collided/is standing on a steep slope (surface type)
	uint32_t bCullExtraFarAway : 1; // special ped only gets culled if it's extra far away (for roadblocks)
	uint32_t bClearObjective : 1;
	uint32_t bTryingToReachDryLand : 1; // has ped just exited boat and trying to get to dry land
	uint32_t bCollidedWithMyVehicle : 1;
	uint32_t bRichFromMugging : 1; // ped has lots of cash cause they've been mugging people
	uint32_t bChrisCriminal : 1; // Is a criminal as killed during Chris' police mission (should be counted as such)

	uint32_t bShakeFist : 1; // test shake hand at look entity
	uint32_t bNoCriticalHits : 1; // if set, limbs won't came off
	uint32_t bVehExitWillBeInstant : 1;
	uint32_t bHasAlreadyBeenRecorded : 1;
	uint32_t bFallenDown : 1;
	uint32_t bDontAcceptIKLookAts : 1;
	uint32_t bReachedAttractorHeadingTarget : 1;
	uint32_t bTurnedAroundOnAttractor : 1;

	uint32_t bHasAlreadyUsedAttractor : 1;
	uint32_t bHasAlreadyStoleACar : 1;
	uint32_t bCarPassenger : 1;
	uint32_t bFleeWhenStanding : 1;
	uint32_t bGotUpOfMyOwnAccord : 1;
	uint32_t bMiamiViceCop : 1;
	uint32_t bMoneyHasBeenGivenByScript : 1; //
	uint32_t bHasBeenPhotographed : 1; //

	uint32_t bIsDrowning : 1;
	uint32_t bDrownsInWater : 1;
	uint32_t bWaitForLeaderToComeCloser : 1;
	uint32_t bHeldHostageInCar : 1;
	uint32_t bIsPlayerFriend : 1;
	uint32_t bHeadStuckInCollision : 1;
	uint32_t bDeadPedInFrontOfCar : 1;
	uint32_t bStayInCarOnJack : 1;

	uint32_t bDontFight : 1;
	uint32_t bDoomAim : 1;
	uint32_t bCanBeShotInVehicle : 1;
	uint32_t bCanGiveUpSunbathing : 1;
	uint32_t bMakeFleeScream : 1;
	uint32_t bPushedAlongByCar : 1;
	uint32_t bRemoveMeWhenIGotIntoCar : 1;
	uint32_t bIgnoreThreatsBehindObjects : 1;

	uint32_t bNeverEverTargetThisPed : 1;
	uint32_t bCrouchWhenScared : 1;
	uint32_t bKnockedOffBike : 1;
	uint32_t b158_8 : 1;
	uint32_t bCollectBusFare : 1;
	uint32_t bBoughtIceCream : 1;
	uint32_t bDonePositionOutOfCollision : 1;
	uint32_t bCanAttackPlayerWithCops : 1;

	// our own flags
	uint32_t m_ped_flagI80 : 1; // KANGAROO_CHEAT define makes use of this as cheat toggle

	uint8_t m_gangFlags;
	uint8_t m_unused15D; // these 3 can't be padding but had to actually have been members ...
	uint8_t m_unused15E;
	uint8_t m_unused15F;
	uint8_t CharCreatedBy;
	eObjective m_objective;
	eObjective m_prevObjective;
	CPed* m_pedInObjective;
	CVehicle* m_carInObjective;
	CVector m_nextRoutePointPos;
	float m_attractorHeading;
	CPed* m_leader;
	eFormation m_pedFormation;
	uint32_t m_fearFlags;
	CEntity* m_threatEntity;
	CVector2D m_eventOrThreat;
	uint32_t m_eventType;
	CEntity* m_pEventEntity;
	float m_fAngleToEvent;
	AnimBlendFrameData* m_pFrames[PED_NODE_MAX];
	RpAtomic* m_pWeaponModel;
	AssocGroupId m_animGroup;
	CAnimBlendAssociation* m_pVehicleAnim;
	CVector2D m_vecAnimMoveDelta;
	CVector m_vecOffsetSeek;
	CPedIK m_pedIK;
	float m_actionX;
	float m_actionY;
	uint32_t m_nPedStateTimer;
	PedState m_nPedState;
	PedState m_nLastPedState;
	eMoveState m_nMoveState;
	int32_t m_nStoredMoveState;
	int32_t m_nPrevMoveState;
	eWaitState m_nWaitState;
	uint32_t m_nWaitTimer;
	CPathNode* m_pathNodesToGo[8];
	int16_t m_nNumPathNodes;
	int16_t m_nCurPathNodeId;
	CEntity* m_followPathWalkAroundEnt;
	CEntity* m_followPathTargetEnt;
	uint32_t m_pathNodeTimer;
	CPathNode m_pathNodeObjPool[8];
	CPathNode* m_pCurPathNode;
	int8_t m_nPathDir;
	CPathNode* m_pLastPathNode;
	CPathNode* m_pNextPathNode;
	CVector m_followPathDestPos;
	float m_followPathAbortDist;
	eMoveState m_followPathMoveState;
	float m_fHealth;
	float m_fArmour;
	uint32_t m_nExtendedRangeTimer;
	int16_t m_routeLastPoint;
	uint16_t m_routeStartPoint;
	int16_t m_routePointsPassed;
	int16_t m_routeType; // See PedRouteType
	int16_t m_routePointsBeingPassed;
	CVector2D m_moved;
	float m_fRotationCur;
	float m_fRotationDest;
	float m_headingRate;
	uint16_t m_vehDoor;
	int16_t m_walkAroundType;
	CPhysical* m_pCurrentPhysSurface;
	CVector m_vecOffsetFromPhysSurface;
	CEntity* m_pCurSurface;
	CVector m_vecSeekPos;
	CEntity* m_pSeekTarget;
	CVehicle* m_pMyVehicle;
	bool bInVehicle;
	float m_distanceToCountSeekDone;
	float m_acceptableHeadingOffset;
	CVehicle* m_vehicleInAccident;
	CPedAttractor* m_attractor;
	int32_t m_positionInQueue;
	bool bRunningToPhone;
	int16_t m_phoneId;
	eCrimeType m_crimeToReportOnPhone;
	uint32_t m_phoneTalkTimer;
	CAccident* m_lastAccident;
	uint32_t m_nPedType;
	CPedStats* m_pedStats;
	CVector2D m_fleeFromPos;
	CEntity* m_fleeFrom;
	uint32_t m_fleeTimer;
	CEntity* m_threatEx; // TODO(Miami): What is this?
	CEntity* m_collidingEntityWhileFleeing;
	uint32_t m_collidingThingTimer;
	CEntity* m_pCollidingEntity;
	uint8_t m_stateUnused;
	uint32_t m_timerUnused;
	class CRange2D* m_wanderRangeBounds;
	CWeapon m_weapons[TOTAL_WEAPON_SLOTS];
	eWeaponType m_storedWeapon;
	eWeaponType m_delayedWeapon;
	uint32_t m_delayedWeaponAmmo;
	uint8_t m_currentWeapon; // eWeaponType
	uint8_t m_maxWeaponTypeAllowed; // eWeaponType
	uint8_t m_wepSkills;
	uint8_t m_wepAccuracy;
	CEntity* m_pPointGunAt;
	CVector m_vecHitLastPos;
	uint32_t m_curFightMove;
	uint32_t m_lastFightMove;
	uint8_t m_fightButtonPressure;
	int8_t m_fightState;
	bool m_takeAStepAfterAttack;
	uint8_t m_bleedCounter;
	CFire* m_pFire;
	CEntity* m_pLookTarget;
	float m_fLookDirection;
	int32_t m_wepModelID;
	uint32_t m_leaveCarTimer;
	uint32_t m_getUpTimer;
	uint32_t m_lookTimer;
	uint32_t m_chatTimer;
	uint32_t m_attackTimer;
	uint32_t m_shootTimer; // shooting is a part of attack
	uint32_t m_carJackTimer;
	uint32_t m_objectiveTimer;
	uint32_t m_duckTimer;
	uint32_t m_duckAndCoverTimer;
	uint32_t m_bloodyFootprintCountOrDeathTime; // Death time when bDoBloodyFootprints is false. Weird decision
	uint32_t m_shotTime;
	uint32_t m_ceaseAttackTimer;
	uint8_t m_panicCounter;
	bool m_deadBleeding;
	int8_t m_bodyPartBleeding; // PedNode, but -1 if there isn't
	CPed* m_nearPeds[10];
	uint16_t m_numNearPeds;
	uint16_t m_nPedMoney;
	int8_t m_lastWepDam;
	CEntity* m_lastDamEntity;
	CEntity* m_attachedTo;
	CVector m_vecAttachOffset;
	uint16_t m_attachType;
	float m_attachRotStep;
	uint32_t m_attachWepAmmo;
	uint32_t m_threatFlags;
	uint32_t m_threatCheckTimer;
	uint32_t m_threatCheckInterval;
	int32_t m_delayedSoundID;
	uint32_t m_delayedSoundTimer;
	uint32_t m_lastSoundStart;
	uint32_t m_soundStart;
	uint16_t m_lastQueuedSound;
	uint16_t m_queuedSound;
	bool m_canTalk;
	uint32_t m_lastComment;
	CVector m_vecSpotToGuard;
	float m_radiusToGuard;

	static void* operator new(size_t) throw();
	static void* operator new(size_t, int) throw();
	static void operator delete(void*, size_t) throw();
	static void operator delete(void*, int) throw();

	CPed(uint32_t pedType);
	~CPed();

	void DeleteRwObject();
	void SetModelIndex(uint32_t mi);
	void ProcessControl();
	void Teleport(CVector);
	void PreRender();
	void Render();
	bool SetupLighting();
	void RemoveLighting(bool);
	void FlagToDestroyWhenNextProcessed();
	int32_t ProcessEntityCollision(CEntity*, CColPoint*);

	virtual void SetMoveAnim();

	void AddWeaponModel(int id);
	void AimGun();
	void KillPedWithCar(CVehicle* veh, float impulse);
	void Say(uint16_t audio);
	void Say(uint16_t audio, int32_t time);
	void SetLookFlag(CEntity* target, bool keepTryingToLook, bool cancelPrevious = false);
	void SetLookFlag(float direction, bool keepTryingToLook, bool cancelPrevious = false);
	void SetLookTimer(int time);
	void SetDie(AnimationId anim = ANIM_STD_KO_FRONT, float arg1 = 4.0f, float arg2 = 0.0f);
	void SetDead();
	void ApplyHeadShot(eWeaponType weaponType, CVector pos, bool evenOnPlayer);
	void RemoveBodyPart(PedNode nodeId, int8_t direction);
	bool OurPedCanSeeThisOne(CEntity* target, bool shootablesDoBlock = false);
	void Avoid();
	void Attack();
	void ClearAimFlag();
	void ClearLookFlag();
	void RestorePreviousState();
	void ClearAttack();
	bool IsPedHeadAbovePos(float zOffset);
	void RemoveWeaponModel(int modelId);
	void SetCurrentWeapon(eWeaponType weaponType);
	void SetCurrentWeapon(int weapon);
	void Duck();
	void ClearDuck(bool = false);
	void ClearPointGunAt();
	void BeingDraggedFromCar();
	void RestartNonPartialAnims();
	void LineUpPedWithCar(PedLineUpPhase phase);
	void SetPedPositionInCar();
	void PlayFootSteps();
	void QuitEnteringCar();
	void BuildPedLists();
	int32_t GiveWeapon(eWeaponType weaponType, uint32_t ammo, bool unused = true);
	void CalculateNewOrientation();
	float WorkOutHeadingForMovingFirstPerson(float);
	void CalculateNewVelocity();
	bool CanSeeEntity(CEntity*, float threshold = CAN_SEE_ENTITY_ANGLE_THRESHOLD);
	void RestorePreviousObjective();
	void SetIdle();
#if _MSC_VER >= 1920 && _MSC_VER < 1929
	__declspec(noinline) // workaround for a compiler bug, hooray MS :P
#endif
	void
	SetObjective(eObjective, void*);
	void SetObjective(eObjective);
	void SetObjective(eObjective, int16_t, int16_t);
	void SetObjective(eObjective, CVector);
	void SetObjective(eObjective, float, const CVector&);
	void ClearChat();
	void InformMyGangOfAttack(CEntity*);
	void ReactToAttack(CEntity*);
	void SetDuck(uint32_t, bool = false);
	void RegisterThreatWithGangPeds(CEntity*);
	bool TurnBody();
	void Chat();
	void CheckAroundForPossibleCollisions();
	void SetSeek(CVector, float);
	void SetSeek(CEntity*, float);
	bool MakePhonecall();
	bool FacePhone();
	CPed* CheckForDeadPeds();
	bool CheckForExplosions(CVector2D& area);
	CPed* CheckForGunShots();
	uint8_t CheckForPointBlankPeds(CPed*);
	bool CheckIfInTheAir();
	void ClearAll();
	void SetPointGunAt(CEntity*);
	bool Seek();
	bool SetWanderPath(int8_t);
	bool SetFollowPath(CVector dest, float radius, eMoveState state, CEntity*, CEntity*, int);
	bool SetFollowPathStatic();
	bool SetFollowPathDynamic();
	void ClearAttackByRemovingAnim();
	void SetStoredState();
	void StopNonPartialAnims();
	bool InflictDamage(CEntity*, eWeaponType, float, ePedPieceTypes, uint8_t);
	void ClearFlee();
	void ClearFall();
	void SetGetUp();
	void ClearInvestigateEvent();
	void ClearLeader();
	void ClearLook();
	void ClearObjective();
	void ClearPause();
	void ClearSeek();
	void ClearWeapons();
	void RestoreGunPosition();
	void RestoreHeadingRate();
	void SetAimFlag(CEntity* to);
	void SetAimFlag(float angle);
	void SetAmmo(eWeaponType weaponType, uint32_t ammo);
	void SetEvasiveStep(CPhysical*, uint8_t);
	void GrantAmmo(eWeaponType, uint32_t);
	void SetEvasiveDive(CPhysical*, uint8_t);
	void SetAttack(CEntity*);
	void StartFightAttack(uint8_t);
	void SetWaitState(eWaitState, void*);
	bool FightStrike(CVector&, bool);
	void FightHitPed(CPed*, CVector&, CVector&, int16_t);
	int32_t ChooseAttackPlayer(uint8_t, bool);
	int32_t ChooseAttackAI(uint8_t, bool);
	int GetLocalDirection(const CVector2D&);
	void StartFightDefend(uint8_t, uint8_t, uint8_t);
	void PlayHitSound(CPed*);
	void SetFall(int, AnimationId, uint8_t);
	void SetFlee(CEntity*, int);
	void SetFlee(CVector2D const&, int);
	void RemoveDrivebyAnims();
	void RemoveInCarAnims();
	void CollideWithPed(CPed*);
	void SetDirectionToWalkAroundObject(CEntity*);
	bool SetDirectionToWalkAroundVehicle(CVehicle*);
	void RemoveWeaponAnims(int, float);
	void CreateDeadPedMoney();
	void CreateDeadPedWeaponPickups();
	void CreateDeadPedPickupCoors(float* x, float* y, float* z);
	void SetAttackTimer(uint32_t);
	void SetBeingDraggedFromCar(CVehicle*, uint32_t, bool);
	void SetRadioStation();
	void SetBuyIceCream();
	void SetChat(CEntity*, uint32_t);
	void DeadPedMakesTyresBloody();
	void MakeTyresMuddySectorList(CPtrList&);
	bool DuckAndCover();
	void EndFight(uint8_t);
	void EnterCar();
	uint8_t GetNearestTrainPedPosition(CVehicle*, CVector&);
	uint8_t GetNearestTrainDoor(CVehicle*, CVector&);
	void ExitCar();
	void Fight();
	bool FindBestCoordsFromNodes(CVector, CVector*);
	void Wait();
	void ProcessObjective();
	CVector* SeekFollowingPath();
	void Flee();
	void FollowPath();
	CVector GetFormationPosition();
	void GetNearestDoor(CVehicle*, CVector&);
	bool GetNearestPassengerDoor(CVehicle*, CVector&);
	int GetNextPointOnRoute();
	int GetWeaponSlot(eWeaponType);
	bool CanWeRunAndFireWithWeapon();
	void GoToNearestDoor(CVehicle*);
	bool HaveReachedNextPointOnRoute(float);
	void Idle();
	void InTheAir();
	void SetLanding();
	void InvestigateEvent();
	bool IsPedDoingDriveByShooting();
	bool IsRoomToBeCarJacked();
	void SetInvestigateEvent(eEventType, CVector2D, float, uint16_t, float);
	bool LookForInterestingNodes();
	void LookForSexyCars();
	void LookForSexyPeds();
	void Mug();
	void MoveHeadToLook();
	void Pause();
	void ProcessBuoyancy();
	void ServiceTalking();
	void SetJump();
	void WanderPath();
	void ReactToPointGun(CEntity*);
	void SeekCar();
	bool PositionPedOutOfCollision();
	bool PositionAnyPedOutOfCollision();
	bool RunToReportCrime(eCrimeType);
	bool PlacePedOnDryLand();
	bool PossiblyFindBetterPosToSeekCar(CVector*, CVehicle*);
	void UpdateFromLeader();
	uint32_t ScanForThreats();
	void SetEnterCar(CVehicle*, uint32_t);
	bool WarpPedToNearEntityOffScreen(CEntity*);
	void SetExitCar(CVehicle*, uint32_t);
	void SetFormation(eFormation);
	bool WillChat(CPed*);
	void SetEnterCar_AllClear(CVehicle*, uint32_t, uint32_t);
	void SetSolicit(uint32_t time);
	void ScanForInterestingStuff();
	void WarpPedIntoCar(CVehicle*);
	void SetCarJack(CVehicle*);
	bool WarpPedToNearLeaderOffScreen();
	void Solicit();
	void SetExitBoat(CVehicle*);
	void ClearFollowPath();
	void GiveDelayedWeapon(eWeaponType weapon, uint32_t ammo);
	void RequestDelayedWeapon();
	void AddInCarAnims(CVehicle* car, bool isDriver);
	bool CanBeDamagedByThisGangMember(CPed*);
	void AnswerMobile();
	void BuyIceCream();
	void CheckThreatValidity();
	void ClearAnswerMobile();
	void SetAnswerMobile();
	void AttachPedToEntity(CEntity*, CVector, uint16_t, float, eWeaponType);
	void DettachPedFromEntity();
	void PedShuffle();
	void DriveVehicle();
	void PositionAttachedPed();
	bool CanUseTorsoWhenLooking();
	void ScanForDelayedResponseThreats();

	// Static methods
	static CVector GetLocalPositionToOpenCarDoor(CVehicle* veh, uint32_t component, float offset);
	static CVector GetPositionToOpenCarDoor(CVehicle* veh, uint32_t component, float seatPosMult);
	static CVector GetPositionToOpenCarDoor(CVehicle* veh, uint32_t component);
	static void Initialise();
	static void SetAnimOffsetForEnterOrExitVehicle();
	static void LoadFightData();

	// Callbacks
	static void PedGetupCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedStaggerCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedEvadeCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishDieAnimCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishedWaitCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishLaunchCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishHitHeadCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimGetInCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimDoorOpenCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimPullPedOutCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimDoorCloseCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetInCarCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetOutCarCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimAlignCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetDraggedOutCarCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimStepOutCarCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetInTrainCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishedAttackCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishedReloadCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishFightMoveCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimDoorCloseRollingCB(CAnimBlendAssociation* assoc, void* arg);
	static void FinishJumpCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedLandCB(CAnimBlendAssociation* assoc, void* arg);
	static void RestoreHeadingRateCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetQuickDraggedOutCarPositionCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetDraggedOutCarPositionCB(CAnimBlendAssociation* assoc, void* arg);
	static void DeleteSunbatheIdleAnimCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetPreviousStateCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedAnimShuffleCB(CAnimBlendAssociation* assoc, void* arg);
	static void PedSetGetInCarPositionCB(CAnimBlendAssociation* assoc, void* arg);

	bool IsPlayer() const;
	bool IsFemale() { return m_nPedType == PEDTYPE_CIVFEMALE || m_nPedType == PEDTYPE_PROSTITUTE; }
	bool UseGroundColModel();
	bool CanSetPedState();
	bool IsPedInControl();
	bool CanPedDriveOff();
	bool CanBeDeleted();
	bool CanBeDeletedEvenInVehicle();
	bool CanStrafeOrMouseControl();
	bool CanPedReturnToState();
	void SetMoveState(eMoveState);
	bool IsTemporaryObjective(eObjective objective);
	void SetObjectiveTimer(int);
	bool SelectGunIfArmed();
	bool IsPointerValid();
	void SortPeds(CPed**, int, int);
	void ForceStoredObjective(eObjective);
	void SetStoredObjective();
	void SetLeader(CEntity* leader);
	void SetPedStats(ePedStats);
	bool IsGangMember() const;
	void Die();
	void Fall();
	bool IsPedShootable();
	void Look();
	void SetInTheAir();
	void RestoreHeadPosition();
	void PointGunAt();
	bool ServiceTalkingWhenDead();
	void SetShootTimer(uint32_t);
	void SetSeekCar(CVehicle*, uint32_t);
	void SetSeekBoatPosition(CVehicle*);
	void WanderRange();
	void SetFollowRoute(int16_t, int16_t);
	void SeekBoatPosition();
	void UpdatePosition();
	CObject* SpawnFlyingComponent(int, int8_t);
	void SetCarJack_AllClear(CVehicle*, uint32_t, uint32_t);
	bool CanPedJumpThis(CEntity* unused, CVector* damageNormal = nullptr);
	void SetNewAttraction(CPedAttractor* pAttractor, const CVector& pos, float, float, int);
	void ClearWaitState();
	void Undress(const char*);
	void Dress();
	int32_t KillCharOnFootMelee(CVector&, CVector&, CVector&);
	int32_t KillCharOnFootArmed(CVector&, CVector&, CVector&);
	void SetLook(CEntity* to);
	void SetLook(float direction);

	bool HasWeaponSlot(uint8_t slot) { return m_weapons[slot].m_eWeaponType != WEAPONTYPE_UNARMED; }
	CWeapon& GetWeapon(uint8_t slot) { return m_weapons[slot]; }
	CWeapon* GetWeapon() { return &m_weapons[m_currentWeapon]; }

	PedState GetPedState() { return m_nPedState; }
	void SetPedState(PedState state)
	{
		if (GetPedState() == PED_FOLLOW_PATH && state != PED_FOLLOW_PATH)
			ClearFollowPath();
		m_nPedState = state;
	}
	bool Dead() { return m_nPedState == PED_DEAD; }
	bool Dying() { return m_nPedState == PED_DIE; }
	bool DyingOrDead() { return m_nPedState == PED_DIE || m_nPedState == PED_DEAD; }
	bool OnGround() { return m_nPedState == PED_FALL || m_nPedState == PED_DIE || m_nPedState == PED_DEAD; }
	bool OnGroundOrGettingUp() { return OnGround() || m_nPedState == PED_GETUP; }

	bool Driving() { return m_nPedState == PED_DRIVING; }
	bool InVehicle() { return bInVehicle && m_pMyVehicle; } // True when ped is sitting/standing in vehicle, not in enter/exit state.
	bool EnteringCar() { return m_nPedState == PED_ENTER_CAR || m_nPedState == PED_CARJACK; }
	bool HasAttractor();
	bool IsUseAttractorObjective(eObjective obj)
	{
		return obj == OBJECTIVE_GOTO_ATM_ON_FOOT || obj == OBJECTIVE_GOTO_ICE_CREAM_VAN_ON_FOOT || obj == OBJECTIVE_GOTO_PIZZA_ON_FOOT ||
		       obj == OBJECTIVE_GOTO_SEAT_ON_FOOT || obj == OBJECTIVE_GOTO_SHELTER_ON_FOOT || obj == OBJECTIVE_GOTO_BUS_STOP_ON_FOOT;
	}

	void ReplaceWeaponWhenExitingVehicle();
	void RemoveWeaponWhenEnteringVehicle();
	bool IsNotInWreckedVehicle() { return m_pMyVehicle != nullptr && ((CEntity*)m_pMyVehicle)->GetStatus() != STATUS_WRECKED; }

	// My names. Inlined in VC
	AnimationId GetFireAnimNotDucking(CWeaponInfo* weapon)
	{
		if (m_nPedType == PEDTYPE_COP && weapon->IsFlagSet(WEAPONFLAG_COP3_RD))
			return Get3rdFireAnim(weapon);
		else
			return GetPrimaryFireAnim(weapon);
	}

	static AnimationId Get3rdFireAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_COP3_RD))
			return ANIM_WEAPON_FIRE_3RD;
		else
			return (AnimationId)0;
	}

	static AnimationId GetFireAnimGround(CWeaponInfo* weapon, bool kickFloorIfNone = true)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_GROUND_2ND))
			return ANIM_WEAPON_CROUCHFIRE;
		else if (weapon->IsFlagSet(WEAPONFLAG_GROUND_3RD))
			return ANIM_WEAPON_FIRE_3RD;
		else if (kickFloorIfNone)
			return ANIM_STD_KICKGROUND;
		else
			return (AnimationId)0;
	}

	static AnimationId GetPrimaryFireAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_ANIMDETONATE))
			return ANIM_STD_DETONATE;
		else
			return ANIM_WEAPON_FIRE;
	}

	static AnimationId GetCrouchReloadAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_RELOAD))
			return ANIM_WEAPON_CROUCHRELOAD;
		else
			return (AnimationId)0;
	}

	static AnimationId GetCrouchFireAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_CROUCHFIRE))
			return ANIM_WEAPON_CROUCHFIRE;
		else
			return (AnimationId)0;
	}

	static AnimationId GetReloadAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_RELOAD))
			return ANIM_WEAPON_RELOAD;
		else
			return (AnimationId)0;
	}

	static AnimationId GetFightIdleWithMeleeAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_FIGHTMODE))
			return ANIM_MELEE_IDLE_FIGHTMODE;
		else
			return (AnimationId)0;
	}

	static AnimationId GetFinishingAttackAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_FINISH_3RD))
			return ANIM_MELEE_ATTACK_FINISH;
		else
			return (AnimationId)0;
	}

	static AnimationId GetSecondFireAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_USE_2ND))
			return ANIM_WEAPON_FIRE_2ND;
		else
			return (AnimationId)0;
	}

	static AnimationId GetMeleeStartAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_PARTIALATTACK))
			return ANIM_MELEE_ATTACK_START;
		else
			return (AnimationId)0;
	}

	static AnimationId GetThrowAnim(CWeaponInfo* weapon)
	{
		if (weapon->IsFlagSet(WEAPONFLAG_THROW))
			return ANIM_THROWABLE_START_THROW;
		else
			return (AnimationId)0;
	}
	// --

	// My additions, because there were many, many instances of that.
	inline void SetFindPathAndFlee(CEntity* fleeFrom, int time, bool walk = false)
	{
		SetFlee(fleeFrom, time);
		bUsePedNodeSeek = true;
		m_pNextPathNode = nullptr;
		if (walk)
			SetMoveState(PEDMOVE_WALK);
	}

	inline void SetFindPathAndFlee(CVector2D const& from, int time, bool walk = false)
	{
		SetFlee(from, time);
		bUsePedNodeSeek = true;
		m_pNextPathNode = nullptr;
		if (walk)
			SetMoveState(PEDMOVE_WALK);
	}
	// --

	inline void SetWeaponLockOnTarget(CEntity* target)
	{
		if (m_pPointGunAt)
			m_pPointGunAt->CleanUpOldReference(&m_pPointGunAt);

		m_pPointGunAt = (CPed*)target;
		if (target)
			((CEntity*)target)->RegisterReference(&m_pPointGunAt);
	}

	// Using this to abstract nodes of skinned and non-skinned meshes
	CVector GetNodePosition(int32_t node)
	{
		RwV3d pos = { 0.0f, 0.0f, 0.0f };
		RpHAnimHierarchy* hier = GetAnimHierarchyFromSkinClump(GetClump());
		int32_t idx = RpHAnimIDGetIndex(hier, m_pFrames[node]->nodeID);
		RwMatrix* mats = RpHAnimHierarchyGetMatrixArray(hier);
		pos = mats[idx].pos;
		return pos;
	}
	void TransformToNode(CVector& pos, int32_t node)
	{
		RpHAnimHierarchy* hier = GetAnimHierarchyFromSkinClump(GetClump());
		int32_t idx = RpHAnimIDGetIndex(hier, m_pFrames[node]->nodeID);
		RwMatrix* mats = RpHAnimHierarchyGetMatrixArray(hier);
		RwV3dTransformPoints(&pos, &pos, 1, &mats[idx]);
	}

	// set by 0482:set_threat_reaction_range_multiplier opcode
	static uint16_t nThreatReactionRangeMultiplier;

	// set by 0481:set_enter_car_range_multiplier opcode
	static uint16_t nEnterCarRangeMultiplier;

	static bool bNastyLimbsCheat;
	static bool bFannyMagnetCheat;
	static bool bPedCheat3;
	static CVector2D ms_vec2DFleePosition;

	// Mobile things
	void DebugDrawPedDestination(CPed*, int, int);
	void DebugDrawPedDesiredHeading(CPed*, int, int);
	void DebugDrawCollisionRadius(float, float, float, float, int);
	void DebugDrawVisionRange(CVector, float);
	void DebugDrawVisionSimple(CVector, float);
	void DebugDrawLook();
	void DebugDrawPedPsyche();
	void DebugDrawDebugLines();

	static void SwitchDebugDisplay();
	static int GetDebugDisplay();

	void DebugDrawLookAtPoints();
	void DebugRenderOnePedText();
	void DebugRenderClosePedText();

	virtual void Save(uint8_t*& buf);
	virtual void Load(uint8_t*& buf);
};

void FinishTalkingOnMobileCB(CAnimBlendAssociation* assoc, void* arg);
void StartTalkingOnMobileCB(CAnimBlendAssociation* assoc, void* arg);
void PlayRandomAnimationsFromAnimBlock(CPed* ped, AssocGroupId animGroup, uint32_t first, uint32_t amount);

VALIDATE_SIZE(CPed, 0x5F4);

bool IsPedPointerValid(CPed*);
bool IsPedPointerValid_NotInWorld(CPed*);
