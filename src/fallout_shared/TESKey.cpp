#include "TESKey.h"
#include "fallout_shared/enums.h"

TESKey::TESKey() {
	SetFormType(KEYM_ID);
	SetInitialized(true);
}

TESKey::~TESKey() {
	// this one addr merged to *checks notes* 271 functions
	// and i *assume* it's this one, but i have no way to be 100% sure
	ClearData();
}
