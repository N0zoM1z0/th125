// The capture tests have callers throughout the program that do not align the
// stack; taking their addresses keeps the realignment inside the tests.
int __stdcall CheckRotatedCapturePoint(float cx, float cy, float w, float h, float angle, float px, float py);
int __stdcall CheckRotatedCaptureCircle(float cx, float cy, float w, float h, float angle, float px, float py, float r);

typedef int (__stdcall *CapturePointTest)(float, float, float, float, float, float, float);
typedef int (__stdcall *CaptureCircleTest)(float, float, float, float, float, float, float, float);
CapturePointTest volatile g_CapturePointTest = &CheckRotatedCapturePoint;
CaptureCircleTest volatile g_CaptureCircleTest = &CheckRotatedCaptureCircle;
