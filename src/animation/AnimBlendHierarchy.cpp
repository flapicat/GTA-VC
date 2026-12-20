#include "common.h"

#include "AnimBlendSequence.h"
#include "AnimBlendHierarchy.h"
#include "AnimManager.h"

CAnimBlendHierarchy::CAnimBlendHierarchy()
{
	sequences = nullptr;
	numSequences = 0;
	compressed = 0;
	totalLength = 0.0f;
	linkPtr = nullptr;
}

void CAnimBlendHierarchy::Shutdown()
{
	CAnimManager::RemoveFromUncompressedCache(this);
	RemoveAnimSequences();
	totalLength = 0.0f;
	compressed = 0;
}

void CAnimBlendHierarchy::SetName(char* name)
{
	strncpy(this->name, name, 24);
}

void CAnimBlendHierarchy::CalcTotalTime()
{
	int i, j;

	totalLength = 0.0f;

	for (i = 0; i < numSequences; i++)
	{
		if (sequences[i].numFrames == 0)
			continue;

		totalLength = Max(totalLength, sequences[i].GetKeyFrame(sequences[i].numFrames - 1)->deltaTime);
		for (j = sequences[i].numFrames - 1; j >= 1; j--)
		{
			KeyFrame* kf1 = sequences[i].GetKeyFrame(j);
			KeyFrame* kf2 = sequences[i].GetKeyFrame(j - 1);
			kf1->deltaTime -= kf2->deltaTime;
		}
	}
}

void CAnimBlendHierarchy::CalcTotalTimeCompressed()
{
	int i, j;

	totalLength = 0.0f;

	for (i = 0; i < numSequences; i++)
	{
		if (sequences[i].numFrames == 0)
			continue;

		totalLength = Max(totalLength, sequences[i].GetKeyFrameCompressed(sequences[i].numFrames - 1)->GetDeltaTime());
		for (j = sequences[i].numFrames - 1; j >= 1; j--)
		{
			KeyFrameCompressed* kf1 = sequences[i].GetKeyFrameCompressed(j);
			KeyFrameCompressed* kf2 = sequences[i].GetKeyFrameCompressed(j - 1);
			kf1->deltaTime -= kf2->deltaTime;
		}
	}
}

void CAnimBlendHierarchy::RemoveQuaternionFlips()
{
	int i;

	for (i = 0; i < numSequences; i++)
		sequences[i].RemoveQuaternionFlips();
}

void CAnimBlendHierarchy::RemoveAnimSequences()
{
	delete[] sequences;
	sequences = nullptr;
	numSequences = 0;
}

void CAnimBlendHierarchy::Uncompress()
{
	compressed = 0;
	if (totalLength == 0.0f)
	{
		RemoveQuaternionFlips();
		CalcTotalTime();
	}
}

void CAnimBlendHierarchy::RemoveUncompressedData()
{
	compressed = 1;
}
