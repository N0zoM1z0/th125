#include "PbgResourceEntry.hpp"
#include <stdlib.h>

PbgResourceEntryView::~PbgResourceEntryView()
{
    if (name)
    {
        free(name);
        name = 0;
    }
}
