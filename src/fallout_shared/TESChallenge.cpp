#include "TESChallenge.h"
#include "bsmain/Setting.h"
#include "bsmain/messagehandler.h"
#include "fallout/misc/saveload/BGSLoadFormBuffer.h"
#include "fallout_shared/BGSMessageIcon.h"
#include "fallout_shared/TESDescription.h"
#include "fallout_shared/TESFullName.h"
#include "fallout_shared/TESScriptableForm.h"
#include "fallout_shared/TESTexture.h"
#include "fallout_shared/XGameSetting.h"
#include "fallout_shared/enums.h"
#include <cstring>

SETTING(GameSettingCollection, sChallengeComplete, "Challenge Completed")
SETTING(GameSettingCollection, sChallengeProgress, "Challenge Progress")

void TESChallenge::InitializeData() {
	memset(&data, 0, sizeof(CHALLENGE_DATA));
	memset(&progress, 0, sizeof(CHALLENGE_PROGRESS));
	data.nFlags |= 4;
	pFormOne = nullptr;
	pFormTwo = nullptr;
}

void TESChallenge::ClearData() {}

void TESChallenge::InitItem() {
	if (!GetInitialized()) {
		TESScriptableForm::InitItem(this);
		uint form_fid = reinterpret_cast<uint>(pFormOne);
		if (form_fid != 0) {
			AddCompileIndex(form_fid, GetFile(-1));
			pFormOne = dynamic_cast<TESForm*>(GetFormByNumericID(form_fid));
			if (pFormOne == nullptr) {
				Warning("MASTERFILE: Could not find Form (%08X) for "
						"container '%s' (%08X).",
						form_fid, GetFormEditorID(), GetFormID());
			}
		}
		form_fid = reinterpret_cast<uint>(pFormTwo);
		if (form_fid != 0) {
			AddCompileIndex(form_fid, GetFile(-1));
			pFormTwo = dynamic_cast<TESForm*>(GetFormByNumericID(form_fid));
			if (pFormTwo == nullptr) {
				Warning("MASTERFILE: Could not find Form (%08X) for "
						"container '%s' (%08X).",
						form_fid, GetFormEditorID(), GetFormID());
			}
		}
		SetInitialized(true);
	}
}

bool TESChallenge::Load(TESFile* apFile) {
	LoadForm(apFile);
	SetInitialized(false);
	for (CHUNK_ID chunk = apFile->GetTESChunk(); chunk != NO_CHUNK;
		 chunk = apFile->GetTESChunk()) {
		switch (chunk) {
		case DATA_ID: {
			LoadData(apFile, &data, sizeof(CHALLENGE_DATA));
			if (apFile->GetLittleEndian()) {
				data.Endian();
			}
		} break;
			LOADEDITORID
			LOADOBJBOUND
			LOADSCRIPTOB
			LOADFULLNAME
			LOADMESGICON
		case ICON_ID: {
			LoadTextureChunk(this, apFile);
		} break;
		case DESC_ID: {
			LoadDescriptionData(this, apFile);
		} break;
		case SNAM_ID: {
			uint data = 0;
			apFile->GetChunkData(data);
			pFormOne = reinterpret_cast<TESForm*>(data);
		} break;
		case XNAM_ID: {
			uint data = 0;
			apFile->GetChunkData(data);
			pFormTwo = reinterpret_cast<TESForm*>(data);
		} break;
		default:
			break;
		}
		if (!apFile->NextChunk())
			break;
	}
	return true;
}

void TESChallenge::Save() {
	StartForm();
	TESFullName::Save();
	TESTexture::Save(ICON_ID);
	BGSMessageIcon::Save(MICO_ID);
	TESScriptableForm::Save();
	TESDescription::Save();
	if (QEndianSwapOnSave()) {
		data.Endian();
	}
	__SaveData(&data, sizeof(CHALLENGE_DATA));
	if (QEndianSwapOnSave()) {
		data.Endian();
	}
	if (pFormOne)
		AddChunk(SNAM_ID, pFormOne->GetFormID());
	if (pFormTwo)
		AddChunk(XNAM_ID, pFormTwo->GetFormID());
	CloseForm();
}

void TESChallenge::Copy(TESForm* apCopy) {
	TESChallenge* apCopy_Challenge = dynamic_cast<TESChallenge*>(apCopy);
	if (apCopy_Challenge != nullptr) {
		data = apCopy_Challenge->data;
		pFormOne = apCopy_Challenge->pFormOne;
		pFormTwo = apCopy_Challenge->pFormTwo;
		CopyAllComponents(apCopy);
	}
}

bool TESChallenge::Compare(TESForm* apCompare) {
	TESChallenge* apComp_Challenge = dynamic_cast<TESChallenge*>(apCompare);
	if (apComp_Challenge == nullptr) {
		return true;
	}
	if (memcmp(&data, &apComp_Challenge->data, sizeof(CHALLENGE_DATA))) {
		return true;
	}
	if (int(pFormTwo) != int(apComp_Challenge->pFormTwo)) {
		return true;
	}
	if (int(pFormOne) != int(apComp_Challenge->pFormOne)) {
		return true;
	}
	if (CompareAllComponents(apComp_Challenge)) {
		return true;
	}
	return false;
}

u16 TESChallenge::GetSaveSize(uint aiFlags) {
	return TESForm::GetSaveSize(aiFlags);
}

void TESChallenge::SaveGame(uint aiFlags) {}

void TESChallenge::LoadGame(uint aiFlags, uint aiCurrentFlags) {
	TESForm::LoadGame(aiFlags, aiCurrentFlags);
}

void TESChallenge::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
	TESForm::SaveGame(apSaveGameBuffer);
	apSaveGameBuffer->SaveDataEndian(&progress.iProgress, sizeof(int),
									 sizeof(int), 0);
	apSaveGameBuffer->SaveDataEndian(&progress.nProgressFlags, sizeof(int),
									 sizeof(int), 0);
}

void TESChallenge::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
	TESForm::LoadGame(apLoadGameBuffer);
	apLoadGameBuffer->LoadDataEndian(&progress.iProgress, sizeof(int),
									 sizeof(int));
	apLoadGameBuffer->LoadDataEndian(&progress.nProgressFlags, sizeof(int),
									 sizeof(int));
}

void TESChallenge::MarkForSave() { AddChange(2); }

void TESChallengeManager::UnloadChallenges() {}

void TESChallengeManager::LoadChallenges() {}

bool TESChallengeManager::UpdateChallenge(CHALLENGE_TYPE cType, int iCount,
										  TESForm* pFormOne, TESForm* pFormTwo,
										  u16 nSpecialDataOne,
										  u16 nSpecialDataTwo,
										  u16 nSpecialDataThree) {
	return true;
}

bool TESChallengeManager::UpdateScriptedChallenge(TESChallenge* apChallenge,
												  uint iCount) {
	return false;
}

bool TESChallengeManager::UnlockChallenge(TESChallenge* pChallenge) {
	return true;
}

TESChallenge::~TESChallenge() {}

TESChallenge::TESChallenge() {
	InitializeData();
	SetFormType(CHAL_ID);
}
