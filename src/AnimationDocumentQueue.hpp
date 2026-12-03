#pragma once

struct AnimationDocumentSlotsView;

void __stdcall DiscardAnimationDocumentSlot(AnimationDocumentSlotsView *manager, unsigned int index);
int ProcessAnimationDocumentQueue();
