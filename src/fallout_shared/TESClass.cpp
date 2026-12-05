#include "TESClass.h"
#include "bsmain/messagehandler.h"
#include "fallout/misc/saveload/BGSLoadFormBuffer.h"
#include "fallout/misc/saveload/TESSaveLoadGame.h"
#include "fallout_shared/Defines.h"
#include "fallout_shared/actorvalue.h"
#include "fallout_shared/enums.h"
#include <cstring>

void CLASS_DATA::Endian() {
	EndianSwapEq(iServiceFlags);
	for (int i = 0; i < 4; i++) {
		EndianSwapEq(reinterpret_cast<u32&>(eTagSkills[i]));
	}
}

void OLD_CLASS_DATA::Endian() {
	EndianSwapEq(iServiceFlags);
	for (int i = 0; i < 3; i++) {
		EndianSwapEq(reinterpret_cast<u32&>(eTagSkills[i]));
	}
}

void TESClass::Save() {
	StartForm();
	TESFullName::Save();
	TESDescription::Save();
	TESTexture::Save(ICON_ID);
	if (QEndianSwapOnSave()) {
		data.Endian();
	}
	__AddChunkData(DATA_ID, &data, sizeof(data));
	if (QEndianSwapOnSave()) {
		data.Endian();
	}
	char special[7];
	TESAttributes::Save(special);
	AddChunkArray(ATTR_ID, special, 7);
	CloseForm();
}

bool TESClass::Compare(TESForm* apCompare) {
	TESClass* apComp_Class = dynamic_cast<TESClass*>(apCompare);
	if (!apComp_Class) {
		return true;
	} else if (CompareAllComponents(apComp_Class)) {
		return true;
	} else if (memcmp(&data, &apComp_Class->data, sizeof(CLASS_DATA))) {
		return true;
	}
	return false;
}

void TESClass::Copy(TESForm* apCopy) {
	TESClass* apCopy_Class = dynamic_cast<TESClass*>(apCopy);
	if (apCopy_Class) {
		CopyAllComponents(apCopy);
		memcpy(&data, &apCopy_Class->data, sizeof(CLASS_DATA));
	}
}

bool TESClass::IsGuard() { return data.cClassFlags & 0x2; }

void TESClass::SetTagSkill(int aiIndex, ActorValue::Index aeSkill) {
	bool is_skill =
		aeSkill >= ActorValue::SKILL_START && aeSkill < ActorValue::SKILL_END;
	if (!is_skill && aeSkill != ActorValue::SKILL_NONE) {
		return;
	}
	data.eTagSkills[aiIndex] = aeSkill;
	AddChange(2);
}

void TESClass::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
	TESForm::SaveGame(apSaveGameBuffer);
	if (apSaveGameBuffer->GetChangeFlags().CheckFlags(2)) {
		for (int i = 0; i < 4; i++) {
			apSaveGameBuffer->SaveDataEndian(&data.eTagSkills[i], 4, 4, 0);
		}
	}
}

void TESClass::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
	TESForm::LoadGame(apLoadGameBuffer);
	if (apLoadGameBuffer->GetChangeFlags().CheckFlags(2)) {
		for (int i = 0; i < 4; i++) {
			apLoadGameBuffer->LoadDataEndian(&data.eTagSkills[i], 4, 4);
		}
	}
}

void TESClass::InitializeData() {
	memset(&data, 0, sizeof(data));
	for (int i = 0; i < 4; i++) {
		data.eTagSkills[i] = ActorValue::SKILL_NONE;
		AddChange(2);
	}
}

bool TESClass::Load(TESFile* apFile) {
	if (apFile->GetTESForm() != CLAS_ID)
		return false;
	LoadForm(apFile);
	for (CHUNK_ID chunk = apFile->GetTESChunk(); chunk != NO_CHUNK;
		 chunk = apFile->GetTESChunk()) {
		switch (chunk) {
			LOADOBJBOUND
			LOADEDITORID
		case DATA_ID: {
			if (apFile->GetChunkSize() ==
				GetDataSizeAdded() + sizeof(CLASS_DATA)) {
				LoadData(apFile, &data, sizeof(CLASS_DATA));
				if (apFile->GetLittleEndian()) {
					data.Endian();
				}
			} else if (apFile->GetChunkSize() != sizeof(OLD_CLASS_DATA) &&
					   apFile->GetChunkSize() !=
						   GetDataSizeAdded() + sizeof(OLD_CLASS_DATA)) {
				apFile->GetChunkData(&data, sizeof(CLASS_DATA));
				if (apFile->GetLittleEndian()) {
					data.Endian();
				}
			} else {
				OLD_CLASS_DATA olddata;
				if (apFile->GetChunkSize() ==
					GetDataSizeAdded() + sizeof(OLD_CLASS_DATA)) {
					LoadData(apFile, &olddata, sizeof(OLD_CLASS_DATA));
				} else {
					apFile->GetChunkData(&olddata, sizeof(OLD_CLASS_DATA));
				}
				if (apFile->GetLittleEndian()) {
					olddata.Endian();
				}
				data.cClassFlags = olddata.cClassFlags;
				data.iServiceFlags = olddata.iServiceFlags;
				data.cTrainingLevel = olddata.cTrainingLevel;
				data.cTrainingSkill = olddata.cTrainingSkill;
				data.eTagSkills[0] = olddata.eTagSkills[0];
				data.eTagSkills[1] = olddata.eTagSkills[1];
				data.eTagSkills[2] = olddata.eTagSkills[2];
			}
		} break;
		case ICON_ID: {
			LoadTextureChunk(this, apFile);
		} break;
		case FULL_ID: {
			LoadFullNameChunk(this, apFile);
		} break;
		case DESC_ID: {
			LoadDescriptionData(this, apFile);
		} break;
		case ATTR_ID: {
			char special[7];
			apFile->GetChunkData(&special, sizeof(special));
			TESAttributes::Load(special);
		} break;
		default:
			break;
		}
		if (!apFile->NextChunk())
			break;
	}
	auto skilllvl = data.cTrainingSkill + ActorValue::SKILL_START;
	bool valid_file = true;
	bool valid_level =
		skilllvl >= ActorValue::SKILL_START && skilllvl < ActorValue::SKILL_END;
	if (!valid_level) {
		valid_file = false;
		data.cTrainingSkill = valid_level;
	}
	if (!valid_file) {
		Warning("MASTERFILE: Class %s contains invalid data. Make sure all "
				"attributes and skills are unique.",
				GetFormEditorID());
	}
	return true;
}

void TESClass::SaveGame(void) {}

void TESClass::LoadGame(void) {
	pSaveLoadGameOLD->LoadGameDataOLD(&data, sizeof(CLASS_DATA));
#ifdef _MSC_VER
	data.Endian();
#endif
	u8 stringlen;
	pSaveLoadGameOLD->LoadGameDataOLD(&stringlen, sizeof(u8));
	if (stringlen) {
		char dump[0x104] = {};
		pSaveLoadGameOLD->LoadGameDataOLD(&dump, stringlen);
		SetFullName(dump);
	}
	pSaveLoadGameOLD->LoadGameDataOLD(&stringlen, sizeof(u8));
	if (stringlen) {
		char dump[0x104] = {};
		pSaveLoadGameOLD->LoadGameDataOLD(&dump, stringlen);
		SetTextureName(dump);
	}
}

TESClass::TESClass() {
	SetFormType(CLAS_ID);
	InitializeData();
}

TESClass::~TESClass() {}
