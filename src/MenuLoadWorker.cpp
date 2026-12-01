#include "MenuLoadWorker.hpp"
#include "ResourceFile.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MenuLoadWorkerView *g_MenuLoadWorker;

unsigned int LoadMenuWorker()
{
    MenuLoadWorkerView *view = g_MenuLoadWorker;
    char path[256];
    sprintf(path, "%s", view->filenames[view->selected]);
    int cursor = 0;
    if (view->resource)
    {
        view->resource->vtable->release(view->resource, 1);
        view->resource = 0;
    }
    view->resource = 0;
    if (view->data)
    {
        free(view->data);
        view->data = 0;
    }
    view->data = LoadResourceFile(path, 0, 0);
    view->parser = new MenuParserView;
    view->parser->vtable->load(view->parser, view->data);
    int count = view->parser->count;
    view->counter.count = count;
    if (count && cursor >= count) cursor = count - 1;
    view->counter.index = cursor;
    view->state = 1;
    return 0;
}

unsigned int MenuLoadThreadEntry()
{
    LoadMenuWorker();
    return 0;
}
