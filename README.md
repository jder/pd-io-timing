# Timing Test

Build with `make` and then load onto device. Instructions & results are in the console.

Results look something like:

```text
B: Delete all test files
A: Create 50 test files
Up: Test stat()
Down: Test open+read+seek+tell
Left: Test loadBitmap()
Right: Test AudioSample load()
stat(): 3ms (result=0)
stat(): 3ms (result=0)
stat(): 3ms (result=0)
stat(): 3ms (result=0)
loadBitmap(): 8ms
loadBitmap(): 7ms
loadBitmap(): 7ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 1ms
AudioSample load(): 40ms
AudioSample load(): 41ms
AudioSample load(): 40ms
Creating 50 test files (iteration 0)...
Created 50 files
stat(): 5ms (result=0)
stat(): 4ms (result=0)
stat(): 3ms (result=0)
loadBitmap(): 9ms
loadBitmap(): 10ms
loadBitmap(): 9ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
AudioSample load(): 42ms
AudioSample load(): 43ms
AudioSample load(): 41ms
Deleting all test files...
Cleanup complete, deleted 50 files
stat(): 3ms (result=0)
stat(): 4ms (result=0)
stat(): 3ms (result=0)
loadBitmap(): 8ms
loadBitmap(): 9ms
loadBitmap(): 9ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
AudioSample load(): 41ms
AudioSample load(): 41ms
AudioSample load(): 43ms
Creating 50 test files (iteration 0)...
Created 50 files
Creating 50 test files (iteration 1)...
Created 50 files
stat(): 5ms (result=0)
stat(): 5ms (result=0)
stat(): 5ms (result=0)
loadBitmap(): 13ms
loadBitmap(): 12ms
loadBitmap(): 13ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
AudioSample load(): 46ms
AudioSample load(): 45ms
AudioSample load(): 46ms
Creating 50 test files (iteration 2)...
Created 50 files
Creating 50 test files (iteration 3)...
Created 50 files
stat(): 9ms (result=0)
stat(): 10ms (result=0)
stat(): 9ms (result=0)
loadBitmap(): 19ms
loadBitmap(): 20ms
loadBitmap(): 19ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
AudioSample load(): 51ms
AudioSample load(): 53ms
AudioSample load(): 51ms
Deleting all test files...
Cleanup complete, deleted 200 files
stat(): 8ms (result=0)
stat(): 8ms (result=0)
stat(): 8ms (result=0)
loadBitmap(): 17ms
loadBitmap(): 16ms
loadBitmap(): 18ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
open+seek+tell+read: 2ms
AudioSample load(): 50ms
AudioSample load(): 52ms
AudioSample load(): 52ms
```
