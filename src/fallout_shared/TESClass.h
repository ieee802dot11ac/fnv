#pragma once

#include "bscore/memorymanager.h"
#include "fallout_shared/TESAttributes.h"
#include "fallout_shared/TESDescription.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESTexture.h"
#include "fallout_shared/actorvalue.h"

struct CLASS_DATA {
	ActorValue::Index eTagSkills[4]; // 0x00
	s8 cClassFlags;					 // 0x10
	int iServiceFlags;				 // 0x14
	u8 cTrainingSkill;				 // 0x18
	u8 cTrainingLevel;				 // 0x19

	void Endian();
};

struct OLD_CLASS_DATA {
	ActorValue::Index eTagSkills[3]; // 0x00
	s8 cClassFlags;					 // 0x0c
	int iServiceFlags;				 // 0x10
	u8 cTrainingSkill;				 // 0x14
	u8 cTrainingLevel;				 // 0x15

	void Endian();
};

class TESClass : public TESForm,
				 public TESFullName,
				 public TESDescription,
				 public TESTexture,
				 public TESAttributes {

  public:
	BS_MEM_OVERLOADS

	TESClass();
	virtual ~TESClass();
	virtual void InitializeData();
	virtual void Save();
	virtual bool Load(TESFile*);
	virtual void Copy(TESForm*);
	virtual bool Compare(TESForm*);
	bool IsGuard();
	void SetGuard(bool);
	ActorValue::Index GetTagSkill(int);
	void SetTagSkill(int, ActorValue::Index);
	int GetFlags();
	void SetFlags(int);
	ActorValue::Index GetTrainingSkill();
	void SetTrainingSkill(ActorValue::Index);
	u8 GetTrainingSkillLevel();
	void SetTrainingSkillLevel(u8);
	bool CheckData();
	bool IsTagSkill(ActorValue::Index);
	u16 GetSaveSize();
	virtual void SaveGame(BGSSaveFormBuffer*);
	void SaveGame();
	virtual void LoadGame(BGSLoadFormBuffer*);
	void LoadGame();
	virtual void Revert(BGSLoadFormBuffer*);

	static int GetTagSkillCount();

  private:
	CLASS_DATA* GetData();
	CLASS_DATA data; // 0x54
};
