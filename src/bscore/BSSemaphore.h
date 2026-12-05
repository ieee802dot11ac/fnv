#pragma once

class BSSemaphore {
  public:
	BSSemaphore(int, int);
	BSSemaphore(int);
	BSSemaphore();
	~BSSemaphore();
	int QCount();
	int QMaxCount();
	int Signal();
	int Wait();
	bool Test();

  protected:
	volatile int iCount; // 0x0
	void* hSemaphore;	 // 0x4
	int iMaxCount;		 // 0x8
};
