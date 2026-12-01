#pragma once

struct ReplayCompressionNode { int parent, left, right; };
typedef char ReplayCompressionNodeSize[(sizeof(ReplayCompressionNode) == 12) ? 1 : -1];

// Partial external data bindings. The target root aliases nodes[8192].right;
// eventual data definitions must preserve that alias and window adjacency.
extern ReplayCompressionNode g_ReplayCompressionNodes[8193];
extern unsigned char g_ReplayCompressionWindow[8192];
extern int g_ReplayCompressionRoot;

void __cdecl ResetReplayCompressionTree();
int __stdcall FindReplayCompressionMatch(int position, int *matchPosition);
void __fastcall DeleteReplayCompressionNode(int node);
void __stdcall SpliceReplayCompressionNode(int node, int replacement);
void __stdcall ReplaceReplayCompressionNode(int oldNode, int newNode);
int __stdcall FindReplayCompressionPredecessor(int node);
unsigned char *__stdcall CompressReplayData(const void *data, int size, int *compressedSize);
