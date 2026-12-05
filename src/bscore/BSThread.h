#pragma once

#include "bscore/BSCriticalSection.h"

class BSThread {
	enum StackSize {
		INHERIT_MAIN = 0x0000,
		SMALL_STACK_SIZE = 0x4000,
		MEDIUM_STACK_SIZE = 0x8000,
		LARGE_STACK_SIZE = 0x00010000,
		MAINTHREAD_STACK_SIZE = 0x00020000,
	};

  public:
	BSThread();
	virtual ~BSThread();
	void Initialize(StackSize, const char*, bool);
	void Close();
	void Exit(unsigned long long int);
	void SetThreadProcessor(unsigned int);
	void SetThreadPriority(int);
	bool QIsThreadActive();
	uint GetThreadID() const;
	void SetName(const char*);
	virtual uint ThreadProc();

	BSCriticalSection CriticalSection; // 0x04

  protected:
	void* m_ThreadHandle; // 0x2c
	void* m_ParentHandle; // 0x30
	uint m_ThreadID;	  // 0x34
	uint m_ParentID;	  // 0x38
	bool bThreadIsActive; // 0x3c
};
