#include "doipadu.h"

/// @date: 2023.08.30 change by name
/// @brief:

DOIPAdu::DOIPAdu()
{

}

void DOIPAdu::doip_header_set_version()
{
    header->version     = DOIP_GENERIC_HEADER_VERSION;
    header->version_xor = (DOIP_GENERIC_HEADER_VERSION ^ 0xFF);
}

bool DOIPAdu::doip_header_is_version_invalid()
{
    return (header->version ^ 0xFF) != header->version_xor;
}
