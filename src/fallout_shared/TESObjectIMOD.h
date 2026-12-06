#pragma once

#include "bscore/memorymanager.h"
#include "fallout_shared/BGSDestructibleObjectForm.h"
#include "fallout_shared/BGSMessageIcon.h"
#include "fallout_shared/BGSPickupPutdownSounds.h"
#include "fallout_shared/TESDescription.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESModelTextureSwap.h"
#include "fallout_shared/TESScriptableForm.h"
#include "fallout_shared/TESValueForm.h"
#include "fallout_shared/TESWeightForm.h"
#include "fallout_shared/tesicon.h"
#include "fallout_shared/tesobject.h"

class TESObjectIMOD : public TESBoundObject,
					  public TESFullName,
					  public TESModelTextureSwap,
					  public TESIcon,
					  public TESScriptableForm,
					  public TESDescription,
					  public TESValueForm,
					  public TESWeightForm,
					  public BGSDestructibleObjectForm,
					  public BGSMessageIcon,
					  public BGSPickupPutdownSounds {
  public:
	BS_MEM_OVERLOADS

	TESObjectIMOD();
	virtual ~TESObjectIMOD();
	virtual bool Load(TESFile*);
	virtual void Save();
	virtual void Copy(TESForm*);
	virtual bool Compare(TESForm*);
	virtual void InitItem();
	virtual u16 GetSaveSize(uint);
	virtual void SaveGame(BGSSaveFormBuffer*);
	virtual void SaveGame(uint);
	virtual void LoadGame(BGSLoadFormBuffer*);
	virtual void LoadGame(uint, uint);
};
