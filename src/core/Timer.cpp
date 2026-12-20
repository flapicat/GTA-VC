#define WITHWINDOWS
#include "common.h"
#include "platform.h"
#include "crossplatform.h"

#include "DMAudio.h"
#include "Record.h"
#include "Timer.h"
#include "SpecialFX.h"

uint32_t CTimer::m_snTimeInMilliseconds;
uint32_t CTimer::m_snTimeInMillisecondsPauseMode = 1;

uint32_t CTimer::m_snTimeInMillisecondsNonClipped;
uint32_t CTimer::m_snPreviousTimeInMilliseconds;
uint32_t CTimer::m_FrameCounter;
float CTimer::ms_fTimeScale;
float CTimer::ms_fTimeStep;
float CTimer::ms_fTimeStepNonClipped;
bool CTimer::m_UserPause;
bool CTimer::m_CodePause;
uint32_t CTimer::m_LogicalFrameCounter;
uint32_t CTimer::m_LogicalFramesPassed;

uint32_t _nCyclesPerMS = 1;

LARGE_INTEGER _oldPerfCounter;
LARGE_INTEGER perfSuspendCounter;
#define RsTimerType uint32_t

RsTimerType oldPcTimer;

RsTimerType suspendPcTimer;

uint32_t suspendDepth;

void CTimer::Initialise()
{
	debug("Initialising CTimer...\n");

	ms_fTimeScale = 1.0f;
	ms_fTimeStep = 1.0f;
	suspendDepth = 0;
	m_UserPause = false;
	m_CodePause = false;
	m_snTimeInMillisecondsNonClipped = 0;
	m_snPreviousTimeInMilliseconds = 0;
	m_snTimeInMilliseconds = 1;
	m_LogicalFrameCounter = 0;
	m_LogicalFramesPassed = 0;

	LARGE_INTEGER perfFreq;
	if (QueryPerformanceFrequency(&perfFreq))
	{
		OutputDebugString("Performance counter available\n");
		_nCyclesPerMS = uint32_t(perfFreq.QuadPart / 1000);
		QueryPerformanceCounter(&_oldPerfCounter);
	}
	else
	{
		OutputDebugString("Performance counter not available, using millesecond timer\n");
		_nCyclesPerMS = 0;
		oldPcTimer = psTimer();
	}

	m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds;

	m_FrameCounter = 0;

	DMAudio.ResetTimers(m_snPreviousTimeInMilliseconds);

	debug("CTimer ready\n");
}

void CTimer::Shutdown()
{
	;
}

void CTimer::Update()
{
	static double frameTimeLogical = 0.0;
	static double frameTimeFraction = 0.0;
	static double frameTimeFractionScaled = 0.0;
	double frameTime;
	double dblUpdInMs;

	m_snPreviousTimeInMilliseconds = m_snTimeInMilliseconds;

	if ((double)_nCyclesPerMS != 0.0)
	{
		LARGE_INTEGER pc;
		QueryPerformanceCounter(&pc);

		int32_t updInCycles = (pc.LowPart - _oldPerfCounter.LowPart); // & 0x7FFFFFFF; pointless

		_oldPerfCounter = pc;

		float updInCyclesScaled = GetIsPaused() ? updInCycles : updInCycles * ms_fTimeScale;

		frameTime = updInCyclesScaled / (double)_nCyclesPerMS;

		dblUpdInMs = (double)updInCycles / (double)_nCyclesPerMS;
	}
	else
	{
		RsTimerType timer = psTimer();

		RsTimerType updInMs = timer - oldPcTimer;

		frameTime = (double)updInMs * ms_fTimeScale;

		oldPcTimer = timer;

		dblUpdInMs = (double)updInMs;
	}

	// count frames as if we're running at 30 fps
	m_LogicalFramesPassed = 0;
	frameTimeLogical += dblUpdInMs;
	while (frameTimeLogical >= 1000.0 / 30.0)
	{
		frameTimeLogical -= 1000.0 / 30.0;
		m_LogicalFramesPassed++;
	}
	m_LogicalFrameCounter += m_LogicalFramesPassed;

	frameTimeFraction += dblUpdInMs;
	frameTimeFractionScaled += frameTime;

	m_snTimeInMillisecondsPauseMode += uint32_t(frameTimeFraction);

	if (GetIsPaused())
		ms_fTimeStep = 0.0f;
	else
	{
		m_snTimeInMilliseconds += uint32_t(frameTimeFractionScaled);
		m_snTimeInMillisecondsNonClipped += uint32_t(frameTimeFractionScaled);
		ms_fTimeStep = frameTime / 1000.0f * 50.0f;
	}
	frameTimeFraction -= uint32_t(frameTimeFraction);
	frameTimeFractionScaled -= uint32_t(frameTimeFractionScaled);

	if (ms_fTimeStep < 0.01f && !GetIsPaused() && !CSpecialFX::bSnapShotActive)
		ms_fTimeStep = 0.01f;

	ms_fTimeStepNonClipped = ms_fTimeStep;

	if (!CRecordDataForGame::IsPlayingBack())
	{
		ms_fTimeStep = Min(3.0f, ms_fTimeStep);

		if ((m_snTimeInMilliseconds - m_snPreviousTimeInMilliseconds) > 60)
			m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds + 60;
	}

	if (CRecordDataForChase::IsRecording())
	{
		ms_fTimeStep = 1.0f;
		m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds + 16;
	}

	m_FrameCounter++;
}

void CTimer::Suspend()
{
	if (++suspendDepth > 1)
		return;

	if ((double)_nCyclesPerMS != 0.0)
		QueryPerformanceCounter(&perfSuspendCounter);
	else
		suspendPcTimer = psTimer();
}

void CTimer::Resume()
{
	if (--suspendDepth != 0)
		return;

	if ((double)_nCyclesPerMS != 0.0)
	{
		LARGE_INTEGER pc;
		QueryPerformanceCounter(&pc);

		_oldPerfCounter.LowPart += pc.LowPart - perfSuspendCounter.LowPart;
	}
	else
		oldPcTimer += psTimer() - suspendPcTimer;
}

uint32_t CTimer::GetCyclesPerMillisecond()
{
	if (_nCyclesPerMS != 0)
		return _nCyclesPerMS;
	else
		return 1;
}

uint32_t CTimer::GetCurrentTimeInCycles()
{
	if (_nCyclesPerMS != 0)
	{
		LARGE_INTEGER pc;
		QueryPerformanceCounter(&pc);
		return (pc.LowPart - _oldPerfCounter.LowPart); // & 0x7FFFFFFF; pointless
	}
	else
		return psTimer() - oldPcTimer;
}

bool CTimer::GetIsSlowMotionActive()
{
	return ms_fTimeScale < 1.0f;
}

void CTimer::Stop()
{
	m_snPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
}

void CTimer::StartUserPause()
{
	m_UserPause = true;
}

void CTimer::EndUserPause()
{
	m_UserPause = false;
}

uint32_t CTimer::GetCyclesPerFrame()
{
	return 20;
}
