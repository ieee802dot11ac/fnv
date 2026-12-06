#include "TESTexture.h"
#include "fallout_shared/enums.h"
#include "stdlib.h"
#include "string.h"

bool TESTexture::IsTextureChunk(CHUNK_ID aChunk) { return aChunk == ICON_ID; }

void TESTexture::GetAsNormalFile(const char* apTextureName,
								 char* apNormalTextureName) {
	strcpy_s(apNormalTextureName, 0x104, apTextureName);
	char* x = strrchr(apNormalTextureName, '.');
	if (x != nullptr) {
		strcpy_s(x, (apNormalTextureName - x) + 0x104, "_n.dds");
	}
}

void TESTexture::GetAsSpecularFile(const char* apTextureName,
								   char* apSpecularTextureName) {
	strcpy_s(apSpecularTextureName, 0x104, apTextureName);
	char* x = strrchr(apSpecularTextureName, '.');
	if (x != nullptr) {
		strcpy_s(x, (apSpecularTextureName - x) + 0x104, "_s.dds");
	}
}

void TESTexture::GetAsSkinFile(const char* apTextureName,
							   char* apSkinTextureName) {
	strcpy_s(apSkinTextureName, 0x104, apTextureName);
	char* x = strrchr(apSkinTextureName, '.');
	if (x != nullptr) {
		strcpy_s(x, (apSkinTextureName - x) + 0x104, "_sk.dds");
	}
}

void TESTexture::Save(CHUNK_ID aeTextureID) {
	TESForm::AddChunkArray(aeTextureID, TextureName.String(),
						   TextureName.ByteLengthWithNull());
}

bool TESTexture::CompareComponent(BaseFormComponent* apCompareFC) {
	return true;
}

const char* TESTexture::GetTextureName(TESForm* apObj, TESObjectREFR* apRef) {
	return "";
}

void TESTexture::InitializeDataComponent() { SetTextureName(nullptr); }

void TESTexture::LoadTextureChunk(TESTexture* apTexture, TESFile* apFile) {
	if (apTexture != nullptr && apFile != nullptr) {
		size_t size = apFile->GetChunkSize();
		if (size > 0) {
			char* strbuf = static_cast<char*>(_alloca(size));
			apFile->GetChunkData(strbuf, 0);
			if (strbuf - strlen(strbuf) != nullptr) {
				if (strbuf[0] == '\\') {
					strcpy(strbuf, strbuf + 1);
				}
			}
			apTexture->SetTextureName(strbuf);
		} else {
			apTexture->SetTextureName(nullptr);
		}
	}
}

void TESTexture::CopyComponent(BaseFormComponent* apCopyFC) {
	auto* apCopyFC_Texture = dynamic_cast<TESTexture*>(apCopyFC);
	if (apCopyFC_Texture != nullptr) {
		SetTextureName(apCopyFC_Texture->GetTextureName());
	}
}

const char* TESTexture::GetAsNormalFile(BSStringT<char>& aOutFilename,
										const char* apTextureName) {
	return apTextureName;
}

const char* TESTexture::GetAsSpecularFile(BSStringT<char>& aOutFilename,
										  const char* apTextureName) {
	return apTextureName;
}

TESTexture::TESTexture() { SetTextureName(nullptr); }

TESTexture::~TESTexture() {}

const char* TESTexture::GetAsNormalFile(BSStringT<char>& aOutFilename) const {
	return GetAsNormalFile(aOutFilename,
						   TextureName.Length() == 0 ? "" : TextureName);
}

const char* TESTexture::GetAsSpecularFile(BSStringT<char>& aOutFilename) const {
	return GetAsSpecularFile(aOutFilename,
							 TextureName.Length() == 0 ? "" : TextureName);
}
