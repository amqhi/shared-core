
#ifndef SHARED_CORE_ITEM_MANAGER_BASE_H
#define SHARED_CORE_ITEM_MANAGER_BASE_H

#include "item.h"
#include <functional>

#include "file_metadata.h"
#include "folder_metadata.h"
#include "json.hpp"

#include "item_attributes.h"
#include "network_provider_base.h"

class Core;
class INetworkProvider;
class INotifier;
struct User;

namespace amqhi
{
    struct RefreshItemsContext
    {
        std::uint8_t completed_task_count = 0;
        bool success = true;
    };
}

class ItemManagerBase
{
    public:
    virtual ~ItemManagerBase() = default;
    explicit ItemManagerBase(Core& core);
    const std::vector<amqhi::UUID>& id_list_by_id(const amqhi::UUID& parent_id);
    [[nodiscard]] const Item& item_by_id(const amqhi::UUID& id);
    [[nodiscard]] std::string item_offline_file_path_by_id(const amqhi::UUID& id);
    [[nodiscard]] const FileMetadata& file_metadata_by_id(const amqhi::UUID& id);
    [[nodiscard]] const FolderMetadata& folder_metadata_by_id(const amqhi::UUID& id);
    [[nodiscard]] char folder_view_mode_by_id(const amqhi::UUID& id);
    [[nodiscard]] char folder_sort_option_by_id(const amqhi::UUID& id);
    void save_folders_view_state() const;
    virtual void clear();
    virtual void initialize();
    virtual void sync();
    // Start a refresh for each item type. Each task increments completed_task_count when it finishes.
    // Once the target count is reached, metadata refresh is done and file thumbnails are downloaded next.
    virtual void refresh();
    void sort_items(char option, const amqhi::UUID& parent_id);
    void sort_items(const amqhi::UUID& parent_id);
    void create_file(const ItemAttributes& item_attributes, const std::string& tmp_file_path);
    void create_folder(const ItemAttributes& item_attributes);
    void complete_upload_multipart(const Item& item, const std::string& checksum, std::uint64_t size,
                                   const std::string& mime_type, const std::string& upload_id, const
                                   nlohmann::json& parts);
    void complete_upload(const Item& item, const std::string& checksum, std::uint64_t size,
                         const std::string& mime_type);
    void update_item(const amqhi::UUID& id, const ItemAttributes& item_attributes);
    void move_item(const amqhi::UUID& id, const amqhi::UUID& parent_id);
    void move_items(const std::vector<amqhi::UUID>& ids, const amqhi::UUID& parent_id, const amqhi::UUID& old_parent_id);
    void rename_item(const amqhi::UUID& id, const std::string& name);
    void soft_delete_item(const amqhi::UUID& id);
    void soft_delete_items(const std::vector<amqhi::UUID>& ids, const amqhi::UUID& old_parent_id);
    void restore_item(const amqhi::UUID& id);
    void restore_items(const std::vector<amqhi::UUID>& ids, const amqhi::UUID& old_parent_id);
    void delete_item(const amqhi::UUID& id);
    void delete_items(const std::vector<amqhi::UUID>& ids);
    void download_thumbnail(const amqhi::UUID& id);
    void make_item_available_offline(const amqhi::UUID& id);
    void make_item_online_only(const amqhi::UUID& id);
    void download_item(const amqhi::UUID& id, const std::string& file_path);
    void download_item(const amqhi::UUID& id, const std::string& file_path,
                       const std::function<void(const amqhi::HttpResponse& response)>& on_response);
    void fetch_file_download_url(const amqhi::UUID& id) const;

protected:
    Core& m_core;

    std::unordered_map<amqhi::UUID, Item> m_items;
    std::unordered_map<amqhi::UUID, std::vector<amqhi::UUID>> m_id_lists;
    std::unordered_map<amqhi::UUID, FileMetadata> m_file_metadata;
    std::unordered_map<amqhi::UUID, FolderMetadata> m_folder_metadata;

    /// Apply the server-fetched file to the local cache and database. Called from sync().
    virtual void apply_file_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched folder to the local cache and database. Called from sync().
    virtual void apply_folder_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched theme to the local cache and database. Called from sync().
    virtual void apply_theme_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched note to the local cache and database. Called from sync().
    virtual void apply_note_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched song to the local cache and database. Called from sync().
    virtual void apply_song_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched artist to the local cache and database. Called from sync().
    virtual void apply_artist_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched album to the local cache and database. Called from sync().
    virtual void apply_album_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched playlist to the local cache and database. Called from sync().
    virtual void apply_playlist_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched link to the local cache and database. Called from sync().
    virtual void apply_link_sync(Item& item, const nlohmann::basic_json<>& json_data);
    /// Apply the server-fetched alias to the local cache and database. Called from sync().
    virtual void apply_alias_sync(Item& item, const nlohmann::basic_json<>& json_data);

    virtual bool refresh_completed(amqhi::RefreshItemsContext* context);

    /// After metadata refresh finishes, download thumbnails and notify the UI of success or failure.
    void on_refresh_completed(amqhi::RefreshItemsContext* context);
    virtual void refresh_folders(amqhi::RefreshItemsContext* context);
    virtual void refresh_themes(amqhi::RefreshItemsContext* context);
    virtual void refresh_files(amqhi::RefreshItemsContext* context);
    virtual void refresh_notes(amqhi::RefreshItemsContext* context);
    virtual void refresh_songs(amqhi::RefreshItemsContext* context);
    virtual void refresh_artists(amqhi::RefreshItemsContext* context);
    virtual void refresh_albums(amqhi::RefreshItemsContext* context);
    virtual void refresh_playlists(amqhi::RefreshItemsContext* context);
    virtual void refresh_links(amqhi::RefreshItemsContext* context);
    virtual void refresh_aliases(amqhi::RefreshItemsContext* context);

    virtual void sort_items_by_name_ascending(amqhi::UUID parent_id);
    virtual void sort_items_by_name_descending(amqhi::UUID parent_id);

    virtual void sort_items_by_created_at_ascending(amqhi::UUID parent_id);
    virtual void sort_items_by_created_at_descending(amqhi::UUID parent_id);

    virtual void sort_items_by_updated_at_ascending(amqhi::UUID parent_id);
    virtual void sort_items_by_updated_at_descending(amqhi::UUID parent_id);

    virtual void sort_items_by_size_ascending(amqhi::UUID parent_id);
    virtual void sort_items_by_size_descending(amqhi::UUID parent_id);

    virtual void sort_items_by_type_ascending(amqhi::UUID parent_id);
    virtual void sort_items_by_type_descending(amqhi::UUID parent_id);

    // Prefix 'apply_' indicates mutating internal state (m_items, m_id_lists)
    virtual void apply_create_item(amqhi::UUID id, amqhi::UUID parent_id);
    virtual void apply_move_item(const amqhi::UUID& id, const amqhi::UUID& old_parent_id, const amqhi::UUID& parent_id);
    virtual void apply_delete_item(const amqhi::UUID& id, const amqhi::UUID& parent_id);

    // Temporary item UUID used when an item cannot be uploaded to the server
    // or needs to be saved locally first.
    [[nodiscard]] amqhi::UUID temporary_item_id() const;

};


#endif //SHARED_CORE_ITEM_MANAGER_BASE_H
