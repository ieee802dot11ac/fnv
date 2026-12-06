#include "TESObjectMISC.h"
#include "bsmain/messagehandler.h"
#include "fallout_shared/BGSDestructibleObjectForm.h"
#include "fallout_shared/BGSMessageIcon.h"
#include "fallout_shared/BGSPickupPutdownSounds.h"
#include "fallout_shared/Defines.h"
#include "fallout_shared/TESForm.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESModelTextureSwap.h"
#include "fallout_shared/TESScriptableForm.h"
#include "fallout_shared/TESTexture.h"
#include "fallout_shared/TESValueForm.h"

void TESObjectMISC::InitializeData(void) { pLoopingSound = nullptr; }

void TESObjectMISC::InitItem(void) {
	if (!GetInitialized()) {
		TESScriptableForm::InitItem(this);
		BGSDestructibleObjectForm::InitItem(this);
		TESModelTextureSwap::InitItem(this);
		BGSPickupPutdownSounds::InitItem(this);
		uint snd_fid = reinterpret_cast<uint>(pLoopingSound);
		if (snd_fid != 0) {
			AddCompileIndex(snd_fid, GetFile(-1));
			pLoopingSound =
				dynamic_cast<TESSound*>(GetFormByNumericID(snd_fid));
			if (pLoopingSound == nullptr) {
				Warning("MASTERFILE: Could not find pLoopingSound (%08X) for "
						"container '%s' (%08X).",
						snd_fid, GetFormEditorID(), GetFormID());
			}
		}
		SetInitialized(true);
	}
}

bool TESObjectMISC::Load(TESFile* apFile) {
	LoadForm(apFile);
	SetInitialized(false);
	for (CHUNK_ID chunk = apFile->GetTESChunk(); chunk != NO_CHUNK;
		 chunk = apFile->GetTESChunk()) {
		switch (chunk) {
		case DATA_ID: {
			LoadData(apFile, nullptr, 0);
		} break;
			LOADEDITORID
			LOADOBJBOUND
		case MODS_ID: {
			uint size = apFile->GetChunkSize();
			void* buf = _alloca(size);
			apFile->GetChunkData(buf, size);
			UnpackTextureSwapChunkData(buf, size, apFile->GetFormVersion());
		} break;
			LOADSCRIPTOB
			LOADFULLNAME
			LOADMESGICON
		case ICON_ID: {
			LoadTextureChunk(this, apFile);
		} break;
		case RNAM_ID: {
			uint pickup_id = 0;
			apFile->GetChunkData(pickup_id);
			SetPickupSound(reinterpret_cast<TESSound*>(pickup_id));
		} break;
		case YNAM_ID: {
			uint pickup_id = 0;
			apFile->GetChunkData(pickup_id);
			pLoopingSound = reinterpret_cast<TESSound*>(pickup_id);
		} break;
		case ZNAM_ID: {
			uint putdown_id = 0;
			apFile->GetChunkData(putdown_id);
			SetPutdownSound(reinterpret_cast<TESSound*>(putdown_id));
		} break;
		case DSTD_ID: {
			LoadChunk(this, apFile);
		} break;
		case MODL_ID: {
			LoadModelChunk(this, apFile);
		} break;
		default:
			break;
		}
		if (!apFile->NextChunk())
			break;
	}
	return true;
}

void TESObjectMISC::Save(void) {
	StartForm();
	TESFullName::Save();
	TESModelTextureSwap::Save(MODL_ID, MODT_ID, MODS_ID);
	TESTexture::Save(ICON_ID);
	BGSMessageIcon::Save(MICO_ID);
	TESScriptableForm::Save();
	BGSDestructibleObjectForm::Save();
	BGSPickupPutdownSounds::Save();
	SaveData();
	if (pLoopingSound != nullptr) {
		AddChunk(RNAM_ID, pLoopingSound->GetFormID());
	}
	CloseForm();
}

void TESObjectMISC::Copy(TESForm* apCopy) {
	TESObjectMISC* apCopy_MISC = dynamic_cast<TESObjectMISC*>(apCopy);
	if (apCopy_MISC != nullptr) {
		pLoopingSound = apCopy_MISC->pLoopingSound;
		CopyAllComponents(apCopy);
	}
}

bool TESObjectMISC::Compare(TESForm* apCompare) {
	TESObjectMISC* apComp_MISC = dynamic_cast<TESObjectMISC*>(apCompare);
	if (apComp_MISC == nullptr) {
		return true;
	}
	if (int(pLoopingSound) != int(apComp_MISC->pLoopingSound)) {
		return true;
	}
	if (CompareAllComponents(apComp_MISC)) {
		return true;
	}
	return false;
}

u16 TESObjectMISC::GetSaveSize(uint aiFlags) {
	u16 formsiz = TESForm::GetSaveSize(aiFlags);
	u16 valuesiz = TESValueForm::GetSaveSize(aiFlags);
	return formsiz + valuesiz;
}

void TESObjectMISC::SaveGame(uint aiFlags) {
	TESForm::SaveGame(aiFlags);
	TESValueForm::SaveGame(aiFlags);
}

void TESObjectMISC::LoadGame(uint aiFlags, uint aiCurrentFlags) {
	TESForm::LoadGame(aiFlags, aiCurrentFlags);
	TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}

void TESObjectMISC::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
	TESForm::SaveGame(apSaveGameBuffer);
	TESValueForm::SaveGame(apSaveGameBuffer);
}
void TESObjectMISC::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
	TESForm::LoadGame(apLoadGameBuffer);
	TESValueForm::LoadGame(apLoadGameBuffer);
}

TESObjectMISC::~TESObjectMISC() { ClearData(); }

TESObjectMISC::TESObjectMISC() : pLoopingSound(nullptr) {
	SetFormType(MISC_ID);
	SetInitialized(true);
}
