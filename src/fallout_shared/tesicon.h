#pragma once

#include "fallout_shared/TESTexture.h"

class TESIcon : public TESTexture {
  public:
	virtual char* GetDefaultPath() const;
};
