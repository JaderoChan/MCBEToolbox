#include "block_attribute_text.h"

#include <easy_translate.hpp>

QString getBlockAttributeText(BlockAttribute attribute)
{
    switch (attribute)
    {
        case kBlockAttriIsIncomplete:     return EASYTR("Incomplete Block");
        case kBlockAttriIsTransparent:    return EASYTR("Transparent Block");
        case kBlockAttriIsLuminous:       return EASYTR("Luminous Block");
        case kBlockAttriIsUnstable:       return EASYTR("Unstable Block");
        case kBlockAttriIsCreative:       return EASYTR("Creative Block");
        case kBlockAttriHasGravity:       return EASYTR("Has Gravity");
        case kBlockAttriHasPattern:       return EASYTR("Has Pattern");
        case kBlockAttriFlammable:        return EASYTR("Flammable");
        case kBlockAttriEndermanPickable: return EASYTR("Enderman Pickable");
    }
    return EASYTR("Unknown Block Attribute");
}

QString getBlockAttributeFilterModeText(BlockAttributeFilterMode filterMode)
{
    switch (filterMode)
    {
        case BlockAttributeFilterMode::ContainsAny: return EASYTR("Contains Any Checked Attribute");
        case BlockAttributeFilterMode::ContainsAll: return EASYTR("Contains All Checked Attributes");
    }
    return QString();
}

QString makeBlockAttributesText(BlockAttributes attributes)
{
#define APPEND_ATTRIBUTE_TEXT(attribute)                                        \
    if (HAS_ALL_BLOCK_ATTRIS(attributes, attribute)) text =                     \
        text +                                                                  \
        (text.isEmpty() ? QString() : QStringLiteral("; ")) +                   \
        getBlockAttributeText(attribute)

    QString text;
    APPEND_ATTRIBUTE_TEXT(kBlockAttriIsIncomplete);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriIsTransparent);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriIsLuminous);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriIsUnstable);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriIsCreative);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriHasGravity);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriHasPattern);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriFlammable);
    APPEND_ATTRIBUTE_TEXT(kBlockAttriEndermanPickable);
    return text.isEmpty() ? EASYTR("None Block Attributes") : text;

#undef APPEND_ATTRIBUTE_TEXT
}

QString getBlockSurfaceText(BlockSurface surface)
{
    switch (surface)
    {
        case BlockSurface::Up:     return EASYTR("Up");
        case BlockSurface::Bottom: return EASYTR("Bottom");
        case BlockSurface::North:  return EASYTR("North");
        case BlockSurface::South:  return EASYTR("South");
        case BlockSurface::East:   return EASYTR("East");
        case BlockSurface::West:   return EASYTR("West");
    }
    return QString();
}
