#include "TESKey.h"
#include "fallout_shared/enums.h"

TESKey::TESKey() {
	SetFormType(KEYM_ID);
	SetInitialized(true);
}

TESKey::~TESKey() {
	// this one addr merged to *checks notes* 271 functions
	// and i can't find a legal one where `this` has no offset
	// so i'm just using some random function with no side effect
	// fuck you michael
	GetBoundSize();
}
