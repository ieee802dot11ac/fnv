#pragma once

#include "bscore/memorymanager.h"
#include "fallout_shared/BGSDestructibleObjectForm.h"
#include "fallout_shared/BGSMessageIcon.h"
#include "fallout_shared/BGSPickupPutdownSounds.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESModelTextureSwap.h"
#include "fallout_shared/TESScriptableForm.h"
#include "fallout_shared/TESValueForm.h"
#include "fallout_shared/TESWeightForm.h"
#include "fallout_shared/tesicon.h"
#include "fallout_shared/tesobject.h"

class TESObjectMISC : public TESBoundObject,
					  public TESFullName,
					  public TESModelTextureSwap,
					  public TESIcon,
					  public TESScriptableForm,
					  public TESValueForm,
					  public TESWeightForm,
					  public BGSDestructibleObjectForm,
					  public BGSMessageIcon,
					  public BGSPickupPutdownSounds {
  public:
	BS_MEM_OVERLOADS

	TESObjectMISC();
	virtual ~TESObjectMISC();
	virtual void InitializeData();
	virtual bool Load(TESFile*);
	virtual void Save();
	virtual void Copy(TESForm*);
	virtual bool Compare(TESForm*);
	virtual void InitItem();
	TESSound* GetLoopingSound();
	void SetLoopingSound(TESSound*);
	virtual u16 GetSaveSize(uint);
	virtual void SaveGame(BGSSaveFormBuffer*);
	virtual void SaveGame(uint);
	virtual void LoadGame(BGSLoadFormBuffer*);
	virtual void LoadGame(uint, uint);

	static bool IsLockpick(TESForm*);

  private:
	TESSound* pLoopingSound; // 0xb8
};
