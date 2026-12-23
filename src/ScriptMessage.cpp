// The script debug message sink, empty in the release build. It is compiled
// without link-time code generation, so its caller keeps the call.
void __cdecl ScriptMessage(const char *, ...)
{
}
