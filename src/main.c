
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pd_api.h"

PlaydateAPI* pd = NULL;
static int fileCreationCounter = 0;

static void deleteAllTestFiles(void);
static void createTestFiles(int iteration, int count);

int update(void* ud)
{
	(void)ud;

	PDButtons current, pushed, released;
	pd->system->getButtonState(&current, &pushed, &released);

	// B button - delete all test files
	if (pushed & kButtonB) {
		deleteAllTestFiles();
		fileCreationCounter = 0;
	}

	// A button - create 50 test files
	if (pushed & kButtonA) {
		createTestFiles(fileCreationCounter, 50);
		fileCreationCounter++;
	}

	// Up button - test stat
	if (pushed & kButtonUp) {
		unsigned int start = pd->system->getCurrentTimeMilliseconds();
		FileStat stat;
		int result = pd->file->stat("test.json", &stat);
		unsigned int end = pd->system->getCurrentTimeMilliseconds();
		pd->system->logToConsole("stat(): %dms (result=%d)", end - start, result);
	}

	// Down button - test open/read/seek/tell
	if (pushed & kButtonDown) {
		unsigned int start = pd->system->getCurrentTimeMilliseconds();
		SDFile* file = pd->file->open("test.json", kFileRead);
		if (file) {
			pd->file->seek(file, 0, SEEK_END);
			int fileSize = pd->file->tell(file);
			pd->file->seek(file, 0, SEEK_SET);
			if (fileSize > 0) {
				char* buffer = pd->system->realloc(NULL, fileSize);
				if (buffer) {
					pd->file->read(file, buffer, fileSize);
					pd->system->realloc(buffer, 0); 
				}
			}
			pd->file->close(file);
		}
		unsigned int end = pd->system->getCurrentTimeMilliseconds();
		pd->system->logToConsole("open+seek+tell+read: %dms", end - start);
	}

	// Left button - test loadBitmap
	if (pushed & kButtonLeft) {
		unsigned int start = pd->system->getCurrentTimeMilliseconds();
		LCDBitmap* bitmap = pd->graphics->loadBitmap("plane1.png", NULL);
		unsigned int end = pd->system->getCurrentTimeMilliseconds();
		pd->system->logToConsole("loadBitmap(): %dms", end - start);
		if (bitmap) pd->graphics->freeBitmap(bitmap);
	}

	// Right button - test AudioSample load
	if (pushed & kButtonRight) {
		unsigned int start = pd->system->getCurrentTimeMilliseconds();
		AudioSample* sample = pd->sound->sample->load("piano");
		unsigned int end = pd->system->getCurrentTimeMilliseconds();
		pd->system->logToConsole("AudioSample load(): %dms", end - start);
		if (sample) pd->sound->sample->freeSample(sample);
	}

	return 1;
}

static void deleteAllTestFiles(void)
{
	char filename[64];
	pd->system->logToConsole("Deleting all test files...");

	int i = 0;
	while (true) {
		snprintf(filename, sizeof(filename), "testfile_%d.txt", i);
		if (pd->file->unlink(filename, 0)) {
			break;
		}
		i++;
	}

	pd->system->logToConsole("Cleanup complete, deleted %d files", i);
}

static void createTestFiles(int iteration, int count)
{
	char filename[64];
	char content[128];

	pd->system->logToConsole("Creating %d test files (iteration %d)...", count, iteration);

	for (int i = 0; i < count; i++) {
		int fileNum = (iteration * count) + i;
		snprintf(filename, sizeof(filename), "testfile_%d.txt", fileNum);
		snprintf(content, sizeof(content), "This is test file number %d from iteration %d\n", fileNum, iteration);

		SDFile* file = pd->file->open(filename, kFileWrite);
		if (file) {
			pd->file->write(file, content, strlen(content));
			pd->file->close(file);
		}
	}

	pd->system->logToConsole("Created %d files", count);
}


#ifdef _WINDLL
__declspec(dllexport)
#endif
int eventHandler(PlaydateAPI* playdate, PDSystemEvent event, uint32_t arg)
{
	(void)arg;

	if ( event == kEventInit )
	{
		pd = playdate;
		pd->system->setUpdateCallback(update, NULL);

		pd->system->logToConsole("B: Delete all test files");
		pd->system->logToConsole("A: Create 50 test files");
		pd->system->logToConsole("Up: Test stat()");
		pd->system->logToConsole("Down: Test open+seek+tell+read");
		pd->system->logToConsole("Left: Test loadBitmap()");
		pd->system->logToConsole("Right: Test AudioSample load()");
	}
	
	return 0;
}
