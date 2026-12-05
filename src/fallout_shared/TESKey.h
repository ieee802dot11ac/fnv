#pragma once
#include "bscore/memorymanager.h"
#include "fallout_shared/TESObjectMISC.h"

class TESKey : public TESObjectMISC {
  public:
	BS_MEM_OVERLOADS

	TESKey();
	virtual ~TESKey();
};
