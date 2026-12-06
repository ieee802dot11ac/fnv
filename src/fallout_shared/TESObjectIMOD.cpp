#include "TESObjectIMOD.h"
#include "fallout_shared/Defines.h"
#include "fallout_shared/TESDescription.h"
#include "fallout_shared/TESFullName.h"

void TESObjectIMOD::InitItem(void) {
	if (!GetInitialized()) {
		TESScriptableForm::InitItem(this);
		BGSDestructibleObjectForm::InitItem(this);
		TESModelTextureSwap::InitItem(this);
		BGSPickupPutdownSounds::InitItem(this);
		SetInitialized(true);
	}
}

bool TESObjectIMOD::Load(TESFile* apFile) {
	LoadForm(apFile);
	SetInitialized(false);
	for (CHUNK_ID chunk = apFile->GetTESChunk(); chunk != NO_CHUNK;
		 chunk = apFile->GetTESChunk()) {
		switch (chunk) {
		case DESC_ID: {
			LoadDescriptionData(this, apFile);
		} break;
		case MODL_ID: {
			LoadModelChunk(this, apFile);
		} break;
		case DATA_ID: {
			LoadData(apFile, nullptr, 0);
		} break;
			LOADEDITORID
			LOADOBJBOUND
		case MODS_ID:
		case MODT_ID: {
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
		case ZNAM_ID: {
			uint putdown_id = 0;
			apFile->GetChunkData(putdown_id);
			SetPutdownSound(reinterpret_cast<TESSound*>(putdown_id));
		} break;
		case DSTD_ID: {
			LoadChunk(this, apFile);
		} break;
		default:
			break;
		}
		if (!apFile->NextChunk())
			break;
	}
	return true;
}

void TESObjectIMOD::Save(void) {
	StartForm();
	TESFullName::Save();
	TESModelTextureSwap::Save(MODL_ID, MODT_ID, MODS_ID);
	TESTexture::Save(ICON_ID);
	BGSMessageIcon::Save(MICO_ID);
	TESScriptableForm::Save();
	TESDescription::Save();
	BGSDestructibleObjectForm::Save();
	BGSPickupPutdownSounds::Save();
	SaveData();
	CloseForm();
}

void TESObjectIMOD::Copy(TESForm* apCopy) {
	TESObjectIMOD* apCopy_IMOD = dynamic_cast<TESObjectIMOD*>(apCopy);
	if (apCopy_IMOD != nullptr) {
		CopyAllComponents(apCopy);
	}
}

bool TESObjectIMOD::Compare(TESForm* apCompare) {
	TESObjectIMOD* apComp_IMOD = dynamic_cast<TESObjectIMOD*>(apCompare);
	if (apComp_IMOD == nullptr) {
		return true;
	}
	if (CompareAllComponents(apComp_IMOD)) {
		return true;
	}
	return false;
}

u16 TESObjectIMOD::GetSaveSize(uint aiFlags) {
	u16 formsiz = TESForm::GetSaveSize(aiFlags);
	u16 valuesiz = TESValueForm::GetSaveSize(aiFlags);
	return formsiz + valuesiz;
}

void TESObjectIMOD::SaveGame(uint aiFlags) {
	TESForm::SaveGame(aiFlags);
	TESValueForm::SaveGame(aiFlags);
}

void TESObjectIMOD::LoadGame(uint aiFlags, uint aiCurrentFlags) {
	TESForm::LoadGame(aiFlags, aiCurrentFlags);
	TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}

void TESObjectIMOD::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
	TESForm::SaveGame(apSaveGameBuffer);
	TESValueForm::SaveGame(apSaveGameBuffer);
}
void TESObjectIMOD::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
	TESForm::LoadGame(apLoadGameBuffer);
	TESValueForm::LoadGame(apLoadGameBuffer);
}

TESObjectIMOD::~TESObjectIMOD(void) { ClearData(); }

TESObjectIMOD::TESObjectIMOD(void) {
	SetFormType(IMOD_ID);
	SetInitialized(true);
}
