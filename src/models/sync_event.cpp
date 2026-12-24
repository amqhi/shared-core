#include "sync_event.h"

#include "date_time_utils.h"
#include "json_utils.h"

SyncEventType string_to_sync_event_type(std::string_view str)
{
    if (str == "create")      return SyncEventType::CREATE;
    if (str == "update")      return SyncEventType::UPDATE;
    if (str == "move")        return SyncEventType::MOVE;
    if (str == "soft_delete") return SyncEventType::SOFT_DELETE;
    if (str == "delete")      return SyncEventType::DELETE;
    if (str == "update_profile")      return SyncEventType::UPDATE_PROFILE;
    if (str == "update_preference")      return SyncEventType::UPDATE_PREFERENCE;

    return SyncEventType::UNKNOWN;
}
