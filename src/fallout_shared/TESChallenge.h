#pragma once

#include "bscore/memorymanager.h"
#include "fallout_shared/BGSMessageIcon.h"
#include "fallout_shared/Defines.h"
#include "fallout_shared/TESDescription.h"
#include "fallout_shared/TESForm.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESScriptableForm.h"
#include "fallout_shared/tesicon.h"

enum CHALLENGE_TYPE {
	CHALLENGE_TYPE_KILL_LIST = 0x0000,
	CHALLENGE_TYPE_KILL_SPECIFIC = 0x0001,
	CHALLENGE_TYPE_KILL_CATEGORY = 0x0002,
	CHALLENGE_TYPE_HIT = 0x0003,
	CHALLENGE_TYPE_DISCOVER = 0x0004,
	CHALLENGE_TYPE_USE_ITEM = 0x0005,
	CHALLENGE_TYPE_AQUIRE = 0x0006,
	CHALLENGE_TYPE_SKILL = 0x0007,
	CHALLENGE_TYPE_DAMAGE = 0x0008,
	CHALLENGE_TYPE_USE_ITEM_LIST = 0x0009,
	CHALLENGE_TYPE_AQUIRE_LIST = 0x000a,
	CHALLENGE_TYPE_MISC_STAT = 0x000b,
	CHALLENGE_TYPE_CRAFT_WITH_ITEM = 0x000c,
	CHALLENGE_TYPE_SCRIPTED = 0x000d,
	CHALLENGE_TYPE_COUNT = 0x000e,
};

enum CHALLENGE_HIT_SPECIAL {
	CHALLENGE_HIT_SPECIAL_NONE = 0x0000,
	CHALLENGE_HIT_SPECIAL_CRITICAL = 0x0001,
	CHALLENGE_HIT_SPECIAL_KNOCKDOWN = 0x0002,
	CHALLENGE_HIT_SPECIAL_CRIPPLE = 0x0003,
	CHALLENGE_HIT_SPECIAL_COUNT = 0x0004,
};

struct CHALLENGE_DATA {
	int nChallengeType;	   // 0x00
	int iThreshold;		   // 0x04
	u16 nFlags;			   // 0x08
	int iInterval;		   // 0x0c
	u16 nSpecialDataOne;   // 0x10
	u16 nSpecialDataTwo;   // 0x12
	u16 nSpecialDataThree; // 0x14

	void Endian() {
		uint bab = 0;
		EndianSwapEq(nChallengeType);
		EndianSwapEq(iThreshold);
		EndianSwapEq(nFlags);
		EndianSwapEq(iInterval);
		EndianSwapEq(nSpecialDataOne);
		EndianSwapEq(nSpecialDataTwo);
		EndianSwapEq(nSpecialDataThree);
	}
};

struct CHALLENGE_PROGRESS {
	int iProgress;		// 0x0
	int nProgressFlags; // 0x4

	void Endian();
};

class TESChallenge : public TESForm,
					 public TESFullName,
					 public TESDescription,
					 public TESScriptableForm,
					 public TESIcon,
					 public BGSMessageIcon {

  public:
	BS_MEM_OVERLOADS

	TESChallenge(const TESChallenge&);
	TESChallenge();
	virtual ~TESChallenge();
	virtual void InitializeData();
	virtual void ClearData();
	void SetFormOne(TESForm*);
	void SetFormTwo(TESForm*);
	TESForm* GetFormOne();
	TESForm* GetFormTwo();
	CHALLENGE_TYPE GetChallengeType();
	void SetChallengeType(int);
	int GetStartsLocked();
	int GetRecurring();
	bool GetShowZero();
	void SetStartsLocked(bool);
	void SetRecurring(bool);
	void SetShowZero(bool);
	int GetThreshold();
	int GetInterval();
	void SetThreshold(int);
	void SetInterval(int);
	int GetSpecialOne();
	int GetSpecialTwo();
	int GetSpecialThree();
	void SetSpecialOne(int);
	void SetSpecialTwo(int);
	void SetSpecialThree(int);
	int GetUnlocked();
	void SetUnlocked(bool);
	int GetCompleted();
	void SetCompleted(bool);
	int GetCompletedRecurring();
	void SetCompletedRecurring(bool);
	int GetRemovedRecurring();
	void SetRemovedRecurring(bool);
	void ClearProgress();
	void IncrementProgress(int);
	int GetProgressValue();
	void MarkForSave();
	virtual bool Load(TESFile*);
	virtual void Save();
	virtual void Copy(TESForm*);
	virtual bool Compare(TESForm*);
	virtual void InitItem();
	CHALLENGE_DATA* GetData();
	virtual u16 GetSaveSize(uint);
	virtual void SaveGame(BGSSaveFormBuffer*);
	virtual void SaveGame(uint);
	virtual void LoadGame(BGSLoadFormBuffer*);
	virtual void LoadGame(uint, uint);

  protected:
	CHALLENGE_DATA data;		 // 0x64
	CHALLENGE_PROGRESS progress; // 0x7c
	TESForm* pFormOne;			 // 0x84
	TESForm* pFormTwo;			 // 0x88
};

class TESChallengeManager {
  public:
	TESChallengeManager();
	~TESChallengeManager();

	static void LoadChallenges();
	static void UnloadChallenges();
	static void Clear();
	static bool UpdateChallenge(CHALLENGE_TYPE, int, TESForm*, TESForm*, u16,
								u16, u16);
	static bool UpdateScriptedChallenge(TESChallenge*, uint);
	static bool UnlockChallenge(TESChallenge*);

  protected:
	static BSSimpleList<TESChallenge*> pChallengeList[14];
	static BSSimpleList<TESChallenge*> pInactiveChallengeList[14];
};
