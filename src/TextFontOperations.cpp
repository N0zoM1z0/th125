#include "TextFontSettings.hpp"

extern template std::string &std::basic_string<char>::assign(const char *, std::string::size_type);

// 0x44BEB0: set the face through VC9's length-taking string assignment.
void TextFontSettings::AssignFace(const char *name)
{
    face.assign(name);
}

// 0x44BEE0: replace the GDI font using the current descriptor.
void TextFontSettings::CreateHandle()
{
    if (handle)
    {
        DeleteObject(handle);
        handle = 0;
    }
    handle = CreateFontA(height, width, 0, 0, weight,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, 0, 0x30, face.c_str());
}

// 0x44BF30: release only the handle; the string remains live.
void TextFontSettings::ReleaseHandle()
{
    if (handle)
    {
        DeleteObject(handle);
        handle = 0;
    }
}
