#pragma once

#include "bscore/memorycontexttracker.h"
#include "bsmain/Task.h"
#include "bssystem/bsfile.h"
#include "fallout_shared/enums.h"
#include "nimain/nismartpointer.h"

class QueuedChildren;
class QueuedParents;

enum ARCHIVE_TYPE {
	ARCHIVE_TYPE_ALL = 0xffff,
	ARCHIVE_TYPE_MESHES = 0x0001,
	ARCHIVE_TYPE_TEXTURES = 0x0002,
	ARCHIVE_TYPE_MENUS = 0x0004,
	ARCHIVE_TYPE_SOUNDS = 0x0008,
	ARCHIVE_TYPE_VOICES = 0x0010,
	ARCHIVE_TYPE_SHADERS = 0x0020,
	ARCHIVE_TYPE_TREES = 0x0040,
	ARCHIVE_TYPE_FONTS = 0x0080,
	ARCHIVE_TYPE_MISC = 0x0100,
	ARCHIVE_TYPE_COUNT = 0x0009,
};

enum ARCHIVE_TYPE_INDEX {
	ARCHIVE_TYPE_INDEX_MESHES = 0x0000,
	ARCHIVE_TYPE_INDEX_TEXTURES = 0x0001,
	ARCHIVE_TYPE_INDEX_MENUS = 0x0002,
	ARCHIVE_TYPE_INDEX_SOUNDS = 0x0003,
	ARCHIVE_TYPE_INDEX_VOICES = 0x0004,
	ARCHIVE_TYPE_INDEX_SHADERS = 0x0005,
	ARCHIVE_TYPE_INDEX_TREES = 0x0006,
	ARCHIVE_TYPE_INDEX_FONTS = 0x0007,
	ARCHIVE_TYPE_INDEX_MISC = 0x0008,
	ARCHIVE_TYPE_INDEX_COUNT = 0x0009,
};

class QueuedFile : public IOTask {
  public:
	QueuedFile(const QueuedFile&);
	QueuedFile(IO_TASK_PRIORITY);
	virtual ~QueuedFile();
	virtual void Run();
	virtual void Finish();
	virtual void QueueMe();
	virtual void Requeue(IO_TASK_PRIORITY);
	virtual void Cancel(BS_TASK_STATE, void*);
	virtual void NotifyChildFinished(QueuedFile*);
	virtual void CheckFinished();
	void SetParent(QueuedFile*);
	void AddAdditionalParent(QueuedFile*);
	unsigned int GetChildCount();
	unsigned int GetChildCountFinished();
	bool GetAllChildrenFinished();

  protected:
	void AddChild(QueuedFile*);

	MEM_CONTEXT eContext;			   // 0x18
	NiPointer<QueuedFile> spParent;	   // 0x1c
	QueuedChildren* pChildren;		   // 0x20
	QueuedParents* pAdditionalParents; // 0x24
};

class QueuedFileEntry : public QueuedFile {
  public:
	QueuedFileEntry(IO_TASK_PRIORITY);
	virtual ~QueuedFileEntry();
	virtual void GenerateKey();
	virtual unsigned char GetFileIndex();
	char* GetFileName();
	void SetFileName(const char*);
	BSFileEntry* GetFileEntry();
	void SetFileEntry(BSFileEntry*);
	void LookupFileEntry(ARCHIVE_TYPE_INDEX);
	BSFile* GetFile(ARCHIVE_TYPE_INDEX, ARCHIVE_TYPE);
	void GetLookupFileName(ARCHIVE_TYPE_INDEX, char*);
	bool GetDescription(char*, uint, char*);

  private:
	char* pFileName;		 // 0x28
	BSFileEntry* pFileEntry; // 0x2c
};
