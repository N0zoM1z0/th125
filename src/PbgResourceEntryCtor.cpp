#include "PbgResourceEntry.hpp"

// Complete TH12 0044BCC0..0044BCC8: reset only the name pointer, preserving
// the untouched three metadata words for the directory reader to fill.
PbgResourceEntryView::PbgResourceEntryView() : name(0)
{
}
