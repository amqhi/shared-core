#ifndef SHARED_CORE_CORE_BASE_H
#define SHARED_CORE_CORE_BASE_H
#include <memory>
#include <string>
#include <vector>

#include "item_manager_base.h"
#include "user.h"

// These classes are defined in each app's core, not in this repository.
// Their headers (located in each app's core repository) are included in core_base.cpp,
// so that accessors can return the app-specific types directly instead of requiring
// a cast every time a function not declared in the base class is called.
class DatabaseProvider;
class CachedState;
class ItemManager;
class Settings;
class IPlatformUtils;
class INotifier;
class ISecureStorageProvider;
class INetworkProvider;

/**
 * Provides the common foundation for application cores.
 *
 * The core owns application logic and state management. UI implementations
 * interact with the core exclusively through its public interfaces and
 * receive notifications of relevant events through the notifier.
 *
 * The core must not depend on any UI implementation or UI toolkit.
 */
class CoreBase
{
public:
    virtual ~CoreBase();
    explicit CoreBase(std::string app_support_path, std::unique_ptr<INetworkProvider> network_provider,
                      std::unique_ptr<ISecureStorageProvider> secure_storage_provider,
                      std::unique_ptr<INotifier> notifier, std::unique_ptr<IPlatformUtils> platform_utils);
    virtual void initialize() = 0;
    [[nodiscard]] bool token_refresh_required();
    void destroy() const;

    void on_suspend() const;
    void on_resume() const;
    void on_network_reconnect() const;

    void add_user();
    void switch_user(char user_local_id);
    void exchange_google_token(const std::string& id_token);

    /** On first run */
    void handle_login(const std::string& instance_url, const std::string& email, const std::string& password);
    void handle_login(const std::string& email, const std::string& password);
    void fetch_user_info();

    /** On first run */
    void handle_register(const std::string& instance_url, const std::string& email, const std::string& password,
                         const std::string& name) const;
    void handle_register(const std::string& email, const std::string& password, const std::string& name) const;
    void handle_logout();

    [[nodiscard]] INetworkProvider& network_provider() const { return *m_network_provider; }
    [[nodiscard]] ISecureStorageProvider& secure_storage_provider() const { return *m_secure_storage_provider; }
    [[nodiscard]] INotifier& notifier() const { return *m_notifier; }
    [[nodiscard]] IPlatformUtils& platform_utils() const { return *m_platform_utils; }
    [[nodiscard]] ItemManager& item_manager() const { return *m_item_manager; }
    [[nodiscard]] Settings& settings() const { return *m_settings; }
    [[nodiscard]] DatabaseProvider& database_provider() const { return *m_database_provider; }
    [[nodiscard]] CachedState& cached_state() const { return *m_cached_state; }
    [[nodiscard]] const std::string& app_support_path() const { return m_app_support_path; }

    [[nodiscard]] User* selected_user();
    [[nodiscard]] const std::vector<User>& users() { return m_users; }
    [[nodiscard]] std::vector<User> unselected_users();

protected:
    std::string m_app_support_path;
    std::unique_ptr<INetworkProvider> m_network_provider;
    std::unique_ptr<ISecureStorageProvider> m_secure_storage_provider;
    std::unique_ptr<INotifier> m_notifier;
    std::unique_ptr<IPlatformUtils> m_platform_utils;
    std::unique_ptr<ItemManager> m_item_manager;
    std::unique_ptr<Settings> m_settings;
    std::unique_ptr<CachedState> m_cached_state;
    std::unique_ptr<DatabaseProvider> m_database_provider;

    std::vector<User> m_users;

    /** Local ID matching the generated directory name, not the actual user ID. */
    char m_selected_user_id;

private:
    virtual std::string_view app_type() = 0;

    // virtual std::unique_ptr<CachedStateBase> create_cached_state() = 0;
    // virtual std::unique_ptr<SettingsBase> create_settings() = 0;
    // virtual std::unique_ptr<ItemManagerBase> create_item_manager() = 0;
    // virtual std::unique_ptr<INotifierBase> create_notifier() = 0;
};

#endif //SHARED_CORE_CORE_BASE_H
