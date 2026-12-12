#include "NumericPopupOwnership.hpp"
#include <string.h>

inline NumericPopupOwner::NumericPopupOwner()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_NumericPopupOwner = this;
}

NumericPopupOwner *CreateNumericPopup()
{
    NumericPopupOwner *owner = new NumericPopupOwner;
    if (InitializeNumericPopup(owner))
    {
        delete owner;
        return 0;
    }
    return owner;
}

